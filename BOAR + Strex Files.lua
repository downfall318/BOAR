-- BOAR + Strex file companion. Start once from REAPER's Actions list.
-- Native file dialogs, no extension dependencies. MIT | downfall318
local R=reaper
local B=65536
local function get(i) return R.gmem_read(B+i) end
local function put(i,v) R.gmem_write(B+i,v) end
R.gmem_attach("BOAR_Excitation_v1")
if get(1)>0 and math.abs(R.time_precise()-get(1))<3 then
  R.MB("The BOAR + Strex file helper is already running.","BOAR + Strex",0)
  return
end
-- A JSFX may have queued a request before this action started.
if get(0)~=1 and get(0)~=-1 then put(0,0) end
local _,_,section,command=R.get_action_context()
R.SetToggleCommandState(section,command,1)
R.RefreshToolbar2(section,command)
R.atexit(function()
  put(1,0); put(7,0); put(0,0)
  R.SetToggleCommandState(section,command,0)
  R.RefreshToolbar2(section,command)
end)
local ext=".strexpads"
local header="STREX_PADS 1"
local ranges={{.01,8},{.01,8},{0,1},{.05,18},{.01,8},{.01,8},{0,1},{.05,18},
  {-30,30},{.5,3},{0,20},{0,1},{0,1},{0,1},{0,1},{.5,25},{1,48},{0,1},{0,.5},{0,.9},{0,100}}
local function finite(v) return type(v)=="number" and v==v and math.abs(v)<math.huge end
local function within(v,l,h) return finite(v) and v>=l-1e-7 and v<=h+1e-7 end
local function validate(a)
  if #a~=281 then error("Invalid preset length") end
  for i,r in ipairs(ranges) do
    if not within(a[i],r[1],r[2]) then error("Invalid Pads parameter "..i) end
    a[i]=math.max(r[1],math.min(r[2],a[i]))
  end
  for i=22,24 do if not within(a[i],0,1) then error("Invalid coupling control") end end
  local count=a[25]
  if not within(count,0,128) or count%1~=0 then error("Invalid coupling count") end
  local seen={}
  for i=0,count-1 do
    local key,val=a[26+2*i],a[27+2*i]
    if not within(key,0,16383) or key%1~=0 or math.floor(key/128)>=key%128
        or seen[key] or not within(val,0,1) then error("Invalid resonator link") end
    seen[key]=true
  end
  for i=26+2*count,281 do a[i]=0 end
  return a
end
local function snapshot()
  local a={}
  for i=1,281 do a[i]=get(15+i) end
  return validate(a)
