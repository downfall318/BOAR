#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto v=[&](const char*n)->double&{return *ysfx_find_var(f,n);};
 auto set=[&](int i,double x){ysfx_slider_set_value(f,i-1,x);};
 set(2,2); // Explicit demo fixture.
 auto click=[&](int x=0,int y=0){
 v("mouse_x")=x;v("mouse_y")=y;
 for(int i=0;i<8;i++){v("mouse_cap")=i?0:1;float a[128]={},d[128]={};float* io[]={a,d};ysfx_process_float(f,io,io,2,2,128);}
 return v("firsthz");
 };
 set(3,1);set(15,1);set(9,1);click(420,68);
 assert(v("lane")==8);
 double base=click();set(4,25);double higher=click();
 click(155,145);assert(fabs(click(600,227)-300)<.01);
 set(10,12);set(4,0);assert(fabs(click()-300)<.01);
 set(10,0);double anchored=click(255,145);
 set(4,25);double moved=click();
 printf("relative %.2f %.2f, anchored %.2f %.2f\n",base,higher,anchored,moved);
 assert(fabs(anchored-300)<.1&&fabs(moved/anchored-higher/base)<.0001);
 auto state=ysfx_save_state(f);click(60,145);assert(fabs(click()-higher)<.01);
 assert(ysfx_load_state(f,state));assert(fabs(click()-moved)<.01);
 set(2,6);set(28,100);set(4,0);
 assert(fabs(click()-165*exp(.025))<.1);
 set(28,0);assert(fabs(click()-300)<.1);
 set(28,100);
 click(570,12);click(155,145);click(600,227);click(280,290);assert(v("changed")==64);
 click(220,44);assert(fabs(v("gcenter")-165*1.775)<1);
 assert(fabs(v("bulkHz")-300)<.1);
 click(435,290);assert(fabs(v("bulkHz")-300*1.775)<.2);
 click(610,290);click(170,44);assert(fabs(click()-300)<.1);
 click(440,290);click(795,44);click(440,290);
 assert(fabs(v("bulkHz")-300)<.1);
 click(50,145);click(150,290);assert(fabs(click()-165*exp(.025))<.1);
 // Distinct absolute targets must survive the blend, mute and reload.
 click(170,44);click(155,145);click(705,227);assert(fabs(click()-440)<.1);
 click(500,12);click(155,145);click(600,227);click(420,290);
 assert(fabs(click()-440)<.1);
 set(28,50);click();assert(fabs(v("firstA")-300)<.1 && fabs(v("firstB")-440)<.1);
 click(35,65);set(28,100);assert(fabs(click()-440)<.1&&v("liveCount")==1);
 set(28,0);click();assert(v("liveCount")==1 && v("firstMix")==0);
 click(35,65);assert(fabs(click()-300)<.1);
 auto pair=ysfx_save_state(f);click(705,227);
 assert(ysfx_load_state(f,pair));assert(fabs(click()-300)<.1);
 set(28,100);assert(fabs(click()-440)<.1);
 set(2,2);assert(fabs(click()-440)<.1);
 ysfx_state_free(pair);
 ysfx_state_free(state);ysfx_free(f);ysfx_config_free(c);
}
