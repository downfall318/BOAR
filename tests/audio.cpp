// Measure actual stereo output, independent of JSFX diagnostics.
#include <ysfx.h>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <algorithm>
int main(){
 auto c=ysfx_config_new();
 ysfx_register_builtin_audio_formats(c);
 ysfx_set_data_root(c,"./Data/");
 for(int rate:{44100,48000,96000}){
  auto f=ysfx_new(c);
  assert(ysfx_load_file(f,"BOAR.jsfx",0)&&ysfx_compile(f,0));
  ysfx_set_sample_rate(f,rate);ysfx_init(f);
  auto set=[&](int n,double x){ysfx_slider_set_value(f,n-1,x);};
  set(3,1);set(9,1);set(10,24);set(12,100);set(25,0);
  float l[1024],r[1024];float *io[]={l,r};
  auto block=[&](int n,float impulse){
   std::fill_n(l,n,0.f);std::fill_n(r,n,0.f);l[0]=impulse;
   ysfx_process_float(f,io,io,2,2,n);
  };
  block(512,0);
  int first=-1,last=0,crossings=0;
  double start=0,end=0,prev=0;
  for(int i=0;i<rate/2;){
   int n=std::min(511,rate/2-i);
   block(n,i?0:1);
   for(int j=0;j<n;j++,i++){
    assert(std::isfinite(l[j])&&fabs(r[j])<1e-12);
    if(prev<0&&l[j]>=0){if(first<0)first=i;last=i;crossings++;}
    prev=l[j];
    if(i<rate/20)start+=prev*prev;
    if(i>=rate*4/10&&i<rate*45/100)end+=prev*prev;
   }
  }
  double hz=rate*double(crossings-1)/(last-first),decay=10*log10(end/start);
  printf("%d Hz: %.3f Hz, %.2f dB after 400 ms\n",rate,hz,decay);
  assert(start>0&&fabs(hz-440)<.1&&fabs(decay+48.03)<.15);
  set(2,3);block(127,0);
  for(int i=0;i<127;i++)assert(fabs(l[i])<1e-12);
  set(60,1);set(10,0);set(15,1);
  for(int j=0;j<8;j++)block(1024,0);
  auto power=[&](){double e=0;for(int j=0;j<1024;j++){
    assert(fabs(l[j]-r[j])<1e-7);e+=l[j]*l[j];}return e;};
  double base=power();assert(base>0);
  set(61,6);block(1024,0);block(1024,0);
  assert(power()>2.8*base);
  set(60,0);for(int j=0;j<8;j++)block(1024,0);
  assert(power()<1e-10);
  ysfx_free(f);
 }
 ysfx_config_free(c);
}
