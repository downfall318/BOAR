#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();
 auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"pointtest.jsfx",0)&&ysfx_compile(f,0));
 ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 v("browser")=v("solo")=v("hearLive")=v("previewPair")=1;
 auto event=[&](int x,int key){
   v("mouse_x")=x;v("mouse_y")=360;v("mouse_cap")=x?1:0;v("testKey")=key;
   float a[128]={},b[128]={};float* io[]={a,b};
   ysfx_process_float(f,io,io,2,2,128);
 };
 auto type=[&](int x,const char* keys){
   event(x,0);
   assert(v("pointFocus"));
   while(*keys)event(0,*keys++);
   assert(!v("pointFocus"));
 };
 type(180,".753219\r");assert(fabs(v("previewPitch")-.753219)<1e-7);
 type(400,"0.4\b625\r");assert(fabs(v("previewGain")-.625)<1e-7);
 type(700,"1\r");assert(v("previewQ")==1);
 type(700,"0.2\033");assert(v("previewQ")==1);
 type(700,"0\r");assert(v("previewQ")==0);
 type(700,"1.2\r\033");assert(v("previewQ")==0);
 puts("Point entry passed");
 ysfx_free(f);ysfx_config_free(c);
}
