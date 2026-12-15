local pts,input,msg,baseline,name,item,fail,restored
local function noop() end
local function near(a,b) assert(math.abs(a-b)<1e-7,a.." vs "..b) end
local function value(t)
  if baseline then return baseline(t) end
  for _,pt in ipairs(pts) do if math.abs(pt[1]-t)<1e-9 then return pt[2] end end
  error(t)
end
local old
local choice,closed
gfx={init=function()closed=false end,screentoclient=function()return 0,0 end,
 showmenu=function(menu)assert(menu:find("Sine|Square|Triangle",1,true));return choice end,
 quit=function() closed=true end}
reaper={
 GetMousePosition=function()return 120,310 end,
 GetSelectedEnvelope=function() return 1 end,
 GetEnvelopeName=function() return true,name end,
 GetSet_LoopTimeRange=function() error("Time selection must be ignored") end,
 CountAutomationItems=function() return item and 1 or 0 end,
 GetSetAutomationItemInfo=function(_,_,k)return item[k] or 0 end,
 GetExtState=function()return "" end,
 GetUserInputs=function()return true,input end,
 ShowMessageBox=function(s)msg=s end,
 GetEnvelopePointByTimeEx=function()return 0 end,
 CountEnvelopePointsEx=function(_,idx)return idx==(item and 0 or -1) and #pts or 0 end,
 GetEnvelopePointEx=function(_,_,i) if pts[i+1] then return true,pts[i+1][1],pts[i+1][2],0,0,pts[i+1][3] end end,
 Envelope_Evaluate=function(_,t) return 1,value(t) end,
 GetEnvelopeStateChunk=function()old=pts;return true,"saved" end,
 SetEnvelopeStateChunk=function()pts=old;restored=true;return true end,
 SetEnvelopePointEx=function(_,_,i,t,v,shape)
   assert(pts[i+1][1]==1 and not t and not v and shape==0);return true
 end,
 DeleteEnvelopePointRangeEx=function(_,idx,a,b)
   assert(idx==(item and 0 or -1) and a>1 and b<3)
   pts={}
   for _,p in ipairs(old) do if p[1]<a or p[1]>b then pts[#pts+1]=p end end
   return true
 end,
 InsertEnvelopePointEx=function(_,_,t,v)assert(t>1 and t<3);pts[#pts+1]={t,v};return not fail end,
 Envelope_SortPointsEx=function()table.sort(pts,function(a,b)return a[1]<b[1]end)end,
 Undo_BeginBlock=noop,Undo_EndBlock=noop,UpdateArrange=noop,SetExtState=noop
}
local function run(s,params,err)
  input=params;msg=nil
  choice=({Sine=2,Square=3,Triangle=4})[s]
  dofile("BOAR Wave Menu.lua")
  assert(closed)
  assert((msg~=nil)==(err or false),msg)
end
name="BOAR A 01 Pitch / BOAR Automation"
pts={{0,.2},{1,.4,true},{1.5,.45},{3,.6},{4,.8}}
run("Sine","st,2,1,0,0,128",true)
pts[4][3]=true
baseline=function(t)return .4+.1*(t-1) end
run("Sine","st,2,1,0,0,128")
baseline=nil
near(value(0),.2);near(value(4),.8)
near(value(1.5),.45+2/48);near(value(2.5),.55-2/48)
-- Add a second wave over the first.
baseline=function(t)return .4+.1*(t-1)+2/48*math.sin((t-1)*math.pi) end
run("Triangle","MIDI,1,1,0,0,128")
baseline=nil
near(value(1.5),.45+2/48+1/138)
baseline=function()return .5 end
item={D_POSITION=1,D_LENGTH=2,D_AMPLITUDE=1,D_BASELINE=.5,D_PLAYRATE=1}
pts={{1,.5,true},{3,.5,true}}
run("Square","Hz,100,1,0,0,128")
baseline=nil
near(value(1),.5);near(value(1.5),.5+100/39120);near(value(2),.5-100/856);near(value(3),.5)
item.D_LOOPSRC=1
run("Sine","Hz,1,1,0,0,128",true)
item=nil
name="BOAR B 64 Strength"
baseline=function()return .5 end
run("Square","dB,4,1,0,10,128")
baseline=nil
near(value(1),.5);near(value(1.5),.5+4/48);near(value(3),.5)
baseline=function()return .5 end
local unchanged=pts
run("Sine","dB,30,1,0,0,128",true)
assert(pts==unchanged)
fail=true
run("Triangle","dB,1,1,0,0,128",true)
assert(restored and pts==unchanged)
choice=0;msg=nil
dofile("BOAR Wave Menu.lua")
assert(closed and not msg and pts==unchanged)
reaper.BR_GetMouseCursorContext=function()return "arrange" end
reaper.BR_GetMouseCursorContext_Envelope=function()return 2 end
reaper.GetEnvelopeName=function(e)assert(e==2);return true,name end
dofile("BOAR Wave Menu.lua")
assert(closed and not msg)
print("Wave menu and additive envelope tests passed")
