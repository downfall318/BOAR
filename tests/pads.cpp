#include <ysfx.h>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cmath>
#include <algorithm>
int main(int argc,char**argv){
 auto c=ysfx_config_new();
 ysfx_set_log_reporter(c,[](intptr_t,ysfx_log_level,const char*s){fprintf(stderr,"%s\n",s);});
 auto f=ysfx_new(c);
 bool demo=argc>1;
 assert(ysfx_load_file(f,demo?"pads-test.jsfx":"BOAR + Strex.jsfx",0)&&ysfx_compile(f,0));
 int rate=demo?44100:48000;
 ysfx_set_sample_rate(f,rate);ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 if(demo)v("testPatch")=atoi(argv[1])+1;
 double power=0,side=0,peak=0;
 int notes[]={50,57,61,64,54,59,62,66,69};
 for(int t=0;t<(demo?12:4)*rate;t+=512){
   auto send=[&](int at,int st,int note,int vel){
     if(at>=t&&at<t+512){
       uint8_t data[]={uint8_t(st),uint8_t(note),uint8_t(vel)};
       ysfx_midi_event_t msg={0,unsigned(at-t),3,data};assert(ysfx_send_midi(f,&msg));
     }
   };
   if(demo){
     for(int j=0;j<4;++j){
       send(rate*j/7,144,notes[j],95-j*4);send(4*rate+j*123,128,notes[j],0);
       send(4*rate+rate*j/8,144,notes[4+j],90-j*3);send(8*rate,128,notes[4+j],0);
     }
   }else{
     for(int j=0;j<9;j++)send(j*100,144,notes[j],100);
     send(rate,176,64,127);
     for(int j=0;j<9;j++)send(rate+20+j,128,notes[j],0);
     send(rate*2,176,64,0);send(rate*3,176,120,0);
   }
   float a[512]={},b[512]={};float* io[]={a,b};
   ysfx_process_float(f,io,io,2,2,512);
   if(!demo){
     if(t>1000&&t<rate*2-512)assert(v("pdHeld")==8);
     if(t>rate*2&&t<rate*3-512)assert(v("pdHeld")==0&&v("pdCount")==8);
     if(t>rate*3)assert(v("pdCount")==0);
   }
   for(int i=0;i<512;i++){
     assert(std::isfinite(a[i])&&std::isfinite(b[i]));
     if(!demo&&t>3*rate)assert(a[i]==0&&b[i]==0);
     peak=std::max(peak,double(fabs(a[i])));
     power+=a[i]*a[i];side+=pow(a[i]-b[i],2);
     if(demo){fwrite(a+i,4,1,stdout);fwrite(b+i,4,1,stdout);}
   }
 }
 fprintf(stderr,"peak %.5f energy %.3f side %.3f\n",peak,power,side);
 assert(power>1&&side>0.01&&peak<1);
 ysfx_free(f);ysfx_config_free(c);
}
