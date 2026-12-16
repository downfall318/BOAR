// Run with tests/pads_ui.py /path/to/manual_entry (same headless UI harness).
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 auto c=ysfx_config_new();auto f=ysfx_new(c);
 ysfx_set_log_reporter(c,[](intptr_t,ysfx_log_level,const char*s){fprintf(stderr,"%s\n",s);});
 assert(ysfx_load_file(f,"pads-ui.jsfx",0)&&ysfx_compile(f,0));
 ysfx_set_sample_rate(f,48000);ysfx_init(f);
 auto v=[&](const char*n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
 auto run=[&](){float a[256]={},b[256]={};float*io[]={a,b};ysfx_process_float(f,io,io,2,2,256);};
 auto click=[&](int x,int y){v("mouse_x")=x;v("mouse_y")=y;v("mouse_cap")=1;run();v("mouse_cap")=0;run();};
 auto type=[&](int y,const char*s){click(330,y);for(;*s;s++){v("keyTest")=*s;run();}v("keyTest")=13;run();};
 auto val=[&](int side,int row,int slot,int lane){double x;ysfx_read_vmem(f,int(v(side?"secondary":"active"))+320*row+5*slot+2+lane,&x,1);return x;};
 auto near=[](double a,double b){assert(std::abs(a-b)<1e-5);};
 click(650,14);assert(v("meOpen"));
 type(98,"2");type(126,"0.25");type(154,"0.75");type(210,"-12");type(238,"12");
 click(200,400);assert(!v("meOpen")&&v("frames")==257);
 near(val(0,63,1,0),0);near(val(0,64,1,0),-12);near(val(0,128,1,0),0);
 near(val(0,192,1,0),12);near(val(0,193,1,0),0);near(val(0,64,0,0),0);
 near(val(0,64,1,1),0);
 // Independent B bank and square gain modulation.
 v("manualRequest")=2;run();assert(v("bframes")==2);
 click(650,14);click(360,68);type(98,"3");
 click(390,182);type(210,"-6");type(238,"6");
 click(410,266);type(294,"1");type(350,"25");click(200,400);
 assert(!v("meOpen")&&v("bframes")==257);
 near(val(1,0,2,1),6);near(val(1,64,2,1),-6);near(val(0,64,1,0),-12);
 // Normalized time and values, with a four-second source duration.
 v("duration")=4;click(650,14);assert(v("meOpen"));
 click(300,68);type(98,"4");click(300,182);
 click(600,126);assert(v("meTimeNorm"));
 click(600,210);assert(v("meValueNorm"));
 type(126,"0.25");type(154,"0.75");type(210,"0.25");type(238,"0.75");
 // Switch back to physical units and verify the conversion preserves the curve.
 click(600,126);assert(!v("meTimeNorm"));click(600,210);assert(!v("meValueNorm"));
 click(300,182);click(200,400);assert(!v("meOpen"));
 near(val(0,64,3,0),-12);near(val(0,192,3,0),12);
 // Direct normalized application on Q.
 click(650,14);type(98,"5");click(480,182);
 click(600,126);click(600,210);
 type(126,"0");type(154,"1");type(210,"0");type(238,"1");
 click(200,400);assert(!v("meOpen"));
 near(val(0,0,4,2),-4);near(val(0,128,4,2),0);near(val(0,256,4,2),4);
 auto state=ysfx_save_state(f);assert(state);assert(ysfx_load_state(f,state));ysfx_state_free(state);run();
 near(val(0,64,1,0),-12);near(val(1,0,2,1),6);
 ysfx_free(f);ysfx_config_free(c);puts("Manual entry: interval, slot isolation, bank isolation and persistence passed");
}
