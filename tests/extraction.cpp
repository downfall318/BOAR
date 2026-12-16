#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <filesystem>
int main(){
 auto c=ysfx_config_new();ysfx_register_builtin_audio_formats(c);ysfx_set_data_root(c,"./Data/");
 auto make=[&](const char* path){
  auto f=ysfx_new(c);assert(ysfx_load_file(f,path,0)&&ysfx_compile(f,0));
  ysfx_set_sample_rate(f,48000);ysfx_init(f);return f;
 };
 auto set=[](ysfx_t*f,int i,double n){ysfx_slider_set_value(f,i-1,n);};
 auto ext=make("BOAR Excitation Extractor.jsfx"),removed=make("BOAR Excitation Extractor.jsfx");
 // Feed the same absolute WAV path that gfx_getdropfile would supply.
 const char* testFile="boar-extraction-test.jsfx";
 std::ifstream src("BOAR + Strex.jsfx");
 assert(src);
 std::string code((std::istreambuf_iterator<char>(src)),{});
 const auto at=code.find("@block\n");assert(at!=std::string::npos);
 const auto wav=std::filesystem::absolute("Data/BOAR/test.wav").generic_string();
 assert(wav.find('"')==std::string::npos);
 code.insert(at+7,"testDrop ? (strcpy(#droppedPath,\""+wav+"\");pendingDrop=3;testDrop=0;);\n");
 // The injected EEL string must contain literal quotes.
 std::ofstream(testFile)<<code;
 auto bank=make(testFile);
 auto var=[](ysfx_t*f,const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 auto process=[](ysfx_t*f,float*in,float*out){
   float zero[256]={},right[256]={};float* src[]={in,zero};float* dst[]={out,right};
   ysfx_process_float(f,src,dst,2,2,256);
   for(int j=0;j<256;j++){assert(std::isfinite(out[j]));assert(right[j]==0);}
 };
 float x[256],a[256],b[256],z[256];
 set(ext,9,0);set(removed,9,0);set(removed,7,2);set(bank,21,0);set(bank,63,100);
 for(int m=0;m<3;m++){
   set(ext,2,m);set(removed,2,m);double dry=0,wet=0;
   for(int k=0;k<80;k++){
     for(int j=0;j<256;j++)x[j]=.25*sin(6.283185307*440*(256*k+j)/48000);
     process(ext,x,a);process(removed,x,b);
     for(int j=0;j<256;j++){
       assert(fabs(a[j]+b[j]-x[j])<1e-6);
       if(k>40){wet+=a[j]*a[j];dry+=x[j]*x[j];}
     }
   }
   printf("method %d, 440 Hz change %.2f dB\n",m,10*log10(wet/dry));
   assert(wet<dry*.85);
 }
 set(ext,1,2);set(bank,59,4);
 for(int i=0;i<4;i++){process(ext,x,a);process(bank,a,z);}
 assert(var(bank,"linked")==1);
 for(int j=0;j<256;j++)assert(fabs(a[j]-z[j])<1e-6);
 set(ext,2,1);process(ext,x,a);
 var(bank,"sendSettings")=1;process(bank,a,z);process(ext,x,a);
 assert(ysfx_slider_get_value(ext,1)==2);
 set(bank,59,6);process(bank,a,z);assert(var(bank,"linked")==0);
 var(bank,"testDrop")=1;set(bank,59,0);set(bank,63,0);set(bank,21,100);var(bank,"manualRequest")=1;
 float silence[256]={};float* inputs[]={silence,silence};float* outputs[]={a,b};
 auto loop=[&](){ysfx_process_float(bank,inputs,outputs,2,2,256);
   double energy=0;for(int j=0;j<256;j++){assert(std::isfinite(a[j])&&std::isfinite(b[j]));energy+=a[j]*a[j]+b[j]*b[j];}
   assert(energy>1e-12);
 };
 loop();auto state=ysfx_save_state(bank);assert(state);
 auto fresh=make(testFile);assert(ysfx_load_state(fresh,state));
 ysfx_free(bank);bank=fresh;loop();ysfx_state_free(state);
 ysfx_free(ext);ysfx_free(removed);ysfx_free(bank);ysfx_config_free(c);std::remove(testFile);
}
