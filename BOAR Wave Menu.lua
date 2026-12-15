-- @description BOAR - Wave menu for pitch and strength envelopes
-- @version 1.1
-- Capture the target before opening gfx, which can change mouse context.
local r=reaper
local x,y=r.GetMousePosition()
local env=r.GetSelectedEnvelope(0)
if r.BR_GetMouseCursorContext and r.BR_GetMouseCursorContext_Envelope then
  local window=r.BR_GetMouseCursorContext()
  if window=="arrange" or window=="tcp" then
    local hovered=r.BR_GetMouseCursorContext_Envelope()
    if hovered then env=hovered end
  end
end
if not env then
  r.ShowMessageBox("Click a BOAR Automation pitch or strength lane first.","BOAR Wave Menu",0)
  return
end
local _,name=r.GetEnvelopeName(env,"")
local slot,kind=name:match("BOAR ([AB] %d%d) (%a+)")
if kind~="Pitch" and kind~="Strength" then
  r.ShowMessageBox("Select a BOAR Automation lane such as BOAR A 01 Pitch.","BOAR Wave Menu",0)
  return
end
gfx.init("BOAR Wave Menu",0,0,0,x,y)
gfx.x,gfx.y=gfx.screentoclient(x,y)
local choice=gfx.showmenu("#BOAR "..slot.." "..kind.."|Sine|Square|Triangle")
gfx.quit()
-- Disabled header counts as entry 1. Separators do not count.
local shape=({[2]="Sine",[3]="Square",[4]="Triangle"})[choice]
if not shape then return end
local function apply()
  local title="BOAR | Add "..shape
  local function warn(s) r.ShowMessageBox(s,title,0) end
  local a,b,item,first,last
  for idx=-1,r.CountAutomationItems(env)-1 do
    for i=0,r.CountEnvelopePointsEx(env,idx)-1 do
      local valid,t,_,_,_,selected=r.GetEnvelopePointEx(env,idx,i)
      if valid and selected then
        if item and item~=idx then return warn("Select points in just one item or on the underlying lane.") end
        item=idx
        if not a or t<a then a,first=t,i end
        if not b or t>b then b,last=t,i end
      end
    end
  end
  if not a or b-a<.001 then return warn("Select at least two envelope points at least 1 ms apart.") end
  local duration=b-a
  local function info(i,k) return r.GetSetAutomationItemInfo(env,i,"D_"..k,0,false) end
  local pools={}
  for i=0,r.CountAutomationItems(env)-1 do
    local pool=info(i,"POOL_ID")
    pools[pool]=(pools[pool] or 0)+1
    local start=info(i,"POSITION")
    local finish=start+info(i,"LENGTH")
    if start<b and finish>a then
      if item~=i or start>a or finish<b then
        return warn("Select a range inside just one item or entirely on the underlying envelope.")
      end
    end
  end
  if item>=0 and (pools[info(item,"POOL_ID")]>1 or info(item,"LOOPSRC")~=0
    or info(item,"AMPLITUDE")~=1 or math.abs(info(item,"BASELINE")-.5)>1e-7
    or info(item,"PLAYRATE")~=1 or info(item,"STARTOFFS")~=0) then
    return warn("Use an unpooled, unlooped item at its original rate, offset, amplitude and baseline, or glue the item first.")
  end
  title=title.." | "..slot.." "..kind
  local key=shape..slot..kind
  local defaults=r.GetExtState("BOAR_Add",key)
  if defaults=="" then defaults=kind=="Pitch" and "st,0.5,1,0,0,128" or "dB,3,1,0,0,128" end
  local ok,input=r.GetUserInputs(title,6,
    (kind=="Pitch" and "Match Tuning (st / Hz / MIDI)" or "Unit (dB)")..
    ",Depth (+/-),Cycles over selection,Phase (degrees),Fade each end (%),Points per cycle,extrawidth=110",defaults)
  if not ok then return end
  local f={}
  for v in (input..","):gmatch("(.-),") do f[#f+1]=v:lower():gsub("%s","") end
  local unit=f[1]
  if kind=="Pitch" and unit~="st" and unit~="hz" and unit~="midi" or kind=="Strength" and unit~="db" then
    return warn("Use st for Offset, Hz for absolute frequency, MIDI for note numbers or dB for strength.")
  end
  for i=2,6 do
    f[i]=tonumber(f[i])
    if not f[i] or math.abs(f[i])>1e7 then return warn("Enter finite numbers using decimal points.") end
  end
  local depth,cycles,phase,fade,density=table.unpack(f,2,6)
  if depth==0 or cycles<=0 or fade<0 or fade>50 or density%1~=0 or density<8 or density>2048 or cycles*density>100000 then
    return warn("Use nonzero depth, positive cycles, 0–50% fade, 8–2048 points per cycle and at most 100000 generated samples.")
  end
  phase=(phase/360)%1
  fade=fade/100
  local times={}
  local function add(t) times[#times+1]=t end
  local n=math.max(2,math.ceil(cycles*density))
  local eps=math.min(1e-6,duration/n/8)
  for j=0,n do add(a+duration*j/n) end
  add(a+duration*fade);add(b-duration*fade)
  -- Include exact waveform corners and both sides of discontinuities.
  local start=shape=="Square" and 0 or .25
  for k=math.ceil((phase-start)*2),math.floor((phase+cycles-start)*2) do
    local t=a+duration*(start+k/2-phase)/cycles
    if t>a and t<b then
      add(t)
      if shape=="Square" then add(math.max(a,t-eps)) end
    end
  end
  local function point(i)
    local valid,t,_,s=r.GetEnvelopePointEx(env,item,i)
    if valid then return t,s end
  end
  for i=first,last-1 do
    local t,s=point(i)
    add(t)
    if s==1 then add(math.max(t,point(i+1)-eps)) end
  end
  if #times>250000 then return warn("Shorten the selection or lower the density.") end
  local function read(t)
    local _,v=r.Envelope_Evaluate(env,t,48000,1)
    return v
  end
  local function mix(v,d)
    if unit=="hz" then
      local hz=440+(v-.5)*(v<.5 and 856 or 39120)+d
      return .5+(hz-440)/(hz<440 and 856 or 39120)
    elseif unit=="midi" then return v+d/138
    else return v+d/48 end
  end
  local points={}
  local function push(t,v) points[#points+1]={t,v} end
  -- Pin both original endpoints. All new points are strictly internal.
  times[#times+1]=a+eps
  times[#times+1]=b-eps
  table.sort(times)
  local previous=-math.huge
  for _,t in ipairs(times) do
    t=math.max(a,math.min(b,t))
    if t>a+1e-10 and t<b-1e-10 and t-previous>1e-10 then
      local x=(t-a)/duration
      local p=(phase+x*cycles+(shape=="Square" and x==1 and -1e-12 or 1e-12))%1
      local w=shape=="Sine" and math.sin(2*math.pi*p)
        or shape=="Triangle" and 1-4*math.abs((p+.25)%1-.5)
        or (p<.5 and 1 or -1)
      local gain=fade>0 and math.min(1,x/fade,(1-x)/fade) or 1
      local v=mix(read(t),depth*w*gain)
      if v< -1e-9 or v>1+1e-9 or unit=="midi" and (v*138<7-1e-8 or v*138>127+1e-8) then
        return warn("The result exceeds the lane range. Reduce depth or move the underlying curve. No changes made.")
      end
      push(t,math.min(1,math.max(0,v)))
      previous=t
    end
  end
  local saved,chunk=r.GetEnvelopeStateChunk(env,"",false)
  if not saved then return warn("Could not back up this envelope.") end
  r.Undo_BeginBlock()
  local success,err=pcall(function()
    -- Linearize only the outgoing edge of the first point. The last point
    -- keeps its original outgoing shape, tension, value and selection.
    assert(r.SetEnvelopePointEx(env,item,first,nil,nil,0,0,true,true),"Cannot set start shape")
    if last>first+1 then
      local lo=(a+point(first+1))/2
      local hi=(b+point(last-1))/2
      assert(lo>a and hi<b,"Coincident boundary points")
      assert(r.DeleteEnvelopePointRangeEx(env,item,lo,hi),"Cannot edit envelope")
    end
    for _,pt in ipairs(points) do
      assert(r.InsertEnvelopePointEx(env,item,pt[1],pt[2],0,0,false,true),"Cannot insert point")
    end
    r.Envelope_SortPointsEx(env,item)
  end)
  if not success then
    local restored=r.SetEnvelopeStateChunk(env,chunk,false)
    warn(tostring(err)..(restored and " Original restored." or " Use Undo to restore the envelope."))
  else r.SetExtState("BOAR_Add",key,input,true) end
  r.Undo_EndBlock(title,-1)
  r.UpdateArrange()
end
apply()
