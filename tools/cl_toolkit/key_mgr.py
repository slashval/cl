"""Infinity Engine chitin.key resource index & Module Palette explorer."""

import os
import struct
from glob import glob

from . import GAME_DIR, GUISCRIPTS_DIR, KEY_PATH, MUSIC_DIR, OVERRIDE_DIR, SOUNDS_DIR, SOURCE_DIR

FILE_EXT_MAPPING = {
    "2da": 0x3F4,
    "acm": 0xFFF,
    "are": 0x3F2,
    "bam": 0x3E8,
    "bcs": 0x3EF,
    "bs": 0x3E9,
    "bmp": 0x1,
    "chr": 0x3FA,
    "chu": 0x3EA,
    "cre": 0x3F1,
    "dlg": 0x3F3,
    "eff": 0x3F8,
    "fnt": 0x400,
    "gam": 0x3F5,
    "glsl": 0x3F5,
    "gui": 0x402,
    "ids": 0x3F0,
    "ini": 0x802,
    "itm": 0x3ED,
    "mos": 0x3EC,
    "mus": 0xFFE,
    "mve": 0x2,
    "ogg": 0x7,
    "plt": 0x6,
    "pro": 0x3FD,
    "pvrz": 0x404,
    "png": 0x40B,
    "res": 0x3FE,
    "spl": 0x3EE,
    "sto": 0x3F6,
    "tis": 0x3EB,
    "toh": 0x407,
    "tot": 0x406,
    "vef": 0x3FC,
    "vvc": 0x3FB,
    "wav": 0x4,
    "wbm": 0x3FF,
    "wed": 0x3E9,
    "wfx": 0x5,
    "wmp": 0x3F7,
}

TYPE_ID_TO_EXT = {v: k for k, v in FILE_EXT_MAPPING.items()}
TYPE_ID_TO_EXT[0x3E9] = "wed"


def rebuild_key():
    """Scan game/override/ and rebuild game/chitin.key."""
    index = []
    skipped = []
    for file_path in sorted(glob(os.path.join(OVERRIDE_DIR, "*"))):
        if os.path.isdir(file_path):
            continue
        file_name = os.path.basename(file_path)
        stem, ext = os.path.splitext(file_name)
        if not ext:
            skipped.append((file_name, "missing extension"))
            continue
        if len(stem.encode("ascii", errors="replace")) > 8:
            skipped.append((file_name, "stem > 8 chars"))
            continue
        type_id = FILE_EXT_MAPPING.get(ext.lower()[1:])
        if type_id is None:
            skipped.append((file_name, f"unsupported ext {ext}"))
            continue
        index.append((stem, type_id, file_name))

    with open(KEY_PATH, "wb") as f:
        f.write(b"KEY V1  ")
        f.write(struct.pack("<II", 0, len(index)))
        f.write(struct.pack("<II", 0, 24))
        for stem, type_id, _ in index:
            raw_name = stem.encode("ascii")
            f.write(raw_name + b"\x00" * (8 - len(raw_name)))
            f.write(struct.pack("<HI", type_id, 0))
    return len(index), skipped


def list_key_resources(ext_filter=None):
    """Parse game/chitin.key and return a list of dicts describing indexed resources."""
    if not os.path.exists(KEY_PATH):
        return []
    with open(KEY_PATH, "rb") as f:
        sig, bif_cnt, res_cnt, bif_off, res_off = struct.unpack("<8sIIII", f.read(24))
        if sig != b"KEY V1  ":
            raise ValueError(f"Unsupported chitin.key signature: {sig!r}")
        f.seek(res_off)
        results = []
        override_files = {fn.lower(): fn for fn in os.listdir(OVERRIDE_DIR)}
        for _ in range(res_cnt):
            raw_name, type_id, loc = struct.unpack("<8sHI", f.read(14))
            resref = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")
            ext = TYPE_ID_TO_EXT.get(type_id, f"0x{type_id:x}")
            if ext_filter and ext.lower() != ext_filter.lower().lstrip("."):
                continue
            fname = override_files.get(f"{resref}.{ext}".lower(), f"{resref}.{ext}")
            results.append(
                {
                    "resref": resref,
                    "type_id": type_id,
                    "ext": ext,
                    "file": fname,
                    "exists": f"{resref}.{ext}".lower() in override_files,
                }
            )
    return results


def show_aurora_palette():
    """Return a categorized summary of module resources."""
    override_files = sorted(
        f for f in os.listdir(OVERRIDE_DIR) if not os.path.isdir(os.path.join(OVERRIDE_DIR, f))
    )
    source_files = sorted(os.listdir(SOURCE_DIR)) if os.path.isdir(SOURCE_DIR) else []
    gui_scripts = sorted(f for f in os.listdir(GUISCRIPTS_DIR) if f.endswith(".py")) if os.path.isdir(GUISCRIPTS_DIR) else []
    music = sorted(os.listdir(MUSIC_DIR)) if os.path.isdir(MUSIC_DIR) else []
    sounds = sorted(os.listdir(SOUNDS_DIR)) if os.path.isdir(SOUNDS_DIR) else []

    by_ext = {}
    for fn in override_files:
        _, ext = os.path.splitext(fn)
        by_ext.setdefault(ext.lower().lstrip("."), []).append(fn)

    palette = {
        "Areas & Worldmap": by_ext.get("are", []) + by_ext.get("wed", []) + by_ext.get("wmp", []),
        "Conversations (DLG & .D)": by_ext.get("dlg", []) + [f"source/{f}" for f in source_files if f.endswith(".d")],
        "Scripts (BCS, BAF, GUIScripts)": by_ext.get("bcs", [])
        + [f"source/{f}" for f in source_files if f.endswith(".baf")]
        + [f"GUIScripts/demo/{f}" for f in gui_scripts],
        "Creatures (CRE)": by_ext.get("cre", []),
        "Items (ITM)": by_ext.get("itm", []),
        "Spells (SPL)": by_ext.get("spl", []),
        "Stores (STO)": by_ext.get("sto", []),
        "Textures & Graphics (PNG/BMP/TIS/MOS/BAM)": (
            by_ext.get("tis", [])
            + by_ext.get("mos", [])
            + by_ext.get("bam", [])
            + [f for f in by_ext.get("png", []) if not f.startswith("cursor")]
            + by_ext.get("bmp", [])
        ),
        "Rules & Tables (2DA/IDS/INI/CHU)": by_ext.get("2da", []) + by_ext.get("ids", []) + by_ext.get("ini", []) + by_ext.get("chu", []),
        "Audio & Music": by_ext.get("ogg", []) + [f"music/{f}" for f in music] + [f"sounds/{f}" for f in sounds],
    }
    return palette
