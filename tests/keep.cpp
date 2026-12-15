#include <ysfx.h>
#include <cassert>
#include <cstdio>
int main(){
 auto c=ysfx_config_new(); auto f=ysfx_new(c);
 assert(ysfx_load_file(f,"headless.jsfx",0)&&ysfx_compile(f,0));ysfx_init(f);
 auto v=[&](const char*n)->double&{return *ysfx_find_var(f,n);};
 auto click=[&](int x,int y,int b=1){
 v("mouse_x")=x;v("mouse_y")=y;
 for(int i=0;i<4;i++){v("mouse_cap")=i?0:b;float a[128]={},d[128]={};float* io[]={a,d};ysfx_process_float(f,io,io,2,2,128);}
 printf("B %.0f grid %.0f live %.0f\n",v("editB"),v("shown"),v("liveCount"));
 };
 ysfx_slider_set_value(f,1,2);click(0,0);
 ysfx_slider_set_value(f,1,6);
 click(30,44);click(760,305,9);click(50,120,9);click(250,70);
 assert(v("shown")==2&&v("liveCount")==44);
 click(570,12);assert(v("shown")==64);
 click(150,120);click(250,70);assert(v("shown")==1&&v("liveCount")==3);
 click(500,12);assert(v("shown")==2);
 click(30,44);assert(v("liveCount")==3);
 ysfx_slider_set_value(f,27,100);click(0,0);assert(v("liveCount")==3);
 auto state=ysfx_save_state(f);click(30,44);click(570,12);click(600,70);assert(v("shown")==64);
 assert(ysfx_load_state(f,state));click(0,0);assert(v("shown")==1);
 ysfx_state_free(state);ysfx_free(f);ysfx_config_free(c);
}
