# GUIWORLD.py — Modular GemRB dialog event dispatcher (Classic or Cinematic via ScenePlate).

import GemRB
import CommonWindow
import Container
import GameCheck
import GUICommon
import GUICommonWindows
import ScenePlate
from GUIDefines import *

ContinueWindow = None


def OpenDialogButton(id):
	window = GemRB.LoadWindow(id, GUICommon.GetWindowPack())
	window.SetFlags(IE_GUI_VIEW_IGNORE_EVENTS, OP_OR)

	MsgWin = GemRB.GetView("MSGWIN")
	if MsgWin:
		frame = MsgWin.GetFrame()
		offset = window.GetFrame()["h"] if GameCheck.IsGemRBDemo() else 0
		window.SetPos(frame["x"], frame["y"] + frame["h"] - offset)

	win = GemRB.GetView("OPTWIN")
	if win:
		win.Focus()
	win = GemRB.GetView("PORTWIN")
	if win:
		win.Focus()
	return window


def DialogStarted():
	global ContinueWindow

	GUICommonWindows.CloseTopWindow()
	Container.CloseContainerWindow()

	if ScenePlate.IsCinematicEnabled():
		ScenePlate.OnDialogStarted()
		return

	CommonWindow.SetGameGUIHidden(False)
	GemRB.GameSetScreenFlags(GS_DIALOG, OP_OR)
	ContinueWindow = OpenDialogButton(9)


def DialogEnded():
	global ContinueWindow

	ScenePlate.OnDialogEnded()
	if not ContinueWindow:
		return

	ContinueWindow.GetControl(0).SetHotKey(None, 0, True)
	ContinueWindow.Close()
	ContinueWindow = None


def CloseContinueWindow():
	GemRB.SetVar("DialogChoose", GemRB.GetVar("DialogOption"))


def NextDialogState():
	if ScenePlate.IsCinematicEnabled():
		ScenePlate.UpdateDialogState()
		return

	if not ContinueWindow:
		return
	ContinueWindow.GetControl(0).SetVisible(False)
	ContinueWindow.GetControl(0).SetDisabled(True)
	msg = GemRB.GetView("MSGWIN")
	if msg:
		msg.Focus()


def OpenEndMessageWindow():
	if ScenePlate.IsCinematicEnabled():
		ScenePlate.ShowContinue(is_end=True)
		return

	if not ContinueWindow:
		return
	Button = ContinueWindow.GetControl(0)
	Button.SetVisible(True)
	Button.SetDisabled(False)
	EndDLGStrref = 67 if GameCheck.IsGemRBDemo() else 9371
	Button.SetText(EndDLGStrref)
	Button.OnPress(CloseContinueWindow)
	Button.SetFlags(IE_GUI_BUTTON_NO_TOOLTIP, OP_OR)
	Button.MakeDefault(True)


def OpenContinueMessageWindow():
	if ScenePlate.IsCinematicEnabled():
		ScenePlate.ShowContinue(is_end=False)
		return

	if not ContinueWindow:
		return
	Button = ContinueWindow.GetControl(0)
	Button.SetVisible(True)
	Button.SetDisabled(False)
	ContinueWindow.Focus()
	ContinueStrref = 66 if GameCheck.IsGemRBDemo() else 9372
	Button.SetText(ContinueStrref)
	Button.OnPress(CloseContinueWindow)
	Button.SetFlags(IE_GUI_BUTTON_NO_TOOLTIP, OP_OR)
	Button.MakeDefault(True)


def DeathWindow():
	GemRB.EndCutSceneMode()
	GemRB.ExecuteString("SetCursorState(0)")
	CommonWindow.SetGameGUIHidden(True)
	GemRB.SetTimedEvent(DeathWindowEnd, 10)


def DeathWindowEnd():
	GemRB.SetNextScript("Start")
