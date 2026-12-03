# ScenePlate.py — Modular Scene Plate overlay and per-dialog / per-character plate resolver.
# Edit this script or SCENEPLT.2DA to customize dialog presentation, plates, and scripted overrides.

import os
import GemRB
import CommonWindow
import ProjectConfig
from UIControls import Btn, Lbl
from GUIDefines import *

IE_GUI_WINDOW = 255
MAX_CHOICES = 6

ScenePlateWindow = None
_PlateOverride = ""
_WinIdSeq = 70
_ActiveCallbacks = []


def SetPlate(resref):
	"""Override the active Scene Plate ResRef from Python GUIScript."""
	global _PlateOverride
	_PlateOverride = (resref or "").strip()
	if ScenePlateWindow:
		UpdateDialogState()


def ClearPlate():
	"""Clear any runtime Python Scene Plate override."""
	global _PlateOverride
	_PlateOverride = ""


def IsCinematicEnabled():
	"""Return True when Display Mode is set to Cinematic."""
	if GemRB.GetVar("OPT_CINEMATIC_DLG_SET"):
		return bool(GemRB.GetVar("OPT_CINEMATIC_DLG"))
	dv = ProjectConfig.get_dialog_view_settings()
	return dv.get("dialog_mode") == "cinematic"


def _root_dir():
	here = os.path.dirname(os.path.abspath(__file__))
	return os.path.dirname(os.path.dirname(os.path.dirname(here)))


def _load_sceneplt_rows():
	"""Parse game/override/sceneplt.2da into (type, key, state, plate) tuples."""
	path = os.path.join(_root_dir(), "game", "override", "sceneplt.2da")
	if not os.path.exists(path):
		path = os.path.join(_root_dir(), "game", "override", "SCENEPLT.2DA")
	if not os.path.exists(path):
		return []
	rows = []
	try:
		with open(path, "r", encoding="utf-8", errors="replace") as f:
			lines = [ln.strip() for ln in f if ln.strip() and not ln.strip().startswith("#")]
		for ln in lines[3:]:
			parts = ln.split()
			if len(parts) >= 5:
				rows.append((parts[0], parts[1].upper(), parts[2].upper(), parts[3].upper(), parts[4]))
	except Exception:
		pass
	return rows


def _get_script_plate_var():
	v = 0
	try:
		v = GemRB.GetGameVar("SCENE_PLATE_ID", 0) or 0
	except Exception:
		v = 0
	if not v:
		v = GemRB.GetVar("SCENE_PLATE_ID") or 0
	return int(v)


def ResolveScenePlate(info, cfg=None):
	"""Resolve Scene Plate ResRef by override -> SCENE_PLATE_ID -> STATE -> DIALOG -> CHARACTER -> default."""
	if cfg is None:
		cfg = ProjectConfig.load_project_config()
	dv = ProjectConfig.get_dialog_view_settings(cfg)
	default_plate = (dv.get("scene_plate") or "dlgscene").strip()

	if _PlateOverride:
		return _PlateOverride

	rows = _load_sceneplt_rows()
	var_id = _get_script_plate_var()
	if var_id > 0:
		for _rid, rtype, rkey, _rstate, plate in rows:
			if rtype == "VAR" and rkey == str(var_id):
				return plate

	dlg_id = (info.get("Dialog") or "").strip().upper()
	state_idx = str(info.get("StateIndex", -1))
	spk_id = (info.get("SpeakerScriptName") or "").strip().upper()
	spk_name = (info.get("Speaker") or "").strip().upper()

	for _rid, rtype, rkey, rstate, plate in rows:
		if rtype == "STATE" and dlg_id and rkey == dlg_id and rstate == state_idx:
			return plate

	for _rid, rtype, rkey, _rstate, plate in rows:
		if rtype == "DIALOG" and dlg_id and rkey == dlg_id:
			return plate

	for _rid, rtype, rkey, _rstate, plate in rows:
		if rtype == "CHARACTER" and (rkey == spk_id or (spk_name and rkey == spk_name)):
			return plate

	return default_plate


