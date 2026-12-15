#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto set=[&](int i,double x){ysfx_slider_set_value(f,i-1,x);};
 set(2,2); // Explicit demo fixture.
 auto run=[&](int down,float value){
 *ysfx_find_var(f,"mouse_x")=25;*ysfx_find_var(f,"mouse_y")=12;
 *ysfx_find_var(f,"mouse_cap")=down;
 float l[128],r[128];float *io[]={l,r};
 for(int i=0;i<128;i++)l[i]=r[i]=value;
 ysfx_process_float(f,io,io,2,2,128);
 double e=0;for(int i=0;i<128;i++)e+=fabs(l[i])+fabs(r[i]);return e;
 };
 set(18,-24);set(60,2);assert(run(0,.1)>0);
 assert(run(1,.1)==0);set(21,0);assert(run(0,.1)==0);
 set(21,100);set(60,0);set(18,-90);
 assert(run(1,0)==0);assert(run(0,0)==0);assert(run(0,.1)>0);
 set(2,9);assert(run(0,.1)==0);set(2,10);assert(run(0,.1)>0);
 ysfx_free(f);ysfx_config_free(c);puts("PASS");
}
