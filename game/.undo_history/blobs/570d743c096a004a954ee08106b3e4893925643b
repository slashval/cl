# MessageWindow.py — World View HUD and control strip driven by project_config.json.

import os
import GemRB
import Tests
import GUICommon
import GUIINV
import GUIMA
import ProjectConfig
import ScenePlate
from GUIDefines import *

IE_GUI_WINDOW = 255

MessageWindow = None
WorldHudWindow = None
WorldStripLabel = None
WorldClusterLabel = None
WorldPortraitBtn = None


def _get_config():
	return ProjectConfig.load_project_config()


def _format_gauges(cfg, max_items=4):
	wv = cfg.get("world_view", {})
	want_names = wv.get("gauges") or []
	meta = {v["name"]: v for v in cfg.get("variables", []) if v.get("name")}
	if not want_names:
		want_names = list(meta.keys())
	parts = []
	for vname in want_names[:max_items]:
		label = meta.get(vname, {}).get("label", vname)
		val = GemRB.GetVar(vname)
		parts.append(f"{label}: {val}")
	return parts


def LogMessage(msg):
	ta = GemRB.GetView("MTA")
	if ta:
		ta.Append("\n" + msg)


def _selected_pc_slot():
	try:
		pc = int(GemRB.GameGetSelectedPCSingle() or 1)
		return pc if pc >= 1 else 1
	except Exception:
		return 1


def RefreshWorldViewHUD():
	cfg = _get_config()
	wv = cfg.get("world_view", {})
	party = cfg.get("party") or []
	pc = _selected_pc_slot()
	parts = _format_gauges(cfg, max_items=4)
	strip_txt = "  |  ".join(parts) if parts else f"{cfg.get('title', 'Module')}"
	if WorldStripLabel:
		WorldStripLabel.SetText(strip_txt)

	pc_name = ""
	try:
		pc_name = (GemRB.GetPlayerName(pc, 0) or "").strip()
	except Exception:
		pc_name = ""
	if not pc_name and 0 <= pc - 1 < len(party):
		pc_name = party[pc - 1].get("name", "")
	if not pc_name:
		pc_name = cfg.get("title", "Party")

	if WorldPortraitBtn:
		pic = None
		try:
			pinfo = GemRB.GetPlayerPortrait(pc, 0)
			if isinstance(pinfo, dict):
				sprite = pinfo.get("Sprite")
				resref = (pinfo.get("ResRef") or "").strip()
				pic = sprite or (resref if resref and resref.upper() != "NONE" else None)
		except Exception:
			pic = None
		if pic:
			WorldPortraitBtn.SetPicture(pic)
		else:
			fallback = (party[pc - 1].get("portrait") if 0 <= pc - 1 < len(party) else None) or wv.get("primary_portrait") or "portr1L"
			WorldPortraitBtn.SetPicture(fallback)
		WorldPortraitBtn.SetTooltip(pc_name)

	if WorldClusterLabel:
		lbl_cfg = ProjectConfig.get_ui_layout(cfg)["world_hud"]["label"]
		name_mode = str(lbl_cfg.get("name_mode") or "selected").lower()
		max_g = max(0, int(lbl_cfg.get("max_gauges", 2)))
		if name_mode == "party":
			header = " & ".join(m.get("name", f"Slot {i+1}") for i, m in enumerate(party[:2])) or pc_name
		elif name_mode == "custom" and (lbl_cfg.get("custom_text") or "").strip():
			header = (lbl_cfg.get("custom_text") or "").strip()
		else:
			header = pc_name
		lines = [header] + (parts[:max_g] if max_g > 0 else [])
		WorldClusterLabel.SetText("\n".join(lines))


def AdjustPrimaryVariable():
	cfg = _get_config()
	vars_list = cfg.get("variables", [])
	if not vars_list:
		return
	v0 = vars_list[0]
	vname = v0["name"]
	vmax = int(v0.get("max", 100))
	vmin = int(v0.get("min", 0))
	cur = GemRB.GetVar(vname)
	nxt = vmin + 10 if cur >= vmax else min(vmax, cur + 5)
	GemRB.SetVar(vname, nxt)
	RefreshWorldViewHUD()


def CenterOnParty():
	GemRB.GameSelectPC(1, True, SELECT_REPLACE)
	GemRB.GameControlSetScreenFlags(SF_CENTERONACTOR, OP_OR)


