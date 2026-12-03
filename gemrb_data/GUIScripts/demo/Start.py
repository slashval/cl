# Modular Title Screen & Options Entrypoint driven by project_config.json

import os
import GemRB
from GUIDefines import *
import ProjectConfig
from UIControls import Btn, Lbl, build_buttons_from_array, build_labels_from_array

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
	sub_txt = (ui_ts["subtitle_banner"].get("text") or "").strip() or f"{cfg.get('title', 'Module')} — {cfg.get('subtitle', '')}"
	ver_txt = (ui_ts["version_label"].get("text") or "").strip() or f"{cfg.get('title', 'Chrome Tools Module')} v{cfg.get('version', '1.0.0')} // GemRB {GemRB.Version}"

	title_buttons = [
		{
			"key": "NewGame",
			"config_key": "new_game_btn",
			"id": 0,
			"existing": True,
			"default_label": ts.get("new_game_label") or "New Game",
			"on_press": NewGamePress,
		},
		{
			"key": "Quit",
			"config_key": "quit_btn",
			"id": 1,
			"existing": True,
			"default_label": "Quit",
			"on_press": lambda: GemRB.Quit(),
			"escape": True,
		},
		{
			"key": "Guide",
			"config_key": "guide_btn",
			"id": 31,
			"default_label": "Tutorial Guide",
			"on_press": ProjectConfig.OpenGuideWindow,
		},
		{
			"key": "Options",
			"config_key": "options_btn",
			"id": 32,
			"default_label": "Options Menu",
			"on_press": ProjectConfig.OpenOptionsWindow,
		},
	]
	title_labels = [
		{
			"key": "SubtitleBanner",
			"config_key": "subtitle_banner",
			"id": 30,
			"font": "NORMAL",
			"align": IE_FONT_ALIGN_CENTER | IE_FONT_SINGLE_LINE,
			"text": sub_txt,
		},
		{
			"key": "VersionLabel",
			"config_key": "version_label",
			"id": 0x10000002,
			"existing": True,
			"text": ver_txt,
		},
	]
	build_buttons_from_array(StartWindow, ui_ts, title_buttons, registry=Btn)
	build_labels_from_array(StartWindow, ui_ts, title_labels, registry=Lbl)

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
