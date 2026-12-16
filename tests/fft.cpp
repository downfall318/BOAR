// Integration regression: run fft_fixture.py first. Requires compiled ysfx.
#include <ysfx.h>
#include <cassert>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <filesystem>
#include <string>
int main(){
  const char* tmp="boar-fft-test.jsfx";
  std::ifstream src("BOAR + Strex.jsfx");assert(src);
  std::string code((std::istreambuf_iterator<char>(src)),{});
  const auto pos=code.find("@block\n");assert(pos!=std::string::npos);
  const auto wav=std::filesystem::absolute("Data/BOAR/fft-modal.wav").generic_string();
  assert(wav.find('"')==std::string::npos);
  code.insert(pos+7,
    "testPadPreset ? (pdPreset(2);testPadPreset=0;);\n"
    "testDrop ? (strcpy(#droppedPath,\""+wav+"\");pendingDrop=testDrop;testDrop=0;);\n"
    "testExcFile ? (testExcFile=0;strcpy(#pdExcPath,\""+wav+"\");pdExcRequest=4;);\n"
    "testNeutralExport ? (testNeutralExport=0;pdNeuExportSide=0;pdNeuExportN=diagInfo[];pdNeuExportSR=diagInfo[1];pdNeuExportHop=max(256,ceil(pdNeuExportSR*0.01));pdNeuExportSize=2048;pdNeuExportRows=ceil((pdNeuExportN-1)/pdNeuExportHop)+1;pdNeuExportDone=0;pdNeuExportAt=0;pdNeuExportToken=123;gmem[65538]=123;gmem[65536]=-1;pdNeuExportRun=1;);\n"
    "testExportProbe ? (testExportProbe=0;testExportEnergy=0;testI=0;loop(2*pdNeuExportN,testExportEnergy+=sqr(gmem[131072+testI]);testI+=1;);testExportState=gmem[65536];gmem[65536]=0;);\n"
    "testProbe ? (testProbe=0;testA=testB=testQA=testQB=testEnergy=testTail=testQStart=testQEnd=0;"
    "testI=0;loop(64,testF=centers[testI];"
    "abs(testF-150)<8 ? (testA=testF;testQA=aq[testI];testQStart=qMap[30*64+testI];testQEnd=qMap[150*64+testI];);"
    "abs(testF-700)<15 ? (testB=testF;testQB=aq[testI];);"
    "testEnergy+=sqr(active[320*30+5*testI+1]/peak);"
    "testTail+=sqr(active[320*150+5*testI+1]/peak);testI+=1;););\n");
  std::ofstream(tmp)<<code;
  auto c=ysfx_config_new();ysfx_register_builtin_audio_formats(c);ysfx_set_data_root(c,"./Data/");
  auto make=[&](){auto f=ysfx_new(c);assert(ysfx_load_file(f,tmp,0)&&ysfx_compile(f,0));ysfx_set_sample_rate(f,48000);ysfx_init(f);return f;};
  auto f=make();
  auto var=[&](const char* n)->double&{auto p=ysfx_find_var(f,n);assert(p);return *p;};
  auto set=[&](int id,double v){ysfx_slider_set_value(f,id-1,v);};
  auto block=[&](){float x[256]={},y[256]={};float* io[]={x,y};ysfx_process_float(f,io,io,2,2,256);for(int i=0;i<256;i++)assert(std::isfinite(x[i])&&std::isfinite(y[i]));};
  auto analyze=[&](int mode,int bank){set(58,mode);var("testDrop")=bank;block();for(int i=0;i<10000&&var("busy");i++)block();assert(!var("busy")&&var("status")==1);};
  auto check=[&](){var("testProbe")=1;block();assert(var("frames")==200);
    printf("f %.2f / %.2f; Q %.2f / %.2f; energy %.5g -> %.5g\n",var("testA"),var("testB"),var("testQA"),var("testQB"),var("testEnergy"),var("testTail"));
    assert(var("testA")>0&&var("testB")>0); // anti-phase stereo must survive
    assert(var("testQA")>30&&var("testQA")<100); // pi*150/8 = 58.9
    assert(var("testQB")>65&&var("testQB")<210); // pi*700/18 = 122.2
    assert(var("testEnergy")>0.0001&&var("testTail")<var("testEnergy")*.01);
    assert(var("testQStart")>0&&var("testQEnd")>0);
  };
  analyze(1,1);check();
  assert(var("diagLen")==48000&&var("diagResE")<var("diagSrcE")*.5);
  for(int mode=3;mode<=5;mode++){set(60,mode);block();}set(60,0);
  analyze(2,2);assert(var("bframes")==200);check();
  assert(std::abs(var("diagResE")/var("diagSrcE")-1)<1e-6);
  auto state=ysfx_save_state(f);assert(state);ysfx_free(f);f=make();
  assert(ysfx_load_state(f,state));block();check();assert(var("bframes")==200);
  ysfx_state_free(state);
  analyze(0,1);assert(var("frames")==200);
  analyze(3,1);assert(var("frames")==200);
  // Body estimate must fall back on non-harmonic material and finish an
  // actual forward render, with finite output in all diagnostic modes.
  analyze(4,1);
  assert(var("diagLen")==48000&&var("rcWrite")==var("diagLen"));
  assert(var("diagSrcE")>0&&var("rcExcE")>0&&std::isfinite(var("diagResE")));
  printf("Body reconstruction error: %.2f dB\\n",
      10*std::log10(std::max(1e-12,var("diagResE")/var("diagSrcE"))));
  for(int mode=3;mode<=6;mode++){set(60,mode);block();}
  set(60,0);
  // Capture inverse excitation from A, independent of transient analysis audio.
  var("pdExcRequest")=2;block();
  assert(var("pdExcSource")==1&&var("pdExcN")==48000&&var("pdExcPeak")>0);
  // Fit must operate on matching source, excitation and forward body render.
  var("pdFitAuto")=0;var("pdFitNote")=57;var("pdFitRequest")=1;block();
  assert(var("pdFitRun")>0);
  for(int i=0;i<1000&&var("pdFitRun");i++)block();
  assert(!var("pdFitRun")&&var("pdFitBins")>7);
  assert(var("pdFitStatus")==2||var("pdFitStatus")==-4);
  if(var("pdFitValid")){
    assert(var("pdFitAfter")<var("pdFitBefore"));
    assert(var("pdFitT60")>=.05&&var("pdFitT60")<=8);
    assert(var("pdFitDisp")>=0&&var("pdFitDisp")<=.7);
    assert(std::abs(var("pdFitTune"))<=40&&var("pdFitBridge")<=.08);
    var("pdFitUse")=0;block();assert(!var("pdFitActive"));
    var("pdFitUse")=1;block();assert(var("pdFitActive"));
  }
  const bool fitted=var("pdFitValid")!=0;
  // Neutral export must leave the captured source and accepted fit unchanged.
  var("testNeutralExport")=1;block();
  for(int i=0;i<1000&&var("pdNeuExportRun");i++)block();
  assert(!var("pdNeuExportRun")&&var("pdNeuExportAt")==48000);
  var("testExportProbe")=1;block();assert(var("testExportState")==1&&var("testExportEnergy")>0);
  assert(var("pdExcSource")==1&&var("pdExcN")==48000&&(var("pdFitValid")!=0)==fitted);
  auto midi=[&](int status,int key,int vel){
    uint8_t d[]={uint8_t(status),uint8_t(key),uint8_t(vel)};
    ysfx_midi_event_t e={0,0,3,d};assert(ysfx_send_midi(f,&e));
  };
  auto cursor=[&](int slot){double x=0;ysfx_read_vmem(f,int(var("pv"))+64*slot+48,&x,1);return x;};
  var("pdExcMode")=0;var("pdExcTrack")=0;var("pdExcRate")=1;
  midi(144,60,100);for(int i=0;i<8;i++)block();
  assert(var("pdHeld")==1&&cursor(0)>0);
  midi(144,67,100);block();assert(var("pdHeld")==2&&cursor(0)>cursor(1)&&cursor(1)>0);
  for(int i=0;i<200;i++)block();assert(cursor(0)>=var("pdExcN"));
  auto stopped=cursor(0);block();assert(cursor(0)==stopped);
  midi(176,120,0);block();assert(var("pdHeld")==0);
  auto excState=ysfx_save_state(f);assert(excState);ysfx_free(f);f=make();
  assert(ysfx_load_state(f,excState));ysfx_state_free(excState);block();
  assert(var("pdExcSource")==1&&var("pdExcN")==48000);
  assert((var("pdFitValid")!=0)==fitted);
  if(fitted)assert(var("pdFitUse")&&var("pdFitActive"));
  var("pdExcRequest")=1;block();assert(var("pdExcSource")==0);
  var("pdExcRequest")=2;block();assert(var("pdExcSource")==1); // restore saved snapshot
  var("testExcFile")=1;block();assert(var("pdExcSource")==3&&var("pdExcN")==48000);
  assert(!var("pdFitValid")&&!var("pdFitUse"));
  var("pdExcMode")=2;midi(144,60,100);
  for(int i=0;i<220;i++)block();
  assert(cursor(0)<var("pdExcN")&&cursor(0)>0);
  // Build the procedural model from the known anti-phase, decaying fixture.
  midi(176,120,0);block();
  var("pdExcModel")=1;
  for(int i=0;i<1000&&var("pdRemDone")<var("pdRemRows");i++)block();
  assert(var("pdRemRows")==101&&var("pdRemDone")==var("pdRemRows"));
  auto feature=[&](int row,int band,int field){
    double x=0;ysfx_read_vmem(f,int(var("pdRemMap"))+48*row+6*band+field,&x,1);
    assert(std::isfinite(x));return x;
  };
  assert(std::abs(feature(5,1,4)-150)<20);
  assert(std::abs(feature(5,3,4)-700)<25);
  assert(feature(5,1,2)>feature(50,1,2)*10);
  assert(std::abs(std::abs(feature(5,1,5))-3.141592653589793)<0.1);
  var("pdExcMode")=2;midi(144,60,100);double modelPower=0;
  for(int i=0;i<180;i++){block();modelPower+=std::pow(var("pdRemL"),2)+std::pow(var("pdRemR"),2);}
  assert(modelPower>1e-8&&std::isfinite(modelPower));
  midi(176,120,0);block();
  auto modelState=ysfx_save_state(f);assert(modelState);ysfx_free(f);f=make();
  assert(ysfx_load_state(f,modelState));ysfx_state_free(modelState);block();
  assert(var("pdExcModel")==1&&var("pdExcN")==48000);
  for(int i=0;i<1000&&var("pdRemDone")<var("pdRemRows");i++)block();
  assert(var("pdRemDone")==var("pdRemRows")&&std::abs(feature(5,1,4)-150)<20);
  // Captured excitation defaults to the independent clean voice. Pads
  // preset values and their matrix must not change clean playback parameters.
  assert(var("pdCleanMode")==1&&var("pdCleanActive")==1);
  double cleanLevel=var("pdOutputLevel");
  var("pdExcModel")=0;var("pdExcBlend")=1;var("pdFitUse")=0;
  var("routeStrexBody")=0;var("routeBoar")=0;var("routeStrex")=1;
  auto directPower=[&](){
    midi(176,120,0);block();midi(144,60,100);
    double energy=0;
    for(int i=0;i<20;i++){
      float x[256]={},y[256]={};float* io[]={x,y};
      ysfx_process_float(f,io,io,2,2,256);
      for(float a:x){assert(std::isfinite(a));energy+=a*a;}
    }
    return energy;
  };
  const double e1=directPower();assert(e1>0);
  var("testPadPreset")=1;block();
  const double e2=directPower();assert(std::abs(e1-e2)<std::max(1e-9,e1*.001));
  assert(var("pdOutputLevel")==cleanLevel);
  midi(176,120,0);block();
  var("pdCleanMode")=0;block();assert(!var("pdCleanActive"));
  var("pdCleanMode")=1;block();assert(var("pdCleanActive"));
  var("pdExcModel")=1;
  // Neutral broadband and MIDI-cycle modes keep envelope time independent
  // of pitch. The latter regenerates a fundamental from the played note.
  auto read=[&](int addr){double x=0;ysfx_read_vmem(f,addr,&x,1);return x;};
  double cyc=read(int(var("pdCycMap"))+24*5);
  assert(cyc>0.0001);
  var("pdExcModel")=2;var("pdExcTrack")=1;var("pdExcRate")=1;
  midi(144,72,100);double noisePower=0;
  for(int i=0;i<30;i++){block();noisePower+=std::pow(var("pdNeuL"),2);}
  assert(noisePower>1e-8&&std::abs(cursor(0)-30*256)<1);
  midi(176,120,0);block();
  var("pdExcModel")=3;midi(144,69,100);block();
  assert(std::abs(cursor(0)-256)<1);
  double phase=read(int(var("pv"))+55);
  double expected=std::fmod(256*2*3.141592653589793*440/48000,2*3.141592653589793);
  assert(std::abs(phase-expected)<.001);
  midi(176,120,0);block();var("pdExcModel")=4;
  auto hybridState=ysfx_save_state(f);assert(hybridState);ysfx_free(f);f=make();
  assert(ysfx_load_state(f,hybridState));ysfx_state_free(hybridState);block();
  assert(var("pdExcModel")==4);
  ysfx_free(f);ysfx_config_free(c);std::remove(tmp);puts("PASS");
}
