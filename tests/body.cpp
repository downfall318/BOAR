// Run against a test copy with @gfx relocated by tests/editor.py.
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(int argc,char**){
 auto c=ysfx_config_new();ysfx_register_builtin_audio_formats(c);
 ysfx_set_data_root(c,argc>1?"./probe/Data/":"./Data/");
 auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 auto v=[&](const char*n)->double&{return *ysfx_find_var(f,n);};
 auto set=[&](int i,double n){ysfx_slider_set_value(f,i-1,n);};
 set(2,2); // Explicit demo fixture.
 float a[256],d[256];float* io[]={a,d};
 auto run=[&](){
 for(int i=0;i<256;i++)a[i]=d[i]=0;
 ysfx_process_float(f,io,io,2,2,256);
 };
 auto click=[&](int x,int y){
 v("mouse_x")=x;v("mouse_y")=y;
 v("mouse_cap")=1;run();v("mouse_cap")=0;run();
 };
 if(argc>1){set(2,7);run();set(2,1);for(int j=0;j<420;j++)run();assert(v("status")==1);}
 set(9,8);set(12,16);set(21,100);set(3,1);set(4,35);
 click(690,68);assert(v("lane")==6);
 for(int k=0;k<5;k++){
   set(2,3);run();click(125+k*144,145);
   click(42,286);assert(v("stringN")>0);
   double sum=0;
   for(int j=0;j<200;j++){
     run();if(argc>1)fwrite(a,4,256,stdout);
     for(float x:a){assert(std::isfinite(x));sum+=x*x;}
   }
   fprintf(stderr,"%d energy %.6g\n",k,sum);assert(sum>0.00001);
 }
 click(410,172);set(9,1);run();
 auto state=ysfx_save_state(f);assert(state);
 click(40,173);assert(ysfx_load_state(f,state));run();
 assert(v("alg")==2);
 ysfx_state_free(state);ysfx_free(f);ysfx_config_free(c);
}
