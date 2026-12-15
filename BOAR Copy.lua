-- @description BOAR Copy - collect normalized audition values until stopped
-- @version 1.0
local r = reaper
r.gmem_attach("BOAR_Excitation_v1")
local _, _, section, command = r.get_action_context()
local function toggle(state)
  r.SetToggleCommandState(section, command, state)
  r.RefreshToolbar2(section, command)
end
r.atexit(function() toggle(0) end)
toggle(1)
local function poll()
  local request = r.gmem_read(101)
  if request ~= r.gmem_read(102) then
    local value = ("%.6f"):format(r.gmem_read(100))
    r.gmem_write(102, request)
    if r.CF_SetClipboard then
      r.CF_SetClipboard(value)
    else
      r.GetUserInputs("BOAR - select value and press Ctrl+C", 1, "Trim value", value)
    end
  end
  r.defer(poll)
end
poll()