def _set_hud_hidden(hidden):
	CommonWindow.SetGameGUIHidden(hidden)
	msg = GemRB.GetView("MSGWIN")
	if msg:
		msg.SetVisible(not hidden)
	try:
		import MessageWindow
		if MessageWindow.WorldHudWindow:
			MessageWindow.WorldHudWindow.SetVisible(not hidden)
	except Exception:
		pass


def _format_gauges(cfg, max_items=4):
	wv = cfg.get("world_view", {})
	want_names = wv.get("gauges") or []
	meta = {v["name"]: v for v in cfg.get("variables", []) if v.get("name")}
	if not want_names:
		want_names = list(meta.keys())
	parts = []
	for vname in want_names[:max_items]:
		label = meta.get(vname, {}).get("label", vname)
		parts.append(f"{label}: {GemRB.GetVar(vname)}")
	return "  |  ".join(parts)


def CloseDialogOverlay():
	global ScenePlateWindow, _ActiveCallbacks
	_ActiveCallbacks = []
	if ScenePlateWindow:
		try:
			ScenePlateWindow.Close()
		except Exception:
			pass
		ScenePlateWindow = None


def ChooseOption(opt_idx=0):
	if not isinstance(opt_idx, int):
		val = getattr(opt_idx, "Value", None)
		opt_idx = int(val) if val is not None else 0
	GemRB.SelectDialogOption(int(opt_idx))


def _make_choice_handler(opt_idx):
	def _on_choice():
		ChooseOption(opt_idx)
	return _on_choice


def EndConversation():
	GemRB.SelectDialogOption(-2)


def ContinueConversation():
	opt = GemRB.GetVar("DialogOption")
	GemRB.SelectDialogOption(int(opt) if opt is not None else 0)


