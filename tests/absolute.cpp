// Run tests/editor.py first to expose the editor to the headless host.
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();
 auto load=[&](const char* file){
   auto f=ysfx_new(c);assert(ysfx_load_file(f,file,0)&&ysfx_compile(f,0));
   ysfx_init(f);return f;
 };
 auto a=load("BOAR Automation.jsfx"),b=load("headless.jsfx");
 auto var=[&](const char*n)->double&{return *ysfx_find_var(b,n);};
 auto set=[&](int i,double v){ysfx_slider_set_value(b,i-1,v);};
 set(2,2); // Explicit demo fixture.
 auto click=[&](int x=0,int y=0,bool bypass=false){
   var("mouse_x")=x;var("mouse_y")=y;
   for(int i=0;i<5;i++){
     var("mouse_cap")=i==0 && x>0;
     float l[128]={},r[128]={};float* io[]={l,r};
     ysfx_midi_event_t e;
     if(!bypass){
       ysfx_process_float(a,io,io,2,2,128);
       while(ysfx_receive_midi(a,&e)) assert(ysfx_send_midi(b,&e));
     }
     ysfx_process_float(b,io,io,2,2,128);
     assert(!ysfx_receive_midi(b,&e));
   }
   return var("firsthz");
 };
 auto check=[](double actual,double expected){
   printf("%.4f Hz expected %.4f\n",actual,expected);
   assert(fabs(actual-expected)<.025);
 };
 click(410,68);assert(var("lane")==8);
 click(510,350);assert(var("frames")==401);click(510,350);
 assert(var("frames")==2);check(click(),110);
 click(690,350);click(690,350);assert(var("bframes")==2);
 assert(var("liveCount")==128);
 click(280,350);check(click(),440);
 set(10,12);
 ysfx_slider_set_value(a,0,.5-100./856);check(click(),340);
 ysfx_slider_set_value(a,0,.5+100./39120);check(click(),540);
 check(click(0,0,true),110);
 click(565,12);click(360,350);set(28,100);
 ysfx_slider_set_value(a,2,81./138);check(click(),880);
 set(28,50);check(click(),540);
 auto state=ysfx_save_state(b);
 click(205,350);assert(ysfx_load_state(b,state));check(click(),540);
 set(28,0);check(click(),540);
 ysfx_state_free(state);ysfx_free(a);ysfx_free(b);ysfx_config_free(c);
}
