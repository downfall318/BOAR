-- @description BOAR - Draw a precise waveform in a REAPER automation item
-- @version 2.7
local r = reaper
local title = "BOAR | Draw automation item"
local function warn(s) r.ShowMessageBox(s,title,0) end
local track=r.GetSelectedTrack(0,0)
if not track then return warn("Select the track containing BOAR.") end

local banks={}
for i=0,r.TrackFX_GetCount(track)-1 do
  local _,name=r.TrackFX_GetParamName(track,i,0,"")
  if (name or ""):find("BOAR A 01 Pitch",1,true) then banks[#banks+1]=i end
end
if #banks==0 then return warn("No BOAR automation lanes found. Insert BOAR Automation before BOAR 2.7 on the selected track and use a REAPER build supporting 256 JSFX sliders.") end
local start,finish=r.GetSet_LoopTimeRange(false,false,0,0,false)
if finish<=start then start=r.GetCursorPosition();finish=start+1 end
local labels="Automation instance (1-based),Slot 1-64,A or B + Pitch / Hz / MIDI / Strength,Sine Triangle Square Saw Ramp,Amplitude (st / Hz / notes / dB),Cycles per item,Phase in degrees,Center or offset (same units),Seconds (0 = selection),Points per cycle,extrawidth=180"
local defaults=r.GetExtState("BOAR","Wave27")
if defaults=="" then defaults="1,1,A Pitch,Sine,5,1,0,0,0,128" end
local ok,input=r.GetUserInputs(title,10,labels,defaults)
if not ok then return end
local f={}
for field in (input..","):gmatch("(.-),") do f[#f+1]=field:match("^%s*(.-)%s*$"):lower() end
local bank=banks[tonumber(f[1])]
local slot=tonumber(f[2])
local side,unit=(f[3] or ""):gsub("%s",""):match("^([ab])(%a+)$")
local lane=side and ({pitch=0,hz=0,midi=0,strength=1})[unit]
if lane and side=="b" then lane=lane+2 end
local shape=f[4]
local amp,cycles,phase,offset,seconds,density=table.unpack({tonumber(f[5]),tonumber(f[6]),tonumber(f[7]),tonumber(f[8]),tonumber(f[9]),tonumber(f[10])},1,6)
if not bank or not slot or slot%1~=0 or slot<1 or slot>64 or not lane then
  return warn("Check the instance, slot and lane. Enter A or B followed by Pitch, Hz, MIDI or Strength.")
end
for i=5,10 do
  local n=tonumber(f[i])
  if not n or math.abs(n)>1e8 then return warn("Use finite decimal numbers with a period as the decimal separator.") end
end
local low,high=-24,24
if unit=="hz" then low,high=12,20000 elseif unit=="midi" then low,high=7,127 end
if offset-math.abs(amp)<low or offset+math.abs(amp)>high then
  return warn("Center plus and minus amplitude must stay within "..low.." to "..high..".")
end
local function encode(x)
  if unit=="hz" then return .5+(x-440)/(x<440 and 856 or 39120) end
  if unit=="midi" then return x/138 end
  return .5+x/48
end
if seconds<0 or cycles<=0 or density<4 or density>2048 or density%1~=0 or cycles*density>100000 then
  return warn("Use positive cycles, nonnegative seconds, 4–2048 points per cycle and at most 100000 points.")
end
if seconds>0 then finish=start+seconds end
local duration=finish-start
if duration<0.001 then return warn("Use a length of at least 1 ms.") end
local shapes={
  sine=function(t) return math.sin(2*math.pi*t) end,
  triangle=function(t) return 1-4*math.abs((t+.25)%1-.5) end,
  square=function(t) return t<.5 and 1 or -1 end,
  saw=function(t) return 2*t-1 end,
  ramp=function(t) return 1-2*t end
}
local wave=shapes[shape]
if not wave then return warn("Use Sine, Triangle, Square, Saw or Ramp.") end
local param=4*(slot-1)+lane
local env=r.GetFXEnvelope(track,bank,param,false)
if env then
  for i=0,r.CountAutomationItems(env)-1 do
    local pos=r.GetSetAutomationItemInfo(env,i,"D_POSITION",0,false)
    local len=r.GetSetAutomationItemInfo(env,i,"D_LENGTH",0,false)
    if pos<finish-1e-9 and pos+len>start+1e-9 then
      return warn("An automation item overlaps this range. Move it or choose a free range.")
    end
  end
end
local count=math.ceil(cycles*density)
local function draw()
  env=assert(r.GetFXEnvelope(track,bank,param,true),"Cannot create envelope")
  local item=r.InsertAutomationItem(env,-1,start,duration)
  assert(item>=0,"Cannot insert automation item")
  r.DeleteEnvelopePointRangeEx(env,item,start-0.001,finish+0.001)
  local prevT,prevX,prevKind
  local function insert(t,x,kind)
    assert(r.InsertEnvelopePointEx(env,item,start+t*duration,encode(x),kind,0,false,true),"Cannot insert point")
  end
  local function point(t,y,kind)
    local x=offset+amp*y
    -- Split linear segments where the two Hz scales meet. Never split a hold.
    if unit=="hz" and prevX and prevKind==0 and (prevX-440)*(x-440)<0 then
      local mid=prevT+(t-prevT)*(440-prevX)/(x-prevX)
      if mid>prevT+1e-12 and mid<t-1e-12 then insert(mid,440,0) end
    end
    insert(t,x,kind)
    prevT,prevX,prevKind=t,x,kind
  end
  local phi=(phase/360)%1
  if shape=="sine" then
    for i=0,count do
      local t=i/count
      point(t,wave((t*cycles+phi)%1),0)
    end
  else
    -- Explicit corners and hold segments keep discontinuities at exact phases.
    local jump=shape=="square"
    local stride=(jump or shape=="triangle") and .5 or 1
    local first=shape=="triangle" and .25 or 0
    local boundary=first+stride*(math.floor((phi-first)/stride)+1)
    point(0,wave(phi),jump and 1 or 0)
    local function edge(t,k)
      if shape=="saw" or shape=="ramp" then
        local sign=shape=="saw" and 1 or -1
        point(t-math.min(t*.5,1e-6/cycles),sign,1)
      end
      point(t,wave(k%1),jump and 1 or 0)
    end
    while boundary<phi+cycles-1e-10 do
      edge((boundary-phi)/cycles,boundary)
      boundary=boundary+stride
    end
    if math.abs(boundary-phi-cycles)<1e-10 and (shape=="saw" or shape=="ramp") then
      point(1,shape=="saw" and 1 or -1,0)
    else point(1,wave((cycles+phi)%1),jump and 1 or 0) end
  end
  r.Envelope_SortPointsEx(env,item)
  r.GetSetAutomationItemInfo(env,item,"D_UISEL",1,true)
  r.SetExtState("BOAR","Wave27",input,true)
end
r.Undo_BeginBlock()
local success,err=pcall(draw)
r.Undo_EndBlock("BOAR: draw "..shape.." on slot "..slot.." "..f[3],-1)
r.TrackList_AdjustWindows(false)
r.UpdateArrange()
if not success then warn(tostring(err).."\nUse Undo to revert any partial item.") end
