-- Mock the arrange API and inspect generated points without changing a project.
local function noop() end
local points,answer,param,warning
reaper={
 GetSelectedTrack=function()return 1 end,TrackFX_GetCount=function()return 1 end,
 TrackFX_GetParamName=function()return true,"BOAR A 01 Pitch" end,
 GetSet_LoopTimeRange=function()return 3,5 end,GetExtState=function()return "" end,
 GetUserInputs=function()return true,answer end,
 GetFXEnvelope=function(_,_,p) param=p;return 1 end,
 CountAutomationItems=function()return 0 end,
 InsertAutomationItem=function(_,_,start,len)assert(start==3);points={};return 0 end,
 InsertEnvelopePointEx=function(_,_,t,y,s)
 assert(y>=0 and y<=1 and (#points==0 or points[#points][1]<t))
 points[#points+1]={t,y,s};return true end,
 ShowMessageBox=function(msg)warning=msg end,
 Undo_BeginBlock=noop,Undo_EndBlock=noop,TrackList_AdjustWindows=noop,
 UpdateArrange=noop,SetExtState=noop,GetSetAutomationItemInfo=noop,
 DeleteEnvelopePointRangeEx=noop,Envelope_SortPointsEx=noop
}
local function generate(s)
 answer=s;warning=nil;dofile("BOAR Draw Wave.lua");assert(not warning,warning)
end
generate("1,1,A Pitch,Sine,5,1,0,0,1,128")
assert(param==0 and #points==129 and points[129][1]==4)
assert(math.abs((points[33][2]-.5)*48-5)<1e-8)
assert(math.abs((points[97][2]-.5)*48+5)<1e-8)
generate("1,64,B Strength,Triangle,12,1,0,0,0,128")
assert(param==255 and points[2][2]==.75 and points[#points][1]==5)
for _,s in ipairs({"square","saw","ramp"}) do
 generate("1,2,A Strength,"..s..",6,2,45,-6,1,64")
 assert(param==5 and points[#points][1]==4)
end

generate("1,2,B Pitch,Sine,1,1,0,0,1,64")
assert(param==6)
generate("1,1,A Hz,Sine,100,2,0,440,4,128")
assert(param==0 and #points==257 and points[1][2]==.5)
assert(math.abs((points[33][2]-.5)*39120-100)<1e-8)
assert(math.abs((points[97][2]-.5)*856+100)<1e-8)
generate("1,64,B MIDI,Triangle,12,1,0,69,1,128")
assert(param==254 and math.abs(points[2][2]*138-81)<1e-8)
generate("1,2,B Hz,Saw,100,1,0,400,1,128")
assert(param==6 and math.abs(points[2][1]-3.7)<1e-8 and points[2][2]==.5)
answer="1,2,A Hz,Sine,500,1,0,440,1,128"
dofile("BOAR Draw Wave.lua");assert(warning)
print("All generator tests passed")