def _create_world_hud_cluster():
	global WorldHudWindow, WorldClusterLabel, WorldPortraitBtn
	if WorldHudWindow:
		WorldHudWindow.Close()
		WorldHudWindow = None

	cfg = _get_config()
	wv = cfg.get("world_view", {})
	hud_ui = ProjectConfig.get_ui_layout(cfg)["world_hud"]
	cl = hud_ui["cluster"]
	if not cl.get("visible", True):
		WorldClusterLabel = None
		WorldPortraitBtn = None
		return

	party0 = (cfg.get("party") or [{}])[0]
	portrait = wv.get("primary_portrait") or party0.get("portrait") or "portr1L"

	WorldHudWindow = GemRB.CreateView(51, IE_GUI_WINDOW, {"x": int(cl["x"]), "y": int(cl["y"]), "w": int(cl["w"]), "h": int(cl["h"])})
	WorldHudWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
	WorldHudWindow.SetBackground({"r": int(cl["bg_r"]), "g": int(cl["bg_g"]), "b": int(cl["bg_b"]), "a": int(cl["bg_a"])})
	WorldHudWindow.AddAlias("HIDE_CUT", 1)

	pt = hud_ui["portrait"]
	WorldPortraitBtn = WorldHudWindow.CreateButton(1, int(pt["x"]), int(pt["y"]), int(pt["w"]), int(pt["h"]))
	WorldPortraitBtn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_PICTURE, OP_SET)
	WorldPortraitBtn.SetPicture(portrait)
	WorldPortraitBtn.OnPress(CenterOnParty)
	WorldPortraitBtn.SetTooltip(party0.get("name", "Party Leader"))
	WorldPortraitBtn.SetVisible(bool(pt.get("visible", True)))

	lb = hud_ui["label"]
	WorldClusterLabel = WorldHudWindow.CreateLabel(2, int(lb["x"]), int(lb["y"]), int(lb["w"]), int(lb["h"]), "FLOATTXT", "", IE_FONT_ALIGN_LEFT)
	WorldClusterLabel.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	WorldClusterLabel.SetColor({"r": int(lb["text_r"]), "g": int(lb["text_g"]), "b": int(lb["text_b"]), "a": 255})
	WorldClusterLabel.SetVisible(bool(lb.get("visible", True)))


