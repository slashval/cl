# Modular project configuration, Options Menu, and Module Guide windows for GemRB demo runtime

import json
import os
import GemRB
from GUIDefines import *

IE_GUI_WINDOW = 255

_OptionsWindow = None
_GuideWindow = None


def load_project_config():
	"""Load game/override/project_config.json for the currently active .clproj module."""
	here = os.path.dirname(os.path.abspath(__file__))
	root = os.path.dirname(os.path.dirname(os.path.dirname(here)))
	cfg_path = os.path.join(root, "game", "override", "project_config.json")
	if os.path.exists(cfg_path):
		try:
			with open(cfg_path, "r", encoding="utf-8") as f:
				return json.load(f)
		except Exception:
			pass
	return {
		"id": "default",
		"title": "Modular GemRB Module",
		"subtitle": "Starter Template",
		"engine": {"width": 800, "height": 600, "theme_music": "theme.mus", "start_area": "AR0001"},
		"title_screen": {
			"background": "startwin",
			"new_game_label": "New Game",
			"allow_custom_name": True,
			"default_name": "Adventurer",
			"guide_title": "Module Guide",
			"guide_text": "Use WORLD VIEW to explore and DIALOG VIEW for scene conversations.",
		},
		"options_defaults": {"difficulty": 2, "subtitles": True, "mouse_scroll": 36, "tooltip_delay": 500, "brightness": 20, "contrast": 1, "audio_enabled": True},
		"party": [{"slot": 1, "cre": "protagon", "name": "Adventurer", "sound": "male001", "str": 14, "portrait": "portr1L"}],
		"variables": [{"name": "HEALTH", "label": "Health", "initial": 100}],
		"world_view": {"banner": "WORLD VIEW", "hud_plate": "purple", "primary_portrait": "portr1L", "gauges": ["HEALTH"], "action_label": "Dialog View"},
		"dialog_view": {
			"dialog_mode": "classic",
			"title": "DIALOG VIEW",
			"scene_plate": "dlgscene",
			"window": {
				"center_on_screen": True,
				"x": 60, "y": 16, "w": 720, "h": 420,
				"bg_r": 12, "bg_g": 16, "bg_b": 22, "bg_a": 244,
				"speaker_r": 255, "speaker_g": 220, "speaker_b": 120,
				"text_r": 232, "text_g": 238, "text_b": 246,
			},
			"flags": {
				"show_scene_plate": True,
				"show_npc_portrait": True,
				"show_speaker_name": True,
				"show_hud_gauges": True,
				"dim_background": True,
				"allow_esc_close": True,
			},
		},
	}


def get_dialog_view_settings(cfg=None):
	if cfg is None:
		cfg = load_project_config()
	dv = dict(cfg.get("dialog_view") or {})
	flags = dict(dv.get("flags") or {})
	win = dict(dv.get("window") or {})

	raw_mode = str(dv.get("dialog_mode") or "").strip().lower()
	if raw_mode in ("cinematic", "cinematic_replace", "cinematic_tandem"):
		mode = "cinematic"
	elif raw_mode == "classic":
		mode = "classic"
	elif "cinematic_dialog" in flags:
		mode = "cinematic" if flags.get("cinematic_dialog") else "classic"
	else:
		mode = "classic"

	flags.setdefault("show_scene_plate", True)
	flags.setdefault("show_npc_portrait", True)
	flags.setdefault("show_speaker_name", True)
	flags.setdefault("show_hud_gauges", True)
	flags.setdefault("dim_background", True)
	flags.setdefault("allow_esc_close", True)

	win.setdefault("center_on_screen", True)
	win.setdefault("x", 20)
	win.setdefault("y", 36)
	win.setdefault("w", 760)
	win.setdefault("h", 528)
	win.setdefault("bg_r", 12)
	win.setdefault("bg_g", 16)
	win.setdefault("bg_b", 22)
	win.setdefault("bg_a", 244)
	win.setdefault("speaker_r", 255)
	win.setdefault("speaker_g", 220)
	win.setdefault("speaker_b", 120)
	win.setdefault("text_r", 232)
	win.setdefault("text_g", 238)
	win.setdefault("text_b", 246)
	dv["dialog_mode"] = mode
	dv["flags"] = flags
	dv["window"] = win
	return dv


