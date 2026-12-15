#include <initializer_list>
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto v=[&](const char*n)->double&{return *ysfx_find_var(f,n);};
 auto run=[&](int x,int y,int blocks){
   double energy=0;
   for(int i=0;i<blocks;++i){
     v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=x&&!i;
     float a[128]={},b[128]={};float* io[]={a,b};
     ysfx_process_float(f,io,io,2,2,128);
     for(float z:a)energy+=z*z;
   }
   printf("%d energy %g Hz %g\n",x,energy,v("firsthz"));
   return energy;
 };
 assert(run(45,42,4)==0);
 assert(run(45,330,16)>0.001);
 assert(fabs(v("firsthz")-110)<0.1);
 for(int x:{285,420,690}){
   run(0,0,200);
   assert(v("testBurst")==0);
   assert(run(x,330,16)>0.000001);
 }
 assert(v("firsthz")>150);
 run(45,330,16);
 assert(!v("trying")&&run(0,0,4)==0);
 ysfx_free(f);ysfx_config_free(c);
}