def _render_window(mode="choices", is_end=False):
	global ScenePlateWindow, _WinIdSeq, _ActiveCallbacks
	CloseDialogOverlay()

	cfg = ProjectConfig.load_project_config()
	eng = cfg.get("engine", {})
	dv = ProjectConfig.get_dialog_view_settings(cfg)
	win_cfg = dv["window"]
	flags = dv["flags"]
	info = GemRB.GetDialogState()

	w = max(680, int(win_cfg.get("w", 760)))
	h = max(480, int(win_cfg.get("h", 528)))
	if win_cfg.get("center_on_screen", True):
		sw = max(w, int(eng.get("width", 800)))
		sh = max(h, int(eng.get("height", 600)))
		x = (sw - w) // 2
		y = (sh - h) // 2
	else:
		x = int(win_cfg["x"])
		y = int(win_cfg["y"])

	_WinIdSeq = 70 + ((_WinIdSeq - 69) % 6)
	ScenePlateWindow = GemRB.CreateView(_WinIdSeq, IE_GUI_WINDOW, {"x": x, "y": y, "w": w, "h": h})
	ScenePlateWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
	ScenePlateWindow.SetBackground({
		"r": int(win_cfg["bg_r"]),
		"g": int(win_cfg["bg_g"]),
		"b": int(win_cfg["bg_b"]),
		"a": int(win_cfg["bg_a"]),
	})

	sp_ui = ProjectConfig.get_ui_layout(cfg)["scene_plate"]
	pbox = sp_ui["portrait_box"]
	sbox = sp_ui["plate_box"]
	ch_cfg = sp_ui["choice_btn"]
	ct_cfg = sp_ui["continue_btn"]
	end_cfg = sp_ui["end_btn"]

	pad = 12
	ch_h = max(20, int(ch_cfg.get("h", 24)))
	ch_gap = max(ch_h + 3, int(ch_cfg.get("gap", 28)))

	opts = info.get("Options") or []
	action_rows = max(1, len(opts[:MAX_CHOICES])) if mode == "choices" else 1
	show_end = bool(flags.get("allow_esc_close", True)) and bool(end_cfg.get("visible", True))
	eh = max(20, int(end_cfg.get("h", 24)))
	footer_h = (eh + 14) if show_end else 10
	buttons_h = max(32, action_rows * ch_gap + 6)

	# Compact speaker + dialogue band directly above the choice buttons so the Scene Plate
	# fills the entire upper cinematic viewport (matching the user's reference layout).
	header_h = (20 if flags.get("show_speaker_name", True) else 0) + (18 if flags.get("show_hud_gauges", True) else 0)
	text_h = 56
	dialog_band_h = max(78, header_h + text_h + 4)

	if flags.get("show_scene_plate", True):
		cfg_plate_h = int(sbox.get("h", 284))
		if cfg_plate_h <= 140:
			cfg_plate_h = 284
		avail_plate_h = h - pad - dialog_band_h - buttons_h - footer_h - 14
		plate_h = max(180, min(cfg_plate_h, avail_plate_h) if avail_plate_h >= 180 else max(150, avail_plate_h))
		plate_w = w - pad * 2
		sbtn = ScenePlateWindow.CreateButton(1, pad, pad, plate_w, plate_h)
		sbtn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_PICTURE | IE_GUI_BUTTON_SCALE_PICTURE | IE_GUI_VIEW_IGNORE_EVENTS, OP_SET)
		sbtn.SetState(IE_GUI_BUTTON_LOCKED)
		sbtn.SetPicture(ResolveScenePlate(info, cfg))
		Btn.register("ScenePlate", sbtn)
		y_cur = pad + plate_h + 8
	else:
		y_cur = pad

	text_x = pad
	text_w = w - pad * 2
	if flags.get("show_npc_portrait", True):
		pw = min(76, max(54, int(pbox.get("w", 64))))
		ph = min(96, max(72, dialog_band_h - 4))
		pbtn = ScenePlateWindow.CreateButton(2, pad, y_cur, pw, ph)
		pbtn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_PICTURE | IE_GUI_BUTTON_SCALE_PICTURE | IE_GUI_VIEW_IGNORE_EVENTS, OP_SET)
		pbtn.SetState(IE_GUI_BUTTON_LOCKED)
		sprite = info.get("PortraitSprite")
		if sprite:
			pbtn.SetPicture(sprite)
		else:
			resref = (info.get("PortraitResRef") or "").strip() or (cfg.get("world_view", {}).get("primary_portrait") or "portr1L")
			pbtn.SetPicture(resref)
		Btn.register("ScenePortrait", pbtn)
		text_x = pad + pw + 10
		text_w = w - text_x - pad

	if flags.get("show_speaker_name", True):
		spk = (info.get("Speaker") or dv.get("title") or "Speaker").strip()
		dlg_res = (info.get("Dialog") or "").upper()
		title_txt = f"{spk}  [{dlg_res}]" if dlg_res else spk
		slbl = ScenePlateWindow.CreateLabel(3, text_x, y_cur, text_w, 20, "NORMAL", title_txt, IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
		slbl.SetFlags(IE_GUI_LABEL_USE_COLOR | IE_GUI_VIEW_IGNORE_EVENTS, OP_OR)
		slbl.SetColor({"r": int(win_cfg["speaker_r"]), "g": int(win_cfg["speaker_g"]), "b": int(win_cfg["speaker_b"]), "a": 255})
		Lbl.register("SceneSpeaker", slbl)
		y_cur += 20

	if flags.get("show_hud_gauges", True):
		g_txt = _format_gauges(cfg)
		if g_txt:
			glbl = ScenePlateWindow.CreateLabel(4, text_x, y_cur, text_w, 16, "FLOATTXT", g_txt, IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
			glbl.SetFlags(IE_GUI_LABEL_USE_COLOR | IE_GUI_VIEW_IGNORE_EVENTS, OP_OR)
			glbl.SetColor({"r": 155, "g": 215, "b": 245, "a": 255})
			Lbl.register("SceneGauges", glbl)
			y_cur += 18

	choices_y = h - footer_h - buttons_h
	ta_h = max(44, choices_y - y_cur - 6)
	ta = ScenePlateWindow.CreateTextArea(5, text_x, y_cur, text_w, ta_h, "NORMAL")
	ta.SetFlags(IE_GUI_TEXTAREA_AUTOSCROLL, OP_OR)
	ta.SetColor({"r": int(win_cfg["text_r"]), "g": int(win_cfg["text_g"]), "b": int(win_cfg["text_b"]), "a": 255}, TA_COLOR_NORMAL)
	ta.SetText(info.get("Text") or "")

	ch_bg = {"r": int(ch_cfg["bg_r"]), "g": int(ch_cfg["bg_g"]), "b": int(ch_cfg["bg_b"]), "a": 240}
	ch_fg = {"r": int(ch_cfg["text_r"]), "g": int(ch_cfg["text_g"]), "b": int(ch_cfg["text_b"]), "a": 255}
	if mode == "choices" and opts:
		for i, opt in enumerate(opts[:MAX_CHOICES]):
			opt_idx = int(opt["Index"])
			btn = ScenePlateWindow.CreateButton(20 + i, pad, choices_y + i * ch_gap, w - pad * 2, ch_h)
			ProjectConfig.style_button(btn, f"{i + 1}. {opt['Text']}", ch_bg, ch_fg)
			btn.SetValue(opt_idx)
			cb = _make_choice_handler(opt_idx)
			_ActiveCallbacks.append(cb)
			btn.OnPress(cb)
			if i < 9:
				btn.SetHotKey(chr(ord("1") + i), 0, False)
			if i == 0:
				btn.Focus()
			Btn.register(f"Choice{i}", btn)
	else:
		btn = ScenePlateWindow.CreateButton(20, pad, choices_y, w - pad * 2, ch_h + 2)
		lbl = (end_cfg.get("label") or "End Conversation") if (is_end or not opts) else (ct_cfg.get("label") or "Continue")
		ct_bg = {"r": int(ct_cfg["bg_r"]), "g": int(ct_cfg["bg_g"]), "b": int(ct_cfg["bg_b"]), "a": 245}
		ct_fg = {"r": int(ct_cfg["text_r"]), "g": int(ct_cfg["text_g"]), "b": int(ct_cfg["text_b"]), "a": 255}
		ProjectConfig.style_button(btn, lbl, ct_bg, ct_fg)
		cb = EndConversation if (is_end or not opts) else ContinueConversation
		_ActiveCallbacks.append(cb)
		btn.OnPress(cb)
		btn.MakeDefault(True)
		btn.Focus()
		Btn.register("Continue", btn)

	if show_end:
		ew = min(w - pad * 2, max(100, int(end_cfg.get("w", 200))))
		cbtn = ScenePlateWindow.CreateButton(14, (w - ew) // 2, h - eh - 8, ew, eh)
		ProjectConfig.style_button(
			cbtn,
			end_cfg.get("label") or "End Conversation",
			{"r": int(end_cfg["bg_r"]), "g": int(end_cfg["bg_g"]), "b": int(end_cfg["bg_b"]), "a": 240},
			{"r": int(end_cfg["text_r"]), "g": int(end_cfg["text_g"]), "b": int(end_cfg["text_b"]), "a": 255},
		)
		_ActiveCallbacks.append(EndConversation)
		cbtn.OnPress(EndConversation)
		cbtn.MakeEscape()
		Btn.register("EndConversation", cbtn)

	if flags.get("dim_background", True):
		ScenePlateWindow.ShowModal(MODAL_SHADOW_GRAY)
	else:
		ScenePlateWindow.ShowModal(MODAL_SHADOW_NONE)


def OnDialogStarted():
	_set_hud_hidden(True)


def UpdateDialogState():
	info = GemRB.GetDialogState()
	if not info.get("Active"):
		return
	_render_window(mode="choices")


def ShowContinue(is_end=False):
	_render_window(mode="continue", is_end=is_end)


def OnDialogEnded():
	ClearPlate()
	CloseDialogOverlay()
	_set_hud_hidden(False)
	try:
		import MessageWindow
		MessageWindow.RefreshWorldViewHUD()
	except Exception:
		pass