end
local function read_preset(path)
  local f=assert(io.open(path,"rb"))
  local data=f:read(65537);f:close()
  if not data or #data>65536 then error("Preset is too large") end
  local first,body=data:match("^([^\r\n]+)\r?\n(.*)$")
  if first~=header then error("Not a BOAR + Strex v1 preset") end
  local a={}
  for word in body:gmatch("%S+") do
    local n=tonumber(word)
    if not finite(n) then error("Invalid preset number") end
    a[#a+1]=n
    if #a>281 then error("Invalid preset length") end
  end
  return validate(a)
end
local function save_preset(path,a)
  local lines={header}
  for i,v in ipairs(a) do lines[i+1]=string.format("%.17g",v) end
  local f=assert(io.open(path,"wb"))
  local ok,err=f:write(table.concat(lines,"\n"),"\n")
  local closed,closeerr=f:close()
  if not ok or not closed then error(err or closeerr or "File write failed") end
end
-- The JSFX snapshots its raw stereo excitation into a separate gmem region.
-- Float WAV preserves the inverse estimate, including samples beyond +/-1.
local exportBase=131072
local function save_excitation(path)
  local frames,rate=get(8),get(9)
  if not within(frames,1,262144) or frames%1~=0 or not within(rate,8000,192000) or rate%1~=0 then
    error("Invalid excitation snapshot")
  end
  local dataBytes=frames*8
  local fmt=string.pack("<I2I2I4I4I2I2I2",3,2,rate,rate*8,8,32,0)
  local head="RIFF"..string.pack("<I4",50+dataBytes).."WAVEfmt "..string.pack("<I4",#fmt)..fmt..
    "fact"..string.pack("<I4I4",4,frames).."data"..string.pack("<I4",dataBytes)
  local f=assert(io.open(path,"wb"))
  local ok,err=pcall(function()
    assert(f:write(head))
    for start=0,2*frames-1,4096 do
      local chunk={}
      for i=start,math.min(start+4095,2*frames-1) do
        local v=R.gmem_read(exportBase+i)
        if not finite(v) or math.abs(v)>3.4028234e38 then error("Invalid excitation sample") end
        chunk[#chunk+1]=string.pack("<f",v)
      end
      assert(f:write(table.concat(chunk)))
    end
  end)
  local closed,closeerr=f:close()
  if not ok or not closed then error(err or closeerr or "WAV write failed") end
end
local function choose(op)
  local wav=op==3 or op==4 or op==5 or op==6
  local saving=op==1 or op==4 or op==6
  local key=op==6 and "neutral" or (op==4 or op==5) and "excitation" or wav and "wav" or "preset"
  local initial=R.GetExtState("StrexPadsFiles",key)
  if initial=="" then
    initial=op==6 and (R.GetResourcePath().."/excitation-neutral.wav") or op==4 and (R.GetResourcePath().."/excitation.wav") or wav and (R.GetResourcePath().."/Data/BOAR/") or (R.GetResourcePath().."/")
  end
  local caption=op==1 and "Save BOAR + Strex preset" or op==2 and "Load BOAR + Strex preset" or op==4 and "Save excitation WAV" or op==5 and "Load Strex excitation WAV" or op==6 and "Save neutral excitation WAV" or "Choose source WAV"
  local filter=wav and "WAV audio|*.wav" or "BOAR + Strex preset|*.strexpads"
  local ok,path
  if not saving then
    -- Use the established read dialog even on hosts with the newer API.
    ok,path=R.GetUserFileNameForRead(initial,caption,wav and "wav" or "strexpads")
  elseif R.APIExists("GetUserFileName") then
    ok,path=R.GetUserFileName(0,caption,initial,filter)
  else
    ok,path=R.GetUserInputs(caption,1,"Full file path,extrawidth=300",initial)
  end
  if not ok or not path or path=="" then return nil end
  if op==1 and path:sub(-#ext):lower()~=ext then path=path..ext end
  if (op==4 or op==6) and not path:lower():match("%.wav$") then path=path..".wav" end
  if #path>4095 then error("Path is too long") end
  if wav and not path:lower():match("%.wav$") then error("Choose a WAV file") end
  if saving then
    local existing=io.open(path,"rb")
    if existing then
      existing:close()
      if R.MB("Replace the existing file?\n\n"..path,"BOAR + Strex",4)~=6 then return nil end
    end
  end
  R.SetExtState("StrexPadsFiles",key,path,true)
  return path
end
local function process(op)
  local values=op==1 and snapshot() or nil
  local path=choose(op)
  if not path then return 4 end
  if op==1 then save_preset(path,values)
  elseif op==2 then
    values=read_preset(path)
    for i,v in ipairs(values) do put(15+i,v) end
  elseif op==3 or op==5 then
    local f=assert(io.open(path,"rb"));f:close()
  elseif op==4 or op==6 then save_excitation(path)
  else error("Unknown request") end
  for i=1,#path do put(511+i,path:byte(i)) end
  put(6,#path)
  return 3
end
local heartbeat=math.floor(get(7))
local queuedToken,queuedAt
local function loop()
  local now=R.time_precise()
  put(1,now)
  heartbeat=heartbeat%1000000+1;put(7,heartbeat)
  local state=get(0)
  if state==1 then
    local token,op=get(2),get(3)
    -- Let the originating mouse click finish before presenting a modal dialog.
    if queuedToken~=token then
      queuedToken,queuedAt=token,now
      R.defer(loop);return
    end
    if now-queuedAt<0.12 then R.defer(loop);return end
    queuedToken=nil
    put(0,2)
    local ok,result=pcall(process,op)
    if not ok then R.MB(tostring(result),"BOAR + Strex file error",0);result=5 end
    put(1,R.time_precise())
    if get(2)==token and get(0)==2 then
      put(4,R.time_precise());put(0,result)
    end
  else
    queuedToken=nil
    if state>=3 and now-get(4)>60 then put(0,0) end
  end
  R.defer(loop)
end
loop()