def _run_autotest():
	import traceback
	cfg = _get_config()
	proj_id = cfg.get("id", "module")
	dlg_snap = GemRB.GetDialogState()
	assert isinstance(dlg_snap, dict) and "Active" in dlg_snap

	# Verify 'Dialog View' dev button was removed from both MessageWindow and WorldHudWindow
	assert MessageWindow.GetControl(21) is None, "Dialog View button should not exist on MessageWindow"
	assert WorldHudWindow.GetControl(3) is None, "Dialog View button should not exist on WorldHudWindow"

	# Verify dynamic ScenePlate overrides & rules
	ScenePlate.SetPlate("plt_override")
	assert ScenePlate.ResolveScenePlate({"Dialog": "NPC01", "StateIndex": 0, "SpeakerScriptName": "npc01", "Speaker": ""}, cfg) == "plt_override"
	ScenePlate.ClearPlate()
	plate = ScenePlate.SetPlate.ResolveScenePlate({"Dialog": "NPC01", "StateIndex": 0, "SpeakerScriptName": "npc01", "Speaker": ""}, cfg)
	assert isinstance(plate, str) and len(plate) > 0

	AdjustPrimaryVariable()
	ProjectConfig.OpenOptionsWindow()
	ProjectConfig.CloseOptionsWindow()
	ProjectConfig.OpenGuideWindow()
	ProjectConfig.CloseGuideWindow()

	speaker, dlg_res = ("npc01", "NPC01") if proj_id in ("lonelyspacegame", "scl") or GemRB.HasResource("NPC01", IE_DLG_CLASS_ID) else ("ELDER", "ELDER")

	def _safe(fn):
		def _wrapped():
			try:
				fn()
			except Exception:
				traceback.print_exc()
				GemRB.SetVar("OPT_CINEMATIC_DLG_SET", 0)
				GemRB.Quit()
		return _wrapped

	def _finish():
		GemRB.SetVar("OPT_CINEMATIC_DLG_SET", 0)
		ScenePlate.ClearPlate()
		ScenePlate.CloseDialogOverlay()
		print(f"LIVE_DIALOG_AUTOTEST_PASS project={proj_id}")
		print(f"MODULE_AUTOTEST_PASS project={proj_id}")
		print("CHROME_LAMENTED_AUTOTEST_PASS")
		GemRB.Quit()

	def _check_cinematic_closed():
		st = GemRB.GetDialogState()
		assert st.get("Active") is False, f"EndConversation failed to close dialog: {st}"
		assert ScenePlate.ScenePlateWindow is None, "ScenePlateWindow must close on dialog end"
		msg = GemRB.GetView("MSGWIN")
		assert msg is not None and msg.IsVisible(), "HUD MSGWIN must be restored after Cinematic dialog"
		GemRB.SetTimer(_safe(_finish), 100, 0)

	def _check_cinematic_open():
		st = GemRB.GetDialogState()
		assert st.get("Active") is True, f"Cinematic dialog failed to open: {st}"
		assert st.get("Dialog", "").upper() == dlg_res, f"Unexpected dialog: {st}"
		assert ScenePlate.ScenePlateWindow is not None, "ScenePlateWindow must open in Cinematic mode"
		sbtn = ScenePlate.ScenePlateWindow.GetControl(1)
		assert sbtn is not None, "Scene Plate control 1 missing"
		sframe = sbtn.GetFrame()
		print(f"AUTOTEST_SCENE_PLATE_FRAME={sframe}")
		assert sframe["w"] >= 650 and sframe["h"] >= 220, f"Scene Plate viewport too small: {sframe}"
		btn20 = ScenePlate.ScenePlateWindow.GetControl(20)
		assert btn20 is not None, "Choice/action button 20 missing"
		msg = GemRB.GetView("MSGWIN")
		assert msg is None or not msg.IsVisible(), "HUD MSGWIN must be hidden during Cinematic dialog"

		# Invoke the actual button callback wired to choice button 20
		prev_state = int(st.get("StateIndex", -1))
		assert len(ScenePlate._ActiveCallbacks) > 0, "No active button callbacks registered on ScenePlateWindow"
		ScenePlate._ActiveCallbacks[0]()
		st2 = GemRB.GetDialogState()
		print(f"AUTOTEST_DIALOG_TRANSITION prev_state={prev_state} next_active={st2.get('Active')} next_state={st2.get('StateIndex')}")
		if st2.get("Active"):
			assert int(st2.get("StateIndex", -1)) != prev_state, "Clicking choice button 20 did not advance StateIndex"
			assert ScenePlate.ScenePlateWindow is not None, "ScenePlateWindow must remain open on State 1"
			assert ScenePlate.ScenePlateWindow.GetControl(20) is not None, "State 1 choice button 20 missing after transition"
			ScenePlate.EndConversation()
		GemRB.SetTimer(_safe(_check_cinematic_closed), 150, 0)

	def _start_cinematic():
		GemRB.SetVar("OPT_CINEMATIC_DLG_SET", 1)
		GemRB.SetVar("OPT_CINEMATIC_DLG", 1)
		assert ScenePlate.IsCinematicEnabled() is True
		GemRB.ExecuteString(f'SetGlobal("npc01_seen","GLOBAL",1)')
		GemRB.ExecuteString(f'ActionOverride("{speaker}",ClearActions(Myself))')
		GemRB.ExecuteString(f'ActionOverride("{speaker}",StartDialogOverride("{dlg_res}",Player1,0,0,0))')
		GemRB.SetTimer(_safe(_check_cinematic_open), 350, 0)

	def _check_classic_open():
		st = GemRB.GetDialogState()
		assert st.get("Active") is True, f"Classic dialog failed to open: {st}"
		assert ScenePlate.ScenePlateWindow is None, "Classic mode must not open ScenePlateWindow"
		GemRB.SelectDialogOption(-2)
		GemRB.SetTimer(_safe(_start_cinematic), 250, 0)

	def _start_classic():
		GemRB.SetVar("OPT_CINEMATIC_DLG_SET", 1)
		GemRB.SetVar("OPT_CINEMATIC_DLG", 0)
		assert ScenePlate.IsCinematicEnabled() is False
		GemRB.ExecuteString(f'SetGlobal("npc01_seen","GLOBAL",1)')
		GemRB.ExecuteString(f'ActionOverride("{speaker}",ClearActions(Myself))')
		GemRB.ExecuteString(f'ActionOverride("{speaker}",StartDialogOverride("{dlg_res}",Player1,0,0,0))')
		GemRB.SetTimer(_safe(_check_classic_open), 350, 0)

	GemRB.SetTimer(_safe(_start_classic), 200, 0)


