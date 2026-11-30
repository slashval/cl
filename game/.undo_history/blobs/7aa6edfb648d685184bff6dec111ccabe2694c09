# Modular Party & Variable Initializer driven by project_config.json

import GemRB
import Start
import ProjectConfig
from GUIDefines import GS_PARTYAI, OP_OR
from ie_stats import IE_STR


def OnLoad():
	cfg = ProjectConfig.load_project_config()
	party = cfg.get("party") or [
		{"slot": 1, "cre": "protagon", "name": Start.Name or "Adventurer", "sound": "male001", "str": 14}
	]

	for idx, member in enumerate(party):
		slot = int(member.get("slot", idx + 1))
		cre_res = (member.get("cre") or "protagon").lower()
		flags = slot | 0x8000 if idx == 0 else slot
		GemRB.CreatePlayer(cre_res, flags)
		disp_name = (Start.Name if idx == 0 and Start.Name else member.get("name")) or f"Hero {slot}"
		GemRB.SetPlayerName(slot, disp_name, 0)
		if member.get("sound"):
			GemRB.SetPlayerSound(slot, member["sound"])
		if member.get("str"):
			GemRB.SetPlayerStat(slot, IE_STR, int(member["str"]))

	for var in cfg.get("variables", []):
		vname = str(var.get("name", "")).strip()
		if vname:
			GemRB.SetVar(vname, int(var.get("initial", 0)))

	opts = cfg.get("options_defaults", {})
	GemRB.SetMouseScrollSpeed(int(opts.get("mouse_scroll", 36)))
	GemRB.SetGamma(int(opts.get("brightness", 20)), int(opts.get("contrast", 1)))

	GemRB.GameSetScreenFlags(GS_PARTYAI, OP_OR)
	GemRB.SetVar("CHAPTER", 1)
	GemRB.EnterGame()
