-- @description BOAR - insert and pair excitation extractor on the selected track
-- @version 2.6
-- @author downfall318
local r = reaper
local function warn(message) r.ShowMessageBox(message, "BOAR Link", 0) end
local track = r.GetSelectedTrack(0,0)
if not track then return warn("Select the audio track to process first.") end

local function kind(t,i)
  if i<0 then return end
  local _,name = r.TrackFX_GetFXName(t,i,"")
  local _,ident = r.TrackFX_GetNamedConfigParm(t,i,"fx_ident")
  local id = ((ident or "").." "..name):lower()
  if id:find("boar excitation extractor",1,true) then return "extract" end
  if id:find("boar + strex",1,true) or id:find("bank of automated resonators",1,true) or id:find("boar.jsfx",1,true) then return "bank" end
end
local function number(t,i,k)
  if k=="bank" then return math.floor(r.TrackFX_GetParam(t,i,58)/2) end
  return math.floor(r.TrackFX_GetParam(t,i,0)+0.5)
end
local used,bank={},nil
local tab=0
while true do
  local proj=r.EnumProjects(tab,"")
  if not proj then break end
  for n=-1,r.CountTracks(proj)-1 do
    local t=n<0 and r.GetMasterTrack(proj) or r.GetTrack(proj,n)
    for i=0,r.TrackFX_GetCount(t)-1 do
      local k=kind(t,i)
      if k then
        local id=number(t,i,k)
        used[id]=(used[id] or 0)+1
        if t==track and k=="bank" and not bank then bank=i end
      end
    end
  end
  tab=tab+1
end
local before=bank
if bank and bank>0 then
  local _,name=r.TrackFX_GetParamName(track,bank-1,0,"")
  if (name or ""):find("BOAR A 01 Pitch",1,true) then before=bank-1 end
end
local ext=before and kind(track,before-1)=="extract" and before-1 or nil
local id=bank and number(track,bank,"bank") or 0
if not (ext and id>0 and number(track,ext,"extract")==id and used[id]==2) then
  id=1
  while used[id] do id=id+1 end
  if id>16 then return warn("All 16 link numbers are in use.") end
end
r.Undo_BeginBlock()
local created=false
if not bank then
  bank=r.TrackFX_AddByName(track,"JS: BOAR + Strex (FFT)",false,-1)
  created=bank>=0
end
if bank<0 then
  r.Undo_EndBlock("BOAR unavailable",-1)
  return warn("Install BOAR + Strex.jsfx, BOAR Excitation Extractor.jsfx and the shared folder, then refresh the FX browser.")
end
if not ext then
  ext=r.TrackFX_AddByName(track,"JS: BOAR Excitation Extractor",false,-1000-(before or bank))
  if ext<0 then
    if created then r.TrackFX_Delete(track,bank) end
    r.Undo_EndBlock("Extractor unavailable",-1)
    return warn("Install BOAR Excitation Extractor.jsfx and refresh the FX browser.")
  end
  bank=bank+1
end
local side=math.floor(r.TrackFX_GetParam(track,bank,58)+0.5)%2
r.TrackFX_SetParam(track,ext,0,id)
r.TrackFX_SetParam(track,bank,58,2*id+side)
r.Undo_EndBlock("Pair BOAR and excitation extractor",-1)
if number(track,bank,"bank")~=id or number(track,ext,"extract")~=id then
  return warn("Link setup failed. Undo the last change and check both plugin versions.")
end
r.TrackFX_Show(track,bank,3)