def OnLoad():
	global MessageWindow, WorldStripLabel
	cfg = _get_config()
	wv = cfg.get("world_view", {})

	MessageWindow = GemRB.LoadWindow(0, GUICommon.GetWindowPack(), WINDOW_BOTTOM | WINDOW_HCENTER)
	MessageWindow.SetFlags(WF_BORDERLESS | IE_GUI_VIEW_IGNORE_EVENTS, OP_OR)
	MessageWindow.AddAlias("MSGWIN")
	MessageWindow.AddAlias("HIDE_CUT", 0)
	if wv.get("hud_plate"):
		MessageWindow.SetBackground(wv["hud_plate"])

	TMessageTA = MessageWindow.GetControl(0)
	TMessageTA.SetFlags(IE_GUI_TEXTAREA_AUTOSCROLL | IE_GUI_TEXTAREA_HISTORY)
	TMessageTA.SetResizeFlags(IE_GUI_VIEW_RESIZE_ALL)
	TMessageTA.AddAlias("MsgSys", 0)
	TMessageTA.AddAlias("MTA", 0)
	TMessageTA.SetColor(ColorRed, TA_COLOR_OPTIONS)
	TMessageTA.SetColor(ColorWhite, TA_COLOR_HOVER)

	results = Tests.RunTests()
	banner = wv.get("banner") or cfg.get("title", "Module")
	party_str = " & ".join(m.get("name", "") for m in cfg.get("party", [])) or "Party"
	TMessageTA.SetText(
		f"[color=8ce6ff]{banner}[/color]\n"
		f"Party: {party_str}\n"
		+ results
	)

	PauseButton = MessageWindow.GetControl(2)
	PauseButton.OnPress(lambda: GemRB.GamePause(2, 0))
	PauseButton.SetAnimation("loading", 0, A_ANI_GAMEANIM)
	PauseButton.SetFlags(IE_GUI_BUTTON_PICTURE | IE_GUI_BUTTON_NORMAL, OP_SET)

	MapButton = MessageWindow.GetControl(3)
	MapButton.SetText("M")
	MapButton.OnPress(GUIMA.OpenMapWindow)

	CenterButton = MessageWindow.GetControl(4)
	CenterButton.SetText("C")
	CenterButton.OnPress(CenterOnParty)

	InventoryButton = MessageWindow.GetControl(5)
	InventoryButton.SetText("I")
	InventoryButton.OnPress(GUIINV.OpenInventoryWindow)

	hud_ui = ProjectConfig.get_ui_layout(cfg)["world_hud"]
	st_cfg = hud_ui["strip"]
	WorldStripLabel = MessageWindow.CreateLabel(
		20, int(st_cfg["x"]), int(st_cfg["y"]), int(st_cfg["w"]), int(st_cfg["h"]), "FLOATTXT", "", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE
	)
	WorldStripLabel.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	WorldStripLabel.SetColor({"r": int(st_cfg["text_r"]), "g": int(st_cfg["text_g"]), "b": int(st_cfg["text_b"]), "a": 255})
	WorldStripLabel.SetVisible(bool(st_cfg.get("visible", True)))

	ob_cfg = hud_ui["options_btn"]
	OptBtn = MessageWindow.CreateButton(22, int(ob_cfg["x"]), int(ob_cfg["y"]), int(ob_cfg["w"]), int(ob_cfg["h"]))
	ProjectConfig.style_button(
		OptBtn,
		ob_cfg.get("label") or "Options",
		{"r": int(ob_cfg["bg_r"]), "g": int(ob_cfg["bg_g"]), "b": int(ob_cfg["bg_b"]), "a": 240},
		{"r": int(ob_cfg["text_r"]), "g": int(ob_cfg["text_g"]), "b": int(ob_cfg["text_b"]), "a": 255},
	)
	OptBtn.SetVisible(bool(ob_cfg.get("visible", True)))
	OptBtn.OnPress(ProjectConfig.OpenOptionsWindow)

	gb_cfg = hud_ui["guide_btn"]
	GuideBtn = MessageWindow.CreateButton(23, int(gb_cfg["x"]), int(gb_cfg["y"]), int(gb_cfg["w"]), int(gb_cfg["h"]))
	ProjectConfig.style_button(
		GuideBtn,
		gb_cfg.get("label") or "Guide",
		{"r": int(gb_cfg["bg_r"]), "g": int(gb_cfg["bg_g"]), "b": int(gb_cfg["bg_b"]), "a": 240},
		{"r": int(gb_cfg["text_r"]), "g": int(gb_cfg["text_g"]), "b": int(gb_cfg["text_b"]), "a": 255},
	)
	GuideBtn.SetVisible(bool(gb_cfg.get("visible", True)))
	GuideBtn.OnPress(ProjectConfig.OpenGuideWindow)

	_create_world_hud_cluster()
	RefreshWorldViewHUD()

	if os.environ.get("CL_AUTOTEST") == "1":
		_run_autotest()


def UpdateControlStatus():
	RefreshWorldViewHUD()


def ToggleMenuWindow():
	ProjectConfig.OpenOptionsWindow()
