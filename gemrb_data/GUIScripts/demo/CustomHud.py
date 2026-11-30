"""Custom GUIScript window/module."""

import GemRB
from GUIDefines import *

CustomWindow = None


def OnLoad():
	OpenCustomhudWindow()


def CloseCustomhudWindow():
	global CustomWindow
	if CustomWindow:
		CustomWindow.Close()
		CustomWindow = None


def OpenCustomhudWindow():
	global CustomWindow
	if CustomWindow:
		CloseCustomhudWindow()
		return
	CustomWindow = GemRB.CreateView(70, 255, {"x": 160, "y": 80, "w": 480, "h": 220})
	CustomWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
	CustomWindow.SetBackground({"r": 16, "g": 22, "b": 32, "a": 240})
	Label = CustomWindow.CreateLabel(1, 20, 20, 440, 28, "NORMAL", "[CustomHud] Custom GUI Module", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
	Label.SetColor({"r": 255, "g": 220, "b": 130, "a": 255})
	CloseBtn = CustomWindow.CreateButton(2, 160, 170, 160, 28)
	CloseBtn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_NORMAL, OP_SET)
	CloseBtn.SetBackground({"r": 55, "g": 32, "b": 38, "a": 240})
	CloseBtn.SetColor({"r": 255, "g": 220, "b": 220, "a": 255}, 0)
	CloseBtn.SetText("Close (ESC)")
	CloseBtn.OnPress(CloseCustomhudWindow)
	CloseBtn.MakeEscape()
