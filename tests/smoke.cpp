#include <ysfx.h>
#include <cstdio>
#include <initializer_list>
#include <cmath>
#include <cassert>
int main(int argc,char** argv){
 auto c=ysfx_config_new();
 ysfx_set_log_reporter(c,[](intptr_t,ysfx_log_level,const char*s){puts(s);});
 ysfx_register_builtin_audio_formats(c);
 ysfx_set_data_root(c,"./Data/");
 auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"BOAR.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000); ysfx_init(f);
 float a[256],b[256];float* io[]={a,b};
 auto run=[&](int n){double sum=0;
 while(n--){for(int i=0;i<256;i++)a[i]=b[i]=0.01*sin(i*0.17);
 ysfx_process_float(f,io,io,2,2,256);
 for(float x:a){assert(std::isfinite(x));sum+=x*x;}}
 return sum;};
 auto var=[&](const char*s){return *ysfx_find_var(f,s);};
 auto set=[&](int i,double x){ysfx_slider_set_value(f,i-1,x);};
 assert(run(8)==0 && var("source")==3 && var("bframes")==0);
 auto empty=ysfx_save_state(f);assert(empty);
 set(2,2);assert(run(100)>0 && var("frames")==401);
 assert(ysfx_load_state(f,empty));ysfx_state_free(empty);
 assert(run(8)==0 && var("source")==3);
 set(2,2);assert(run(12)>0);
 auto visible=[&](int i){return (ysfx_get_slider_visibility(f)>>(i-1))&1;};
 assert(visible(3)&&visible(37)&&!visible(31));
 set(37,2);run(1);assert(visible(31)&&!visible(3)&&visible(1));
 set(37,4);run(1);assert(!visible(3)&&!visible(31)&&visible(38));
 set(3,1);set(4,50);run(2);assert(fabs(var("cursor")-.5)<.001);
 set(3,0);set(5,-1);run(2);double start=var("cursor");run(32);
 assert(var("cursor")<start);
 set(6,1);run(1);start=var("cursor");run(30);assert(var("cursor")==start);
 set(6,0);set(3,2);set(5,1);set(4,0);
 ysfx_time_info_t t={120,1,2,4,{4,4}};ysfx_set_time_info(f,&t);run(2);
 assert(fabs(var("cursor")-.25)<.001);
 set(3,1);set(4,50);set(2,1);run(150);
 assert(var("frames")==50 && var("status")==1);
 set(9,1);set(15,1);run(20);
 printf("peak %.2f Hz\n",var("firsthz"));
 if(argc>1){
   assert(fabs(var("firsthz")-550)<8);
   set(4,25);run(10);assert(fabs(var("firsthz")-385)<8);
 } else assert(fabs(var("firsthz")-440)<2);
 set(26,1);set(4,0);set(27,8);run(2);
 assert(fabs(var("cursor")-.25)<.001);set(26,0);
 auto state=ysfx_save_state(f);assert(state);
 set(2,2);run(2);assert(var("frames")==401);
 assert(ysfx_load_state(f,state));run(3);assert(var("frames")==50);
 ysfx_state_free(state);
 // A is the demo. B uses an independent position inside the fixture.
 set(2,2);set(4,0);run(12);
 double low=var("firsthz");assert(fabs(low-110)<1);
 set(2,6);set(28,100);run(15);
 assert(var("bframes")==301 && fabs(var("firsthz")-165*exp(.025))<.3);
 set(29,1);set(30,50);set(2,4);run(100);
 assert(var("bframes")==50 && var("frames")==401);
 set(28,100);run(10);double high=var("firsthz");
 assert(fabs(high-(argc>1?550:440))<2);
 set(28,50);run(10);
 assert(fabs(var("firstA")-low)<.1 && fabs(var("firstB")-high)<.1);
 assert(fabs(var("firstMix")-.5)<.001);
 state=ysfx_save_state(f);assert(state);
 set(2,5);run(12);assert(var("bframes")==0);
 assert(ysfx_load_state(f,state));run(15);
 assert(var("bframes")==50 && fabs(var("firstMix")-.5)<.001);
 ysfx_state_free(state);
 // Project motion: use a stationary transport to check exact phase.
 auto seek=[&](double pos){t.playback_state=0;t.time_position=pos;ysfx_set_time_info(f,&t);run(10);};
 set(35,1);set(32,8);set(31,1);seek(0);
 assert(fabs(var("firsthz")-low)<.2);
 seek(4);assert(fabs(var("firsthz")-high)<.2);
 set(6,1);seek(0);assert(fabs(var("firsthz")-high)<.2);
 set(6,0);set(31,3);seek(2);assert(fabs(var("firstMix")-.5)<.001);
 set(31,2);seek(-3);double wander=var("firstMix");seek(6);seek(-3);
 assert(fabs(wander-var("firstMix"))<.001 && wander>=0 && wander<=1);
 set(33,0);seek(0);assert(fabs(var("firstMix")-.5)<.001);
 set(31,0);set(33,100);set(35,0);
 set(22,2);set(36,40);set(28,100);run(1);
 assert(var("fadeleft")==0);run(10);
 assert(var("fadeleft")==0);
 set(28,50);set(22,0);run(15);
 for(int count:{1,7,31,33,65,127,255}){
   ysfx_process_float(f,io,io,2,2,count);
   for(int i=0;i<count;i++)assert(std::isfinite(a[i]) && std::isfinite(b[i]));
 }
 // A right-channel-only input at -20 dBFS sits halfway from -40 to 0.
 set(37,4);set(38,1);set(39,-40);set(40,40);set(41,1);set(42,5);
 set(43,100);set(44,100);set(28,0);set(4,0);
 auto feed=[&](float level,int blocks){
   while(blocks--){
     for(int j=0;j<256;j++){a[j]=0;b[j]=level;}
     ysfx_process_float(f,io,io,2,2,256);
   }
 };
 feed(.1f,6);assert(visible(46)&&fabs(var("cursor")-.5)<.001);
 set(43,0);feed(.1f,8);assert(fabs(var("firstMix")-.5)<.001);
 set(6,1);feed(0,12);assert(fabs(var("response")-.5)<.001);
 set(6,0);feed(0,2);assert(var("response")==0);
 set(44,0);set(45,-12);feed(1,10);assert(fabs(var("firsthz")-55)<.2);
 state=ysfx_save_state(f);assert(state);
 set(38,0);feed(1,10);assert(fabs(var("firsthz")-110)<.2);
 assert(ysfx_load_state(f,state));ysfx_state_free(state);
 feed(1,10);assert(fabs(var("firsthz")-55)<.2);
 set(38,0);
 auto send=[&](uint8_t status,uint8_t key,uint8_t val,uint32_t offset=0){
   uint8_t bytes[]={status,key,val};
   ysfx_midi_event_t ev{0,offset,3,bytes};
   assert(ysfx_send_midi(f,&ev));
 };
 set(37,5);set(47,1);set(50,100);set(51,12);set(53,100);
 send(0x90,72,100,73);run(1);
 ysfx_midi_event_t out{};
 assert(ysfx_receive_midi(f,&out)&&out.offset==73&&out.data[1]==72);
 assert(var("midiShift")==12);
 send(0x90,67,90);send(0x91,83,90,50);run(1);assert(var("midiShift")==7);
 send(0x90,67,0);send(0xe0,0,0,110);run(1);assert(var("midiShift")==0);
 send(0x80,72,0);send(0xe0,127,127,255);run(1);assert(var("midiShift")==12);
 send(0xb0,1,64);run(2);assert(fabs(var("cursor")-64./127)<.001);
 send(0xb0,123,0);run(2);assert(var("midiShift")==0&&var("cursor")==0);
 state=ysfx_save_state(f);assert(state);
 send(0x90,72,100);set(2,1);run(2);
 assert(var("busy")==1&&var("midiShift")==12);
 assert(ysfx_load_state(f,state));ysfx_state_free(state);run(2);
 assert(var("busy")==0&&var("midiShift")==0&&var("frames")==401);
 set(51,0);set(56,50);set(4,50);send(0xe0,0,0);run(1);
 assert(var("cursor")==0&&var("midiShift")==0);
 send(0xe0,127,127);run(1);assert(var("cursor")==1);
 set(4,0);set(56,0);set(57,100);run(12);
 assert(fabs(var("firsthz")-high)<.2);
 set(47,0);send(0x90,72,100);run(1);assert(var("midiShift")==0);
 set(21,0);run(1);assert(fabs(a[1]-.01*sin(.17))<1e-7);
 set(21,100);set(22,1);set(12,1200);set(10,12);set(25,1);
 assert(run(100)>0);
 ysfx_free(f);ysfx_config_free(c);puts("PASS");
}
