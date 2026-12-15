#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new(); auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto v=[&](const char*n)->double&{return *ysfx_find_var(f,n);};
 int sample=0;
 auto run=[&](int x,int y,int blocks,bool input){
   double energy=0;
   for(int i=0;i<blocks;++i){
     v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=x&&!i;
     float a[128]={},b[128]={};float* io[]={a,b};
     if(input)for(float &z:a)z=.01*sin(6.283185307*110*sample++/v("srate"));
     ysfx_process_float(f,io,io,2,2,128);
     for(float z:a)energy+=z*z;
     for(float z:b)assert(z==0);
   }
   printf("%d energy %g Hz %g\n",x,energy,v("firsthz"));
   return energy;
 };
 assert(run(45,42,4,true)==0);
 assert(run(45,330,16,false)==0);
 ysfx_slider_set_value(f,17,-24);
 assert(run(0,0,8,false)==0);
 ysfx_slider_set_value(f,17,-90);
 assert(run(0,0,32,true)>.001);
 assert(fabs(v("firsthz")-110)<.1);
 double before=run(0,0,16,true);
 run(285,330,128,true);
 assert(v("firsthz")>150 && run(0,0,16,true)<before*.1);
 run(420,330,8,true);assert(v("previewGain")<.5);
 run(690,330,8,true);assert(v("previewQ")<.5);
 run(45,330,16,true);
 assert(run(0,0,4,true)==0);
 ysfx_free(f);ysfx_config_free(c);
}
