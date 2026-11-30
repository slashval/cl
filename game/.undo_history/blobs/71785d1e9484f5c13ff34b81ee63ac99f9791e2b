# Modular Title Screen & Options Entrypoint driven by project_config.json

import os
import GemRB
from GUIDefines import *
import ProjectConfig

Name = "Adventurer"


def OnLoad():
	global Name
	cfg = ProjectConfig.load_project_config()
	ts = cfg.get("title_screen", {})
	eng = cfg.get("engine", {})
	Name = ts.get("default_name") or "Adventurer"

	launch_mode = os.environ.get("CL_LAUNCH_MODE", "").lower()
	autotest = os.environ.get("CL_AUTOTEST") == "1"

	if autotest:
		# Verify Title Screen Options & Guide instantiation without blocking headless autotest
		ProjectConfig.OpenOptionsWindow()
		ProjectConfig.CloseOptionsWindow()
		ProjectConfig.OpenGuideWindow()
		ProjectConfig.CloseGuideWindow()
		NewGame()
		return

	if launch_mode in ("world", "dialog_view") or (GemRB.GetVar("SkipIntroVideos") and launch_mode != "title"):
		NewGame()
		return

	StartWindow = GemRB.LoadWindow(0, "START")
	bg = ts.get("background")
	if bg:
		StartWindow.SetBackground(bg)

	def NewGamePress():
		global Name
		ne = StartWindow.GetControl(3)
		if ne:
			q = ne.QueryText()
			if q and q.strip():
				Name = q.strip()
		NewGame()

	ui_ts = ProjectConfig.get_ui_layout(cfg)["title_screen"]

	NewGameButton = StartWindow.GetControl(0)
	QuitGameButton = StartWindow.GetControl(1)
	ng_cfg = ui_ts["new_game_btn"]
	qb_cfg = ui_ts["quit_btn"]
	NewGameButton.SetText(ng_cfg.get("label") or ts.get("new_game_label") or "New Game")
	NewGameButton.SetVisible(bool(ng_cfg.get("visible", True)))
	QuitGameButton.SetText(qb_cfg.get("label") or "Quit")
	QuitGameButton.SetVisible(bool(qb_cfg.get("visible", True)))
	NewGameButton.OnPress(NewGamePress)
	QuitGameButton.OnPress(lambda: GemRB.Quit())
	QuitGameButton.MakeEscape()

	sub_cfg = ui_ts["subtitle_banner"]
	sub_txt = (sub_cfg.get("text") or "").strip() or f"{cfg.get('title', 'Module')} — {cfg.get('subtitle', '')}"
	SubLabel = StartWindow.CreateLabel(
		30,
		int(sub_cfg["x"]),
		int(sub_cfg["y"]),
		int(sub_cfg["w"]),
		int(sub_cfg["h"]),
		"NORMAL",
		sub_txt,
		IE_FONT_ALIGN_CENTER | IE_FONT_SINGLE_LINE,
	)
	SubLabel.SetFlags(IE_GUI_LABEL_USE_COLOR, OP_OR)
	SubLabel.SetColor({"r": int(sub_cfg["text_r"]), "g": int(sub_cfg["text_g"]), "b": int(sub_cfg["text_b"]), "a": 255})
	SubLabel.SetVisible(bool(sub_cfg.get("visible", True)))

	g_cfg = ui_ts["guide_btn"]
	GuideBtn = StartWindow.CreateButton(31, int(g_cfg["x"]), int(g_cfg["y"]), int(g_cfg["w"]), int(g_cfg["h"]))
	ProjectConfig.style_button(
		GuideBtn,
		g_cfg.get("label") or "Tutorial Guide",
		{"r": int(g_cfg["bg_r"]), "g": int(g_cfg["bg_g"]), "b": int(g_cfg["bg_b"]), "a": 240},
		{"r": int(g_cfg["text_r"]), "g": int(g_cfg["text_g"]), "b": int(g_cfg["text_b"]), "a": 255},
	)
	GuideBtn.SetVisible(bool(g_cfg.get("visible", True)))
	GuideBtn.OnPress(ProjectConfig.OpenGuideWindow)

	o_cfg = ui_ts["options_btn"]
	OptsBtn = StartWindow.CreateButton(32, int(o_cfg["x"]), int(o_cfg["y"]), int(o_cfg["w"]), int(o_cfg["h"]))
	ProjectConfig.style_button(
		OptsBtn,
		o_cfg.get("label") or "Options Menu",
		{"r": int(o_cfg["bg_r"]), "g": int(o_cfg["bg_g"]), "b": int(o_cfg["bg_b"]), "a": 240},
		{"r": int(o_cfg["text_r"]), "g": int(o_cfg["text_g"]), "b": int(o_cfg["text_b"]), "a": 255},
	)
	OptsBtn.SetVisible(bool(o_cfg.get("visible", True)))
	OptsBtn.OnPress(ProjectConfig.OpenOptionsWindow)

	v_cfg = ui_ts["version_label"]
	VersionLabel = StartWindow.GetControl(0x10000002)
	if VersionLabel:
		ver_txt = (v_cfg.get("text") or "").strip() or f"{cfg.get('title', 'Chrome Tools Module')} v{cfg.get('version', '1.0.0')} // GemRB {GemRB.Version}"
		VersionLabel.SetText(ver_txt)
		VersionLabel.SetVisible(bool(v_cfg.get("visible", True)))

	NameEdit = StartWindow.GetControl(3)
	if NameEdit:
		NameEdit.SetText(Name)
		if not ts.get("allow_custom_name", True):
			NameEdit.SetVisible(False)
		else:
			NameEdit.Focus()

	music = eng.get("theme_music", "theme.mus")
	if music:
		GemRB.LoadMusicPL(music)


def NewGame():
	GemRB.LoadGame(None)
	GemRB.SetNextScript("SetupGame")
