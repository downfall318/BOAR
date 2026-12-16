#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();
 ysfx_set_log_reporter(c,[](intptr_t,ysfx_log_level,const char*s){fprintf(stderr,"%s\n",s);});
 auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"try.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 auto run=[&](int blocks){
   double e=0;
   while(blocks--){
     float a[256]={},b[256]={};float* io[]={a,b};
     ysfx_process_float(f,io,io,2,2,256);
     for(float x:a){assert(std::isfinite(x));e+=x*x;}
   }
   return e;
 };
 auto click=[&](int x,int y){
   v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=1;run(1);v("mouse_cap")=0;run(2);
 };
 auto midi=[&](int status,int key,int vel){
   uint8_t data[]={uint8_t(status),uint8_t(key),uint8_t(vel)};
   ysfx_midi_event_t msg={0,47,3,data};assert(ysfx_send_midi(f,&msg));
 };
 auto voice=[&](int offset){double x;ysfx_read_vmem(f,55000+offset,&x,1);return x;};
 click(150,15);assert(v("pageOpen"));
 click(156,115);assert(!v("pageOpen") && ysfx_slider_get_value(f,36)==3);
 if(ysfx_find_var(f,"ctrlPanelH")){
   // Larger windows show the parameter panel and the original editor together.
   v("uiTestHeight")=920;run(1);
   assert(v("ctrlPanelH")==232&&v("ctrlCols")==1);
   click(475,106);assert(fabs(ysfx_slider_get_value(f,20)-50)<1.0);
   v("mouse_x")=475;v("mouse_y")=106;v("mouse_cap")=2;run(1);v("mouse_cap")=0;run(1);
   assert(fabs(ysfx_slider_get_value(f,20)-35)<.01);
   click(760,106);assert(v("ctrlEdit")==21);
   v("keyTest")='6';run(1);v("keyTest")='2';run(1);v("keyTest")=13;run(1);
   assert(!v("ctrlEdit")&&fabs(ysfx_slider_get_value(f,20)-62)<.01);
   v("mouse_x")=475;v("mouse_y")=106;v("mouse_cap")=2;run(1);v("mouse_cap")=0;run(1);
   click(795,146);assert(v("ctrlMenu")==22&&ysfx_slider_get_value(f,21)==0);
   click(int(v("ctrlMenuX"))+20,int(v("ctrlMenuY"))+30);
   assert(!v("ctrlMenu")&&ysfx_slider_get_value(f,21)==1);
   v("mouse_x")=400;v("mouse_y")=146;v("mouse_cap")=2;run(1);v("mouse_cap")=0;run(1);
   click(30,int(v("ctrlPanelH"))+43);assert(v("browser"));
   click(30,int(v("ctrlPanelH"))+43);assert(!v("browser"));
   v("uiTestHeight")=740;run(1);assert(v("ctrlPanelH")==144&&v("ctrlCols")==2);
   click(760,15);assert(v("ctrlCollapsed")&&!v("ctrlPanelH"));
   v("uiTestHeight")=536;run(1);
   click(160,44);assert(v("ctrlMenu")==300);
   click(int(v("ctrlMenuX"))+15,int(v("ctrlMenuY"))+30);
   assert(!v("ctrlMenu")&&v("selected")==16);
   click(110,44);assert(v("ctrlMenu")==300);
   click(int(v("ctrlMenuX"))+15,int(v("ctrlMenuY"))+10);
   assert(!v("ctrlMenu")&&v("selected")==0);
 }
 click(150,15);click(156,35);assert(ysfx_slider_get_value(f,36)==0);
 click(30,43);click(40,330);
 assert(v("sxTrying")&&v("sxTryMidi")&&run(2)==0);
 midi(149,57,110);double e=run(90);
 printf("energy %.9f pitch %.2f Q %.2f\n",e,voice(9),voice(10));fflush(stdout);
 assert(e>1e-9 && fabs(voice(9)-220)<.01);
 double q=voice(10),gain=voice(11);
 click(725,331);assert(voice(10)>1.7*q);
 click(495,331);assert(voice(11)>1.7*gain);
 click(285,331);assert(fabs(voice(9)-440)<5);
 click(36,358);assert(fabs(voice(9)-220)<.01);
 midi(149,69,100);run(3);assert(fabs(voice(9)-440)<.01);
 midi(133,69,0);run(3);assert(fabs(voice(9)-220)<.01);
 midi(229,127,127);run(4);assert(fabs(voice(9)-246.94)<.1);
 click(40,330);assert(!v("sxTrying")&&!v("solo")&&v("source")==3&&run(3)==0);
 // Empty-bank copy seeds only the chosen slot at the MIDI base.
 click(40,330);click(285,330);click(720,92);
 assert(!v("browser")&&v("source")==4&&v("frames")==2);
 double slot[10];ysfx_read_vmem(f,int(v("active")),slot,10);
 assert(fabs(slot[0]-246.94)<.1&&slot[1]==1&&fabs(slot[2]-12)<.2&&slot[5]==0);
 click(30,43);
 bool pads=ysfx_find_var(f,"routeMidi")!=nullptr;
 if(pads)v("manualRequest")=1;else ysfx_slider_set_value(f,1,2);
 run(2);click(40,330);
 assert(v("sxTrying")&&!v("sxTryMidi")&&run(10)>0);
 click(100,93);assert(fabs(voice(9)-246.94)<.1);
 click(40,93);run(80);assert(voice(9)<140);
 // Replace only the selected lane across all source frames.
 auto mem=[&](int addr){double x;ysfx_read_vmem(f,addr,&x,1);return x;};
 click(285,330);click(495,330);click(725,330);
 double st=48*(v("previewPitch")-.5),db=48*(v("previewGain")-.5);
 double qOct=8*(v("previewQ")-.5);
 click(305,355);
 assert(!v("browser")&&!v("previewPair")&&v("lane")==0);
 for(int j=0;j<int(v("frames"));j++){
   int a=int(v("active"))+320*j;
   assert(fabs(mem(a+2)-st)<.0001&&mem(a+3)==0&&mem(a+4)==0&&mem(a+7)==0);
 }
 click(30,43);click(40,330);
 assert(fabs(48*(v("previewPitch")-.5)-st)<.0001);
 assert(voice(59)==0);
 click(35,72);assert(v("sxTrying") && v("sxInMix") && !v("solo") && voice(59)>0);
 click(495,330);assert(v("sxInMix") && voice(59)>0);
 click(35,72);assert(v("sxTrying") && !v("sxInMix") && voice(59)==0);
 click(540,355);
 assert(!v("browser")&&v("lane")==1&&fabs(mem(int(v("active"))+3)-db)<.0001);
 click(30,43);click(40,330);click(725,330);click(780,355);
 assert(!v("browser")&&v("lane")==2&&fabs(mem(int(v("active"))+4)-qOct)<.0001);
 if(pads)v("manualRequest")=2;else ysfx_slider_set_value(f,1,6);run(4);
 click(30,43);click(570,12);click(40,330);
 click(285,330);click(495,330);click(725,330);click(720,92);
 assert(!v("browser")&&v("editB"));
 for(int j=0;j<int(v("bframes"));j++){
   int b=int(v("secondary"))+320*j;
   assert(fabs(mem(b+2)-st)<.0001&&fabs(mem(b+3)-db)<.0001&&fabs(mem(b+4)-qOct)<.0001);
   assert(mem(b+7)==0);
 }
 auto saved=ysfx_save_state(f);assert(saved);
 if(pads)v("manualRequest")=2;else ysfx_slider_set_value(f,1,6);run(2);
 assert(ysfx_load_state(f,saved));ysfx_state_free(saved);run(2);
 assert(fabs(mem(int(v("secondary"))+320*(int(v("bframes"))-1)+4)-qOct)<.0001);
 click(30,43);click(570,12);click(40,330);
 assert(fabs(48*(v("previewPitch")-.5)-st)<.0001);
 assert(fabs(48*(v("previewGain")-.5)-db)<.0001);
 assert(fabs(8*(v("previewQ")-.5)-qOct)<.0001);
 click(40,330);click(30,43);
 v("manualRequest")=1;run(5);click(500,12);click(30,43);click(40,330);
 click(285,330);click(305,355);run(80);
 assert(fabs(voice(9)-220)<3);
 auto manual=ysfx_save_state(f);assert(manual);
 ysfx_free(f);f=ysfx_new(c);
 assert(ysfx_load_file(f,"try.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 assert(ysfx_load_state(f,manual));ysfx_state_free(manual);run(8);
 assert(fabs(voice(9)-220)<3);
 click(30,43);click(40,330);run(80);
 assert(fabs(voice(9)-220)<3&&fabs(v("previewPitch")-.75)<.01);
 ysfx_free(f);ysfx_config_free(c);puts("MIDI Try, mix, menu and persistence passed");
}
