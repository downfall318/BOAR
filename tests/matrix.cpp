// Run with tests/pads_ui.py, which runs the UI in a headless host.
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();
 ysfx_set_log_reporter(c,[](intptr_t,ysfx_log_level,const char*s){fprintf(stderr,"%s\n",s);});
 auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"pads-ui.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 auto run=[&](int blocks){
    double sum=0;
    while(blocks--){
      float a[256]={},b[256]={};float* io[]={a,b};
      ysfx_process_float(f,io,io,2,2,256);
      for(float x:a){assert(std::isfinite(x));sum+=x*x;}
    }
    return sum;
 };
 auto click=[&](int x,int y){
   v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=1;run(1);v("mouse_cap")=0;run(1);
 };
 auto cfg=[&](int i){double n;ysfx_read_vmem(f,int(v("mxCfg"))+i,&n,1);return n;};
 auto drag=[&](int x,int y,int dy){
   v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=1;run(1);
   v("mouse_y")=y-dy;run(1);v("mouse_cap")=0;run(1);
 };
 assert(!cfg(0)&&!cfg(1)&&!cfg(3));
 click(750,390);assert(v("mxOpen"));
 assert(v("mxSource")==0&&!v("mxTarget"));
 drag(26,78,50);assert(!cfg(3)); // self link disabled
 drag(88,78,60);assert(cfg(3)==1&&cfg(4)==1&&fabs(cfg(5)-.6)<.001);
 click(80,48);assert(v("mxPick"));
 click(85,78);assert(!v("mxPick")&&v("mxSource")==1);
 drag(26,78,15);assert(cfg(3)==1&&fabs(cfg(5)-.75)<.001); // reverse is the same link
 click(210,48);assert(v("mxPick")); // chevron opens source picker
 click(35,78);assert(!v("mxPick")&&v("mxSource")==0);
 click(450,48);assert(v("mxTarget")==1);
 drag(26,78,70);assert(cfg(3)==2&&cfg(6)==64);
 click(290,48);assert(v("mxSource")==64);
 click(380,48);assert(!v("mxTarget"));
 assert(cfg(3)==2&&fabs(cfg(7)-.7)<.001);
 click(790,130);click(790,160);click(790,190);
 auto state=ysfx_save_state(f);assert(state);
 click(545,345);click(545,345);assert(!cfg(3));
 ysfx_free(f);f=ysfx_new(c);
 assert(ysfx_load_file(f,"pads-ui.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 assert(ysfx_load_state(f,state));ysfx_state_free(state);run(1);
 assert(cfg(3)==2&&cfg(0)>.9&&cfg(1)>.9&&cfg(2)>.9);
 v("manualRequest")=1;run(4);assert(v("mxN")==1);
 v("manualRequest")=2;run(4);assert(v("mxN")==2);
 auto midi=[&](int st,int key){
   uint8_t data[]={uint8_t(st),uint8_t(key),100};ysfx_midi_event_t e={0,0,3,data};
   assert(ysfx_send_midi(f,&e));
 };
 midi(144,57);assert(run(180)>0);
 assert(fabs(v("mxBody"))>1e-9&&v("mxReturn")>.05);
 midi(128,57);midi(144,69);assert(run(200)>0);
 assert(v("mxCount")==2&&v("pdHeld")==1&&v("mxSym")>.05);
 click(750,390);click(520,190);run(3);assert(!v("mxN"));
 ysfx_slider_set_value(f,1,9);assert(run(5)==0);
 ysfx_slider_set_value(f,1,10);run(4);
 click(730,508);assert(v("pdPage")==2);
 click(60,420);assert(!v("routeMidi"));midi(144,57);run(20);assert(!v("pdHeld"));
 click(60,420);assert(v("routeMidi"));midi(144,57);assert(run(180)>0.0001);
 click(60,450);assert(!v("routeStrex"));
 click(260,450);assert(!v("routeStrexBody"));
 click(460,450);assert(!v("routeBoar"));
 assert(run(20)<1e-12);
 auto routing=ysfx_save_state(f);assert(routing);
 v("routeStrex")=v("routeStrexBody")=v("routeBoar")=1;
 assert(ysfx_load_state(f,routing));ysfx_state_free(routing);run(1);
 assert(!v("routeStrex")&&!v("routeStrexBody")&&!v("routeBoar"));
 ysfx_free(f);ysfx_config_free(c);puts("Matrix edits, state, A/B links, bridge and routing passed");
}
