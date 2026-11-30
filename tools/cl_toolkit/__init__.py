"""Core path constants and editor helpers for the Supernatural: Chrome Lamented CLI Toolset."""

import os
import shutil
import subprocess

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME_DIR = os.path.join(ROOT_DIR, "game")
OVERRIDE_DIR = os.path.join(GAME_DIR, "override")
SOURCE_DIR = os.path.join(OVERRIDE_DIR, "source")
WORK_GFX_DIR = os.path.join(OVERRIDE_DIR, "work_gfx")
MUSIC_DIR = os.path.join(GAME_DIR, "music")
SOUNDS_DIR = os.path.join(GAME_DIR, "sounds")
GUISCRIPTS_DIR = os.path.join(ROOT_DIR, "gemrb_data", "GUIScripts", "demo")
SHARED_GUISCRIPTS_DIR = os.path.join(ROOT_DIR, "gemrb_data", "GUIScripts")
TLK_PATH = os.path.join(GAME_DIR, "dialog.tlk")
KEY_PATH = os.path.join(GAME_DIR, "chitin.key")


def resolve_override_file(name, exts=None):
    """Case-insensitively find a file in game/override/ (optionally matching one of exts)."""
    if os.path.isabs(name) and os.path.exists(name):
        return name
    if os.path.exists(name):
        return os.path.abspath(name)

    target_lower = name.lower()
    candidates = sorted(os.listdir(OVERRIDE_DIR)) if os.path.isdir(OVERRIDE_DIR) else []

    for fname in candidates:
        full = os.path.join(OVERRIDE_DIR, fname)
        if os.path.isdir(full):
            continue
        if fname.lower() == target_lower:
            return full

    if exts:
        for ext in exts:
            ext_clean = ext.lower().lstrip(".")
            want = f"{target_lower}.{ext_clean}"
            for fname in candidates:
                full = os.path.join(OVERRIDE_DIR, fname)
                if not os.path.isdir(full) and fname.lower() == want:
                    return full
    return None


def resolve_editor(preferred=None):
    """Pick a terminal text editor from explicit arg, $VISUAL, $EDITOR, or installed binaries."""
    candidates = [
        preferred,
        os.environ.get("VISUAL"),
        os.environ.get("EDITOR"),
        "nano",
        "editor",
        "vim",
        "vi",
    ]
    for cmd in candidates:
        if not cmd:
            continue
        found = shutil.which(cmd)
        if found:
            return found
    return None


def open_in_editor(filepath, editor=None):
    """Launch the user's text editor on filepath; return True if exit code == 0."""
    ed = resolve_editor(editor)
    if not ed:
        raise RuntimeError("No terminal editor found (set $EDITOR or pass --editor).")
    res = subprocess.run([ed, filepath])
    return res.returncode == 0
