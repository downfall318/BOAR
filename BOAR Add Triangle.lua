-- @description BOAR - Add Triangle to selected envelope
-- @version 1.0
local dir=debug.getinfo(1,"S").source:sub(2):match("^(.*[/\\])") or ""
local run=dofile(dir.."shared/boar_envelope.lua")
run("Triangle")
