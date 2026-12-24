-- RobZ Realism 2026-12-24, owner: "If the AI can move it's cannons and they understand the ene system add cannons to robz
-- bots as you think is logical", "Well I mean the AI should know how to push them forward now. They could not in the base game".
-- Asked by bot.lua (CrewsPushGuns): can the crews of the AI push a cannon to a flag, and barrage by themselves?
-- Only AS64 in Enhanced reads this folder, so the original game and Classic do not find the file and the answer is no.
-- AS64 1.2.31 reads it too, but its crews cannot do either. AS64 lists what it has turned on in its own features.set; the
-- two names stand there from 1.3.0 on.
local text = ""
local file = io and io.open and io.open("as64/plus/resource/set/features.set", "r")
if file then
	text = file:read("*a") or ""
	file:close()
end

local function On(name)
	for line in string.gmatch(text, "[^\r\n]+") do
		if string.find(line, "^%s*{" .. name .. "%s+1}") then return true end
	end
	return false
end

return { push = On("crewsTurnGuns"), barrage = On("aiBarrage") }
