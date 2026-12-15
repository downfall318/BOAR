#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"lanetest.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 auto set=[&](int i,double x){ysfx_slider_set_value(f,i-1,x);};
 set(2,2); // Explicit demo fixture.
 set(3,1);set(9,1);set(60,1);set(25,0);
 auto play=[&](double p,double gain){
 v("testPitch")=.5+p/48;v("testStrength")=.5+gain/48;v("testQ")=.5;
 double e=0;
 for(int j=0;j<40;j++){float a[256]={},b[256]={};float* io[]={a,b};
 ysfx_process_float(f,io,io,2,2,256);
 if(j>10)for(float x:a)e+=x*x;
 }
 printf("%g %g %g\n",p,v("firsthz"),v("testPitch"));
 assert(fabs(v("firsthz")-110*exp2(p/12))<.01);
 return e;};
 auto base=play(5,0);auto raised=play(5,6);
 assert(fabs(10*log10(raised/base)-6)<.2);
 play(-5,0);play(0,0);
 // A live preview replaces existing ramps. Expiry restores them.
 v("browser")=v("hearLive")=v("solo")=1;
 auto render=[&](){
   float a[256]={},b[256]={};float* io[]={a,b};
   ysfx_process_float(f,io,io,2,2,256);
 };
 v("testPitch")=.25;render();
 auto q=v("trialMeasuredQ"),g=v("trialMeasuredGain");
 assert(q>0 && g>0);
 v("previewPair")=1;v("previewPitch")=.75;
 v("previewGain")=.625;v("previewQ")=.625;render();
 assert(fabs(v("firsthz")-220)<.01);
 assert(fabs(v("trialMeasuredQ")/q-2)<.001);
 assert(fabs(20*log10(v("trialMeasuredGain")/g)-6)<.01);
 v("testClock")=1;render();
 assert(fabs(v("firsthz")-55)<.01 && fabs(v("trialMeasuredQ")-q)<.001);
 puts("Lane DSP passed");ysfx_free(f);ysfx_config_free(c);
}