def _merge_layout(defaults, overrides):
	out = {}
	for k, v in defaults.items():
		ov = overrides.get(k) if isinstance(overrides, dict) else None
		if isinstance(v, dict):
			merged = dict(v)
			if isinstance(ov, dict):
				merged.update(ov)
			out[k] = merged
		else:
			out[k] = ov if ov is not None else v
	return out


def get_ui_layout(cfg=None):
	"""Return normalized WYSIWYG UI layout tables for World HUD, Scene Plate, and Title Screen."""
	if cfg is None:
		cfg = load_project_config()
	raw = cfg.get("ui_layout") or {}
	ts = cfg.get("title_screen") or {}

	world_def = {
		"cluster": {"visible": True, "x": 10, "y": 248, "w": 240, "h": 104, "bg_r": 16, "bg_g": 20, "bg_b": 28, "bg_a": 225},
		"portrait": {"visible": True, "x": 6, "y": 8, "w": 56, "h": 88},
		"label": {"visible": True, "x": 68, "y": 10, "w": 166, "h": 84, "text_r": 230, "text_g": 242, "text_b": 255, "name_mode": "selected", "custom_text": "", "max_gauges": 2},
		"strip": {"visible": True, "x": 22, "y": 194, "w": 520, "h": 28, "text_r": 240, "text_g": 225, "text_b": 155},
		"options_btn": {"visible": True, "label": "Options", "x": 560, "y": 192, "w": 106, "h": 30, "bg_r": 32, "bg_g": 42, "bg_b": 56, "text_r": 225, "text_g": 240, "text_b": 255},
		"guide_btn": {"visible": True, "label": "Guide", "x": 672, "y": 192, "w": 108, "h": 30, "bg_r": 32, "bg_g": 42, "bg_b": 56, "text_r": 225, "text_g": 240, "text_b": 255},
	}
	scene_def = {
		"portrait_box": {"w": 64, "h": 84},
		"plate_box": {"h": 284},
		"choice_btn": {"h": 24, "gap": 28, "bg_r": 28, "bg_g": 36, "bg_b": 48, "text_r": 230, "text_g": 240, "text_b": 250},
		"continue_btn": {"label": "Continue", "bg_r": 38, "bg_g": 54, "bg_b": 74, "text_r": 235, "text_g": 245, "text_b": 255},
		"end_btn": {"visible": True, "label": "End Conversation", "w": 200, "h": 24, "bg_r": 65, "bg_g": 32, "bg_b": 36, "text_r": 255, "text_g": 210, "text_b": 210},
	}
	title_def = {
		"subtitle_banner": {"visible": True, "text": "", "x": 40, "y": 128, "w": 720, "h": 24, "text_r": 165, "text_g": 225, "text_b": 255},
		"new_game_btn": {"visible": True, "label": ts.get("new_game_label") or "New Game"},
		"guide_btn": {"visible": True, "label": "Tutorial Guide", "x": 40, "y": 470, "w": 180, "h": 32, "bg_r": 32, "bg_g": 42, "bg_b": 56, "text_r": 225, "text_g": 240, "text_b": 255},
		"options_btn": {"visible": True, "label": "Options Menu", "x": 232, "y": 470, "w": 180, "h": 32, "bg_r": 32, "bg_g": 42, "bg_b": 56, "text_r": 225, "text_g": 240, "text_b": 255},
		"quit_btn": {"visible": True, "label": "Quit"},
		"version_label": {"visible": True, "text": ""},
	}
	return {
		"world_hud": _merge_layout(world_def, raw.get("world_hud")),
		"scene_plate": _merge_layout(scene_def, raw.get("scene_plate")),
		"title_screen": _merge_layout(title_def, raw.get("title_screen")),
	}


def style_button(btn, text, bg=None, fg=None):
	if bg is None:
		bg = {"r": 32, "g": 42, "b": 56, "a": 240}
	if fg is None:
		fg = {"r": 225, "g": 240, "b": 255, "a": 255}
	btn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_NORMAL, OP_SET)
	btn.SetFlags(IE_GUI_BUTTON_CAPS, OP_NAND)
	btn.SetBackground(bg)
	btn.SetColor(fg, 0)
	btn.SetText(text)


