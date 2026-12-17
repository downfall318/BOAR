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
 auto get=[&](int i){double n;ysfx_read_vmem(f,int(v("pd"))+i,&n,1);return n;};
 click(200,390);click(110,325);assert(get(10)==1.5);
 click(170,390);click(135,369);
 assert(v("pdSelected")==15&&get(7)==0&&get(10)==1&&get(11)==0);
 assert(ysfx_slider_get_value(f,63)==0);
 click(170,390);click(135,325);assert(get(10)==1.5);
 auto state=ysfx_save_state(f);assert(state);
 click(170,390);click(135,347);assert(get(10)==2);
 ysfx_free(f);f=ysfx_new(c);
 assert(ysfx_load_file(f,"pads-ui.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 assert(ysfx_load_state(f,state));ysfx_state_free(state);run(1);assert(get(10)==1.5);
 click(170,390);click(135,347);assert(get(10)==2);
 click(170,390);click(135,325);assert(get(10)==1.5);
 click(170,390);click(135,347);click(640,390);assert(v("pdPage")==1);
 // Start on a silent slot. Drawing must activate it without a WAV.
 click(610,510);
 uint8_t play[]={144,57,112};ysfx_midi_event_t start={0,31,3,play};
 assert(ysfx_send_midi(f,&start));assert(run(40)==0);
 v("mouse_x")=220;v("mouse_y")=225;v("mouse_cap")=1;
 assert(run(30)>0.00001&&v("pdListening"));
 v("mouse_cap")=0;run(2);assert(!v("pdListening"));assert(v("frames")==257&&v("source")==4);
 assert(run(80)>0.001);
 assert(fabs(v("firsthz")-220)<3);
 // Copy a typed value directly, without pressing Enter.
 click(30,43);click(40,330);click(100,93); // MIDI base is the held A3
 run(4);
 auto typePoint=[&](const char* text){
   click(148,355);
   for(;*text;text++){v("keyTest")=*text;run(1);}
   v("keyTest")=13;run(1);
 };
 typePoint("A4");assert(!v("pointInvalid")&&fabs(v("previewPitch")-.75)<.00001);
 typePoint("440 Hz");assert(!v("pointInvalid")&&fabs(v("previewPitch")-.75)<.00001);
 typePoint("Bb3");assert(!v("pointInvalid")&&fabs(v("previewPitch")-(.5+1./48))<.00001);
 typePoint("C#4");assert(!v("pointInvalid")&&fabs(v("previewPitch")-(.5+4./48))<.00001);
 typePoint("20000 Hz");assert(v("pointInvalid"));
 v("keyTest")=27;run(1);
 click(148,355);
 for(char key:"0.625"){if(key){v("keyTest")=key;run(1);}}
 click(305,355);
 assert(v("browser")==0 && v("pdReceipt")==1);
 auto line=[&](int idx){double x;ysfx_read_vmem(f,int(v("active"))+idx*320+2,&x,1);return x;};
 for(int i=0;i<257;i++)assert(fabs(line(i)-6)<.001);
 click(30,43);click(40,330);assert(fabs(v("previewPitch")-.625)<.0001);
 click(495,330);click(725,330);click(720,92);
 assert(v("pdReceipt")==4 && v("browser")==0);
 auto edit=ysfx_save_state(f);assert(edit);
 click(220,150);assert(fabs(line(67)-6)>1);
 assert(ysfx_load_state(f,edit));ysfx_state_free(edit);run(1);
 for(int i=0;i<257;i++)assert(fabs(line(i)-6)<.001);
 v("manualRequest")=1;run(2);assert(v("frames")==2);
 click(600,510);assert(v("sxListen")==2);
 ysfx_slider_set_value(f,8,4);ysfx_slider_set_value(f,2,1);
 uint8_t data[]={144,57,100};ysfx_midi_event_t e={0,0,3,data};
 assert(ysfx_send_midi(f,&e));assert(run(150)>0.0001);
 click(445,390);assert(v("pdFreeze")==1);
 data[0]=128;assert(ysfx_send_midi(f,&e));run(600);
 assert(v("pdCount")==0&&run(50)>0.0001);
 click(445,390);assert(v("pdFreeze")==0);
 ysfx_slider_set_value(f,1,9);assert(run(5)==0);
 ysfx_free(f);ysfx_config_free(c);puts("Factory recall, project state, blank drawing, note/Hz/numeric copy, body solo, freeze and mute passed");
}
