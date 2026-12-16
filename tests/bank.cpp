#include <ysfx.h>
#include <cassert>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();ysfx_register_builtin_audio_formats(c);
 ysfx_set_data_root(c,"./Data/");
 auto f=ysfx_new(c);assert(ysfx_load_file(f,"BOAR + Strex.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 auto run=[&](){for(int j=0;j<110;j++){
   float x[32]={},y[32]={};float* io[]={x,y};
   ysfx_process_float(f,io,io,2,2,32);
 }};
 auto set=[&](int i,double n){ysfx_slider_set_value(f,i-1,n);};
 auto check=[&](){
   assert(*ysfx_find_var(f,"frames")==100);
   assert(*ysfx_find_var(f,"liveCount")==64);
 };
 set(3,1);set(4,50);set(58,2);set(2,1);run();check();
 auto state=ysfx_save_state(f);*ysfx_find_var(f,"manualRequest")=1;run();
 assert(ysfx_load_state(f,state));run();check();
 ysfx_state_free(state);ysfx_free(f);ysfx_config_free(c);puts("PASS");
}