def CloseOptionsWindow():
	global _OptionsWindow
	if _OptionsWindow:
		_OptionsWindow.Close()
		_OptionsWindow = None


def OpenOptionsWindow():
	"""Open the modular in-engine Options Menu (Difficulty, Subtitles, Scroll, Gamma, Audio, Fullscreen)."""
	global _OptionsWindow
	if _OptionsWindow:
		CloseOptionsWindow()
		return

	cfg = load_project_config()
	opts = cfg.get("options_defaults", {})
	dv = get_dialog_view_settings(cfg)
	def_cin = 1 if dv["dialog_mode"] == "cinematic" else 0

	state = {
		"difficulty": GemRB.GetVar("OPT_DIFF") or int(opts.get("difficulty", 2)),
		"subtitles": GemRB.GetVar("OPT_SUBS") if GemRB.GetVar("OPT_SUBS_SET") else (1 if opts.get("subtitles", True) else 0),
		"scroll": GemRB.GetVar("OPT_SCROLL") or int(opts.get("mouse_scroll", 36)),
		"brightness": GemRB.GetVar("OPT_BRIGHT") or int(opts.get("brightness", 20)),
		"audio": GemRB.GetVar("OPT_AUDIO") if GemRB.GetVar("OPT_AUDIO_SET") else (1 if opts.get("audio_enabled", True) else 0),
		"fullscreen": GemRB.GetVar("OPT_FS") or 0,
		"cinematic_dlg": GemRB.GetVar("OPT_CINEMATIC_DLG") if GemRB.GetVar("OPT_CINEMATIC_DLG_SET") else def_cin,
	}

	_OptionsWindow = GemRB.CreateView(61, IE_GUI_WINDOW, {"x": 140, "y": 60, "w": 520, "h": 420})
	_OptionsWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
	_OptionsWindow.SetBackground({"r": 16, "g": 20, "b": 28, "a": 245})

	hdr = _OptionsWindow.CreateLabel(1, 20, 16, 480, 26, "NORMAL", f"Options — {cfg.get('title', 'Module')}", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
	hdr.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	hdr.SetColor({"r": 160, "g": 225, "b": 255, "a": 255})

	status_lbl = _OptionsWindow.CreateLabel(2, 20, 340, 480, 24, "FLOATTXT", "Configure runtime audio, video, and dialog presentation.", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
	status_lbl.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	status_lbl.SetColor({"r": 235, "g": 210, "b": 135, "a": 255})

	diff_names = ["Story", "Normal", "Core", "Hard", "Insane"]
	b_diff = _OptionsWindow.CreateButton(10, 20, 56, 480, 32)
	b_sub = _OptionsWindow.CreateButton(11, 20, 96, 480, 32)
	b_scr = _OptionsWindow.CreateButton(12, 20, 136, 480, 32)
	b_brt = _OptionsWindow.CreateButton(13, 20, 176, 480, 32)
	b_aud = _OptionsWindow.CreateButton(14, 20, 216, 480, 32)
	b_fs = _OptionsWindow.CreateButton(15, 20, 256, 480, 32)
	b_dlg = _OptionsWindow.CreateButton(16, 20, 296, 480, 32)

	def _refresh():
		GemRB.SetVar("OPT_DIFF", state["difficulty"])
		GemRB.SetVar("OPT_SUBS", state["subtitles"])
		GemRB.SetVar("OPT_SUBS_SET", 1)
		GemRB.SetVar("OPT_SCROLL", state["scroll"])
		GemRB.SetVar("OPT_BRIGHT", state["brightness"])
		GemRB.SetVar("OPT_AUDIO", state["audio"])
		GemRB.SetVar("OPT_AUDIO_SET", 1)
		GemRB.SetVar("OPT_FS", state["fullscreen"])
		GemRB.SetVar("OPT_CINEMATIC_DLG", state["cinematic_dlg"])
		GemRB.SetVar("OPT_CINEMATIC_DLG_SET", 1)

		d_idx = max(0, min(len(diff_names) - 1, state["difficulty"] - 1))
		style_button(b_diff, f"Difficulty Mode: {diff_names[d_idx]} ({state['difficulty']}/5)")
		style_button(b_sub, f"Dialog Subtitles: {'Enabled' if state['subtitles'] else 'Disabled'}")
		style_button(b_scr, f"Mouse Scroll Speed: {state['scroll']}")
		style_button(b_brt, f"Brightness Level: {state['brightness']}/40")
		style_button(b_aud, f"Audio & Ambience: {'On' if state['audio'] else 'Muted'}")
		style_button(b_fs, f"Display Mode: {'Fullscreen' if state['fullscreen'] else 'Windowed'}")
		style_button(b_dlg, f"Dialog Mode: {'Cinematic' if state['cinematic_dlg'] else 'Classic'}")

	def _cycle_diff():
		state["difficulty"] = (state["difficulty"] % 5) + 1
		_refresh()

	def _toggle_sub():
		state["subtitles"] = 0 if state["subtitles"] else 1
		_refresh()

	def _cycle_scroll():
		state["scroll"] = 20 if state["scroll"] >= 60 else state["scroll"] + 10
		GemRB.SetMouseScrollSpeed(state["scroll"])
		_refresh()

	def _cycle_bright():
		state["brightness"] = 10 if state["brightness"] >= 35 else state["brightness"] + 5
		GemRB.SetGamma(state["brightness"], int(opts.get("contrast", 1)))
		_refresh()

	def _toggle_audio():
		state["audio"] = 0 if state["audio"] else 1
		GemRB.UpdateAmbientsVolume()
		_refresh()

	def _toggle_fs():
		state["fullscreen"] = 0 if state["fullscreen"] else 1
		GemRB.SetFullScreen(state["fullscreen"])
		_refresh()

	def _toggle_dlg():
		state["cinematic_dlg"] = 0 if state["cinematic_dlg"] else 1
		_refresh()

	b_diff.OnPress(_cycle_diff)
	b_sub.OnPress(_toggle_sub)
	b_scr.OnPress(_cycle_scroll)
	b_brt.OnPress(_cycle_bright)
	b_aud.OnPress(_toggle_audio)
	b_fs.OnPress(_toggle_fs)
	b_dlg.OnPress(_toggle_dlg)
	_refresh()

	close_btn = _OptionsWindow.CreateButton(20, 170, 376, 180, 30)
	style_button(close_btn, "Apply & Close", {"r": 40, "g": 65, "b": 46, "a": 240}, {"r": 220, "g": 255, "b": 225, "a": 255})
	close_btn.OnPress(CloseOptionsWindow)
	close_btn.MakeEscape()
	_OptionsWindow.ShowModal(MODAL_SHADOW_GRAY)


def CloseGuideWindow():
	global _GuideWindow
	if _GuideWindow:
		_GuideWindow.Close()
		_GuideWindow = None


def OpenGuideWindow():
	"""Open the in-engine Tutorial / Adventure Guide loaded from active .clproj metadata."""
	global _GuideWindow
	if _GuideWindow:
		CloseGuideWindow()
		return

	cfg = load_project_config()
	ts = cfg.get("title_screen", {})
	title = ts.get("guide_title") or f"{cfg.get('title', 'Module')} — Guide"
	body = ts.get("guide_text") or "Explore areas using WORLD VIEW and converse with NPCs or test DIALOG VIEW."

	_GuideWindow = GemRB.CreateView(62, IE_GUI_WINDOW, {"x": 120, "y": 70, "w": 560, "h": 400})
	_GuideWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
	_GuideWindow.SetBackground({"r": 15, "g": 19, "b": 27, "a": 245})

	hdr = _GuideWindow.CreateLabel(1, 20, 16, 520, 26, "NORMAL", title, IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
	hdr.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	hdr.SetColor({"r": 160, "g": 225, "b": 255, "a": 255})

	ta = _GuideWindow.CreateTextArea(2, 20, 52, 520, 290, "NORMAL")
	ta.SetText(body)

	close_btn = _GuideWindow.CreateButton(3, 190, 354, 180, 30)
	style_button(close_btn, "Close Guide", {"r": 60, "g": 34, "b": 38, "a": 240}, {"r": 255, "g": 220, "b": 220, "a": 255})
	close_btn.OnPress(CloseGuideWindow)
	close_btn.MakeEscape()
	_GuideWindow.ShowModal(MODAL_SHADOW_GRAY)
