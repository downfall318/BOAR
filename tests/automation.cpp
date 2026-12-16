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
 auto a=load("BOAR Automation.jsfx"),b=load("BOAR + Strex.jsfx");
 auto set=[&](int i,double v){ysfx_slider_set_value(b,i-1,v);};
 set(3,1);set(15,1);set(9,1);
 *ysfx_find_var(b,"manualRequest")=1;
 auto run=[&](int morph,bool bypass=false){
   set(28,morph);
   for(int i=0;i<10;i++){
     float l[128]={},r[128]={};float* io[]={l,r};
     ysfx_midi_event_t e;
     if(!bypass){
       ysfx_process_float(a,io,io,2,2,128);
       while(ysfx_receive_midi(a,&e)) assert(ysfx_send_midi(b,&e));
     }
     ysfx_process_float(b,io,io,2,2,128);
     assert(!ysfx_receive_midi(b,&e));
   }
   return *ysfx_find_var(b,"firsthz");
 };
 auto gain=[&](){ double g;ysfx_read_vmem(b,55000+3072+11,&g,1);return g;};
 double x=run(0);*ysfx_find_var(b,"manualRequest")=2;double y=run(100);
 double initial=gain();assert(initial>0);
 assert(x>0&&y>0);
 ysfx_slider_set_value(a,0,.75);
 ysfx_slider_set_value(a,3,.375);
 run(100);assert(fabs(gain()/initial-pow(10,-6./20))<.001);
 double u=run(0),v=run(100),w=run(50);
 printf("A %f -> %f B %f -> %f half %f\n",x,u,y,v,w);
 assert(fabs(u/x-2)<.001&&fabs(v/y-1)<.001&&fabs(w/u-1)<.001);
 ysfx_slider_set_value(a,2,.25);
 assert(fabs(run(100)/y-.5)<.001&&fabs(run(0)/x-2)<.001);
 assert(fabs(run(0,true)/x-1)<.001);
 uint8_t note[]={144,60,100};
 ysfx_midi_event_t msg={0,17,3,note};
 assert(ysfx_send_midi(a,&msg));
 float l[128]={},r[128]={};float* io[]={l,r};
 ysfx_process_float(a,io,io,2,2,128);
 while(ysfx_receive_midi(a,&msg)) assert(ysfx_send_midi(b,&msg));
 ysfx_process_float(b,io,io,2,2,128);
 assert(ysfx_receive_midi(b,&msg)&&msg.offset==17&&msg.size==3&&msg.data[1]==60);
 assert(!ysfx_receive_midi(b,&msg));
}
