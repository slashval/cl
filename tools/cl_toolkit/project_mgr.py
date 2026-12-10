"""Modular Project Manager (.clproj), Blank Template Generator, Validator & Global Search."""

import json
import os
import re
import shutil
import struct
from glob import glob
from PIL import Image, ImageDraw, ImageFont

from . import (
    GAME_DIR,
    GUISCRIPTS_DIR,
    KEY_PATH,
    OVERRIDE_DIR,
    ROOT_DIR,
    SOURCE_DIR,
    TLK_PATH,
    resolve_override_file,
)
from .key_mgr import FILE_EXT_MAPPING, rebuild_key
from .tlk_mgr import get_string, read_tlk

PROJECTS_DIR = os.path.join(ROOT_DIR, "projects")
ENGINE_BASE_DIR = os.path.join(PROJECTS_DIR, "_engine_base")
ACTIVE_PROJ_FILE = os.path.join(PROJECTS_DIR, ".active_project")
GEMRB_CFG_PATH = os.path.join(ROOT_DIR, "GemRB.cfg")
PROJECT_CFG_OVERRIDE = os.path.join(OVERRIDE_DIR, "project_config.json")


def _load_font(size):
    fp = os.path.join(OVERRIDE_DIR, "Lato-Bold.ttf")
    if os.path.exists(fp):
        try:
            return ImageFont.truetype(fp, size)
        except OSError:
            pass
    return ImageFont.load_default()


def _img_to_pal_bytes(img):
    pal_img = img.convert("RGB").convert("P", palette=Image.Palette.ADAPTIVE, colors=256)
    raw = pal_img.getpalette() or []
    raw = raw + [0] * (768 - len(raw))
    bgra = bytearray(1024)
    for i in range(256):
        r, g, b = raw[i * 3 : i * 3 + 3]
        bgra[i * 4 : i * 4 + 4] = bytes((b, g, r, 0xFF))
    return bytes(bgra), pal_img.tobytes()


def _make_blank_are_bytes(wed_resref, area_script="", name_title="Blank Area", world_w=1280, world_h=960):
    """Build a valid binary AREAV1.0 (284-byte header + 1 default entrance + 1 song entry)."""
    buf = bytearray(284)
    buf[0:8] = b"AREAV1.0"
    wed_b = wed_resref.upper().encode("ascii", errors="ignore")[:8]
    buf[0x08 : 0x08 + len(wed_b)] = wed_b
    struct.pack_into("<I", buf, 0x14, 7)  # area flags: Outdoor + City + DayNight
    scr_b = (area_script or "").upper().encode("ascii", errors="ignore")[:8]
    buf[0x94 : 0x94 + len(scr_b)] = scr_b

    # Put sections tightly after header
    off = 284
    # 0 actors, 0 regions, 0 spawns
    struct.pack_into("<IH", buf, 0x54, off, 0)
    struct.pack_into("<HI", buf, 0x5A, 0, off)
    struct.pack_into("<II", buf, 0x60, off, 0)

    # 1 default entrance ("START_ENTRANCE")
    ent_off = off
    ent = bytearray(104)
    ent[0:14] = b"START_ENTRANCE"
    struct.pack_into("<HHH", ent, 0x20, world_w // 2, world_h // 2, 0)
    struct.pack_into("<II", buf, 0x68, ent_off, 1)
    off += len(ent)

    # Empty sections (containers, items, vertices, ambients, variables, explored, doors, anims, tiles, rest, notes, traps)
    struct.pack_into("<IH", buf, 0x70, off, 0)
    struct.pack_into("<HI", buf, 0x76, 0, off)
    struct.pack_into("<IH", buf, 0x7C, off, 0)
    struct.pack_into("<HI", buf, 0x82, 0, off)
    struct.pack_into("<II", buf, 0x88, off, 0)
    struct.pack_into("<II", buf, 0x9C, 0, off)  # ExploredSize=0
    struct.pack_into("<II", buf, 0xA4, 0, off)  # Doors
    struct.pack_into("<II", buf, 0xAC, 0, off)  # Anims
    struct.pack_into("<II", buf, 0xB4, 0, off)  # Tiles
    # Songs record (144 bytes)
    song_off = off
    song = bytearray(144)
    struct.pack_into("<I", song, 0x00, 1)
    struct.pack_into("<I", song, 0x04, 1)
    struct.pack_into("<I", buf, 0xBC, song_off)
    off += len(song)

    # Rest spawns (228 bytes)
    rest_off = off
    rest = bytearray(228)
    struct.pack_into("<I", buf, 0xC0, rest_off)
    off += len(rest)

    struct.pack_into("<II", buf, 0xC4, off, 0)  # Notes
    struct.pack_into("<II", buf, 0xCC, off, 0)  # Traps

    return bytes(buf) + bytes(ent) + bytes(song) + bytes(rest)


def _make_blank_wed_bytes(tis_resref, cols, rows):
    """Build a valid WED V1.3 matching an area tileset grid of cols x rows 64x64 tiles."""
    # WED header (32B) + 5 overlays (24B each = 120B) + secondary header (20B) + tilemap (10B * N) + door (0) + poly (0) + index lookup
    tile_cnt = cols * rows
    ovl_off = 32
    sec_off = ovl_off + 5 * 24  # 152
    tm_off = sec_off + 20       # 172
    idx_off = tm_off + tile_cnt * 10
    wall_poly_off = idx_off + tile_cnt * 2
    wall_grp_off = wall_poly_off

    hdr = struct.pack("<4s4sIIIIII", b"WED ", b"V1.3", 5, 0, ovl_off, sec_off, wall_grp_off, 0)
    overlays = bytearray()
    tis_b = tis_resref.upper().encode("ascii", errors="ignore")[:8]
    # Overlay 0 carries main tileset: cols(H), rows(H), resref(8s), uniq(H), move(H), tilemap_off(I), til_off(I)
    ov0 = bytearray(24)
    struct.pack_into("<HH", ov0, 0, cols, rows)
    ov0[4 : 4 + len(tis_b)] = tis_b
    struct.pack_into("<HHII", ov0, 12, tile_cnt, 0, tm_off, idx_off)
    overlays.extend(ov0)
    for _ in range(4):
        empty_ov = bytearray(24)
        struct.pack_into("<II", empty_ov, 16, tm_off, idx_off)
        overlays.extend(empty_ov)

    sec = struct.pack("<IIIII", 0, wall_poly_off, wall_poly_off, wall_poly_off, wall_poly_off)

    tilemap = bytearray()
    tile_lookup = bytearray()
    for idx in range(tile_cnt):
        tilemap.extend(struct.pack("<HHhBBH", idx, 1, -1, 0, 0, 0))
        tile_lookup.extend(struct.pack("<H", idx))

    return hdr + bytes(overlays) + sec + bytes(tilemap) + bytes(tile_lookup)


def generate_blank_area(
    area_resref,
    cols=20,
    rows=15,
    title="Blank Area",
    area_script="",
    theme="grid",
    dest_dir=None,
    update_start_tables=False,
):
    """
    Dynamically generate a complete blank playable Infinity Engine area using standard
    Chrome Tools registered extensions (.png, .tis, .mos, .wed, .are, SR.BMP, LM.BMP, HT.BMP).
    """
    target_dir = dest_dir or OVERRIDE_DIR
    os.makedirs(target_dir, exist_ok=True)
    stem = os.path.splitext(os.path.basename(area_resref))[0].lower()
    if len(stem.encode("ascii")) > 8 or not stem:
        raise ValueError(f"Area ResRef '{area_resref}' must be 1..8 ASCII characters.")

    cols = max(8, int(cols))
    rows = max(6, int(rows))
    tile_sz = 64
    w, h = cols * tile_sz, rows * tile_sz

    bg_themes = {
        "grid": ((20, 24, 32), (34, 42, 56), (95, 175, 225)),
        "courtyard": ((28, 34, 30), (44, 56, 48), (110, 200, 145)),
        "dungeon": ((24, 22, 30), (46, 40, 56), (170, 140, 220)),
        "urban": ((22, 26, 30), (40, 46, 52), (225, 190, 95)),
    }
    bg_col, line_col, accent_col = bg_themes.get(theme, bg_themes["grid"])

    img = Image.new("RGB", (w, h), bg_col)
    d = ImageDraw.Draw(img)
    f_lbl = _load_font(11)
    f_hdr = _load_font(16)

    for c in range(cols):
        x = c * tile_sz
        d.line([(x, 0), (x, h)], fill=line_col, width=1)
    for r in range(rows):
        y = r * tile_sz
        d.line([(0, y), (w, y)], fill=line_col, width=1)
    for r in range(rows):
        for c in range(cols):
            if (r + c) % 2 == 0:
                d.text((c * tile_sz + 4, r * tile_sz + 4), f"{c},{r}", fill=(65, 78, 96), font=f_lbl)

    d.rectangle([16, 16, w - 17, h - 17], outline=accent_col, width=2)
    d.rectangle([20, 20, min(w - 22, 680), 54], fill=(14, 18, 24), outline=accent_col, width=1)
    d.text((30, 29), f"{stem.upper()}  //  {title}  ({cols}x{rows} tiles = {w}x{h} px)", fill=(220, 240, 255), font=f_hdr)

    # Pull extensions dynamically from registered FILE_EXT_MAPPING
    ext_png = "png" if "png" in FILE_EXT_MAPPING else "bmp"
    ext_tis = "tis" if "tis" in FILE_EXT_MAPPING else "tis"
    ext_mos = "mos" if "mos" in FILE_EXT_MAPPING else "mos"
    ext_wed = "wed" if "wed" in FILE_EXT_MAPPING else "wed"
    ext_are = "are" if "are" in FILE_EXT_MAPPING else "are"
    ext_bmp = "bmp" if "bmp" in FILE_EXT_MAPPING else "bmp"

    png_path = os.path.join(target_dir, f"{stem}.{ext_png}")
    img.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(png_path)

    # .tis
    tis_path = os.path.join(target_dir, f"{stem}.{ext_tis}")
    with open(tis_path, "wb") as f:
        f.write(struct.pack("<4s4sIIII", b"TIS ", b"V1  ", cols * rows, 5120, 24, tile_sz))
        for r in range(rows):
            for c in range(cols):
                tile = img.crop((c * tile_sz, r * tile_sz, (c + 1) * tile_sz, (r + 1) * tile_sz))
                bgra, idx_b = _img_to_pal_bytes(tile)
                f.write(bgra)
                f.write(idx_b)

    # .mos minimap (150x108)
    mw, mh = 150, 108
    mcols, mrows = 3, 2
    minimap = img.resize((mw, mh), Image.Resampling.BILINEAR)
    pals, blks, offs = [], [], []
    cur = 0
    for r in range(mrows):
        bh = mh % 64 if r == mrows - 1 and mh % 64 != 0 else 64
        for c in range(mcols):
            bw = mw % 64 if c == mcols - 1 and mw % 64 != 0 else 64
            bgra, idx_b = _img_to_pal_bytes(minimap.crop((c * 64, r * 64, c * 64 + bw, r * 64 + bh)))
            pals.append(bgra)
            offs.append(cur)
            blks.append(idx_b)
            cur += len(idx_b)
    mos_path = os.path.join(target_dir, f"{stem}.{ext_mos}")
    with open(mos_path, "wb") as f:
        f.write(struct.pack("<4s4sHHHHII", b"MOS ", b"V1  ", mw, mh, mcols, mrows, 64, 24))
        for pb in pals:
            f.write(pb)
        for o in offs:
            f.write(struct.pack("<I", o))
        for bb in blks:
            f.write(bb)

    # SR/LM/HT bitmaps (each walkmesh tile is 16x12 search squares -> w/16 x h/12)
    sr_w, sr_h = w // 16, h // 12
    sr = Image.new("P", (sr_w, sr_h), 1)
    pal_sr = [0] * 768
    pal_sr[0:3] = [40, 40, 40]
    pal_sr[3:6] = [80, 190, 120]
    sr.putpalette(pal_sr)
    sr_px = sr.load()
    for y in range(sr_h):
        for x in range(sr_w):
            if x < 2 or x >= sr_w - 2 or y < 2 or y >= sr_h - 2:
                sr_px[x, y] = 0
    sr.save(os.path.join(target_dir, f"{stem.upper()}SR.{ext_bmp.upper()}"))

    lm = Image.new("P", (sr_w, sr_h), 0)
    pal_lm = [235, 235, 240] + [180, 180, 195] * 255
    lm.putpalette(pal_lm[:768])
    lm.save(os.path.join(target_dir, f"{stem.upper()}LM.{ext_bmp.upper()}"))

    ht = Image.new("P", (sr_w, sr_h), 0)
    pal_ht = [128, 128, 128] * 256
    ht.putpalette(pal_ht[:768])
    ht.save(os.path.join(target_dir, f"{stem.upper()}HT.{ext_bmp.upper()}"))

    # .wed & .are
    wed_path = os.path.join(target_dir, f"{stem.upper()}.{ext_wed.upper()}")
    with open(wed_path, "wb") as f:
        f.write(_make_blank_wed_bytes(stem, cols, rows))

    are_path = os.path.join(target_dir, f"{stem}.{ext_are}")
    with open(are_path, "wb") as f:
        f.write(_make_blank_are_bytes(stem, area_script=area_script, name_title=title, world_w=w, world_h=h))

    if update_start_tables:
        _write_area_startup_tables(target_dir, stem, w // 2, h // 2)

    if os.path.abspath(target_dir) == os.path.abspath(OVERRIDE_DIR):
        rebuild_key()

    return {
        "resref": stem.upper(),
        "are": are_path,
        "wed": wed_path,
        "tis": tis_path,
        "mos": mos_path,
        "png": png_path,
        "world_w": w,
        "world_h": h,
    }


def _write_area_startup_tables(override_dir, start_area, start_x, start_y):
    with open(os.path.join(override_dir, "startare.2da"), "w", encoding="ascii") as f:
        f.write(
            "2DA V1.0\nBADVAL\n"
            "                        VALUE\n"
            f"START_AREA              {start_area.upper()}\n"
            "START_XPOS              0\n"
            "START_YPOS              0\n"
        )
    with open(os.path.join(override_dir, "startpos.2da"), "w", encoding="ascii") as f:
        x0, y0 = int(start_x), int(start_y)
        f.write(
            "2DA V1.0\n0\n"
            "                    1         2         3         4         5         6\n"
            f"START_XPOS          {x0:<10d}{x0+60:<10d}{x0-40:<10d}{x0+80:<10d}{x0:<10d}{x0+40:<10d}\n"
            f"START_YPOS          {y0:<10d}{y0+15:<10d}{y0+40:<10d}{y0+40:<10d}{y0+70:<10d}{y0+70:<10d}\n"
        )
    with open(os.path.join(override_dir, "mastarea.2da"), "w", encoding="ascii") as f:
        ares = sorted(
            os.path.splitext(fn)[0].upper()
            for fn in os.listdir(override_dir)
            if fn.lower().endswith(".are")
        )
        lines = ["2DA V1.0", "0", "           LABEL"]
        for ar in ares:
            lines.append(f"{ar:<11s}value")
        f.write("\n".join(lines) + "\n")


def update_worldmap_start_area(wmp_path, start_area, caption_ref=0):
    """Ensure entry 0 of worldmap.wmp points to start_area so GemRB always finds the start module."""
    if not os.path.exists(wmp_path):
        return
    with open(wmp_path, "rb") as f:
        buf = bytearray(f.read())
    if buf[:8] != b"WMAPV1.0":
        return
    wmoff = struct.unpack("<I", buf[12:16])[0]
    acnt, aoff = struct.unpack("<II", buf[wmoff + 32 : wmoff + 40])
    if acnt >= 1 and aoff + 240 <= len(buf):
        raw_ar = start_area.upper().encode("ascii", errors="ignore")[:8]
        buf[aoff : aoff + 8] = raw_ar + b"\x00" * (8 - len(raw_ar))
        buf[aoff + 8 : aoff + 16] = raw_ar + b"\x00" * (8 - len(raw_ar))
    with open(wmp_path, "wb") as f:
        f.write(buf)


def generate_ui_plate(path, title, subtitle, w=800, h=600, accent=(100, 185, 240)):
    """Create a clean wireframe dev/placeholder PNG plate using requested dimensions & title."""
    img = Image.new("RGB", (w, h), (18, 22, 30))
    d = ImageDraw.Draw(img)
    for x in range(0, w, 40):
        d.line([(x, 0), (x, h)], fill=(28, 34, 46), width=1)
    for y in range(0, h, 40):
        d.line([(0, y), (w, y)], fill=(28, 34, 46), width=1)
    d.rectangle([8, 8, w - 9, h - 9], outline=accent, width=2)
    f_t = _load_font(18 if w >= 500 else 14)
    f_s = _load_font(12)
    d.text((24, 24), title, fill=(215, 240, 255), font=f_t)
    if subtitle:
        d.text((24, 52), subtitle, fill=(220, 200, 130), font=f_s)
    img.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(path)


def default_project_manifest(proj_id, title, subtitle="", author="", start_area="AR0001", w=800, h=600):
    return {
        "schema_version": 1,
        "id": proj_id,
        "title": title,
        "subtitle": subtitle or "Modular Infinity Engine Module",
        "author": author or "Game Developer",
        "version": "1.0.0",
        "engine": {
            "width": int(w),
            "height": int(h),
            "fullscreen": False,
            "skip_title": False,
            "theme_music": "theme.mus",
            "start_area": start_area.upper(),
            "start_x": 640,
            "start_y": 480,
        },
        "title_screen": {
            "background": "startwin",
            "new_game_label": "New Game",
            "allow_custom_name": True,
            "default_name": "Adventurer",
            "guide_title": f"{title} — Module Guide",
            "guide_text": f"Welcome to {title}.\nUse WORLD VIEW to explore areas and open DIALOG VIEW to test scenes.",
        },
        "options_defaults": {
            "difficulty": 2,
            "subtitles": True,
            "mouse_scroll": 36,
            "tooltip_delay": 500,
            "brightness": 20,
            "contrast": 1,
            "audio_enabled": True,
        },
        "party": [
            {"slot": 1, "cre": "protagon", "name": "Adventurer", "sound": "male001", "str": 14, "portrait": "portr1L"},
        ],
        "variables": [
            {"name": "HEALTH", "label": "Health", "initial": 100, "min": 0, "max": 100},
            {"name": "PROGRESS", "label": "Progress", "initial": 0, "min": 0, "max": 100},
        ],
        "world_view": {
            "banner": f"{title} // WORLD VIEW ({start_area.upper()})",
            "hud_plate": "purple",
            "primary_portrait": "portr1L",
            "gauges": ["HEALTH", "PROGRESS"],
            "action_label": "Dialog View",
        },
        "dialog_view": {
            "dialog_mode": "classic",
            "title": f"{title} — DIALOG VIEW",
            "scene_plate": "dlgscene",
            "window": {
                "center_on_screen": True,
                "x": 20,
                "y": 36,
                "w": 760,
                "h": 528,
                "bg_r": 12,
                "bg_g": 16,
                "bg_b": 22,
                "bg_a": 244,
                "speaker_r": 255,
                "speaker_g": 220,
                "speaker_b": 120,
                "text_r": 232,
                "text_g": 238,
                "text_b": 246,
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


def list_projects():
    os.makedirs(PROJECTS_DIR, exist_ok=True)
    items = []
    active = get_active_project_path()
    for fn in sorted(os.listdir(PROJECTS_DIR)):
        if fn.endswith(".clproj"):
            p = os.path.join(PROJECTS_DIR, fn)
            try:
                with open(p, "r", encoding="utf-8") as f:
                    meta = json.load(f)
                items.append({
                    "id": meta.get("id", os.path.splitext(fn)[0]),
                    "title": meta.get("title", fn),
                    "subtitle": meta.get("subtitle", ""),
                    "path": p,
                    "active": os.path.abspath(p) == os.path.abspath(active or ""),
                })
            except Exception:
                pass
    return items


def _resolve_project_ref(raw_ref):
    """Resolve a relative, local-absolute, or cross-machine project path to an existing .clproj file."""
    ref = (raw_ref or "").strip()
    if not ref:
        return None
    if os.path.isabs(ref):
        if os.path.exists(ref):
            return os.path.abspath(ref)
        # Recover gracefully if .active_project holds an absolute path from another laptop
        alt = os.path.join(PROJECTS_DIR, os.path.basename(ref))
        if os.path.exists(alt):
            return os.path.abspath(alt)
        return None
    joined = os.path.abspath(os.path.join(ROOT_DIR, ref))
    if os.path.exists(joined):
        return joined
    alt = os.path.join(PROJECTS_DIR, os.path.basename(ref))
    return os.path.abspath(alt) if os.path.exists(alt) else None


def _write_active_project(proj_path):
    """Persist active project path relative to ROOT_DIR so it stays portable across machines."""
    os.makedirs(PROJECTS_DIR, exist_ok=True)
    rel = os.path.relpath(os.path.abspath(proj_path), ROOT_DIR)
    with open(ACTIVE_PROJ_FILE, "w", encoding="utf-8") as f:
        f.write(rel + "\n")


def _copy_case_clean(src, dst_dir, fn):
    """Copy src into dst_dir/fn after removing any case-variant duplicate filename."""
    fn_low = fn.lower()
    if os.path.isdir(dst_dir):
        for existing in os.listdir(dst_dir):
            if existing.lower() == fn_low and existing != fn:
                ep = os.path.join(dst_dir, existing)
                if os.path.isfile(ep):
                    os.remove(ep)
    shutil.copy2(src, os.path.join(dst_dir, fn))


def get_active_project_path():
    if os.path.exists(ACTIVE_PROJ_FILE):
        with open(ACTIVE_PROJ_FILE, "r", encoding="utf-8") as f:
            raw = f.read().strip()
        resolved = _resolve_project_ref(raw)
        if resolved:
            return resolved
    # Infer active project from currently staged runtime override/project_config.json if present
    if os.path.exists(PROJECT_CFG_OVERRIDE):
        try:
            with open(PROJECT_CFG_OVERRIDE, "r", encoding="utf-8") as f:
                pid = (json.load(f).get("id") or "").strip()
            if pid:
                cand = os.path.join(PROJECTS_DIR, f"{pid}.clproj")
                if os.path.exists(cand):
                    return os.path.abspath(cand)
        except Exception:
            pass
    default = os.path.join(PROJECTS_DIR, "myfirstgame.clproj")
    if os.path.exists(default):
        return default
    scl = os.path.join(PROJECTS_DIR, "scl.clproj")
    return scl if os.path.exists(scl) else None


def load_project(proj_path=None):
    p = proj_path or get_active_project_path()
    if not p or not os.path.exists(p):
        return default_project_manifest("default", "New Module"), None
    with open(p, "r", encoding="utf-8") as f:
        return json.load(f), p


def _file_sha1(path):
    import hashlib
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while True:
            chunk = f.read(65536)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def sync_runtime_back_to_project(proj_path=None):
    """Save current game/override & game/dialog.tlk changes back to projects/<id>/."""
    p = proj_path or get_active_project_path()
    if not p or not os.path.exists(p):
        return
    with open(p, "r", encoding="utf-8") as f:
        data = json.load(f)
    proj_id = data.get("id") or os.path.splitext(os.path.basename(p))[0]
    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")
    os.makedirs(proj_ovr, exist_ok=True)
    os.makedirs(os.path.join(proj_ovr, "source"), exist_ok=True)

    base_ovr = os.path.join(ENGINE_BASE_DIR, "override")
    base_hashes = {}
    if os.path.isdir(base_ovr):
        for fn in os.listdir(base_ovr):
            bp = os.path.join(base_ovr, fn)
            if os.path.isfile(bp):
                base_hashes[fn] = _file_sha1(bp)

    if os.path.isdir(OVERRIDE_DIR):
        runtime_files = set()
        for fn in os.listdir(OVERRIDE_DIR):
            src = os.path.join(OVERRIDE_DIR, fn)
            if fn in ("work_gfx", "project_config.json"):
                continue
            if fn == "source" and os.path.isdir(src):
                src_files = set()
                for sfn in os.listdir(src):
                    sp = os.path.join(src, sfn)
                    if os.path.isfile(sp):
                        src_files.add(sfn)
                        shutil.copy2(sp, os.path.join(proj_ovr, "source", sfn))
                proj_src = os.path.join(proj_ovr, "source")
                for existing in os.listdir(proj_src):
                    if existing not in src_files and os.path.isfile(os.path.join(proj_src, existing)):
                        os.remove(os.path.join(proj_src, existing))
                continue
            if os.path.isfile(src):
                runtime_files.add(fn)
                dst = os.path.join(proj_ovr, fn)
                if fn not in base_hashes or _file_sha1(src) != base_hashes[fn]:
                    shutil.copy2(src, dst)
                elif os.path.exists(dst):
                    os.remove(dst)

        for fn in os.listdir(proj_ovr):
            fp = os.path.join(proj_ovr, fn)
            if os.path.isfile(fp) and fn not in runtime_files:
                os.remove(fp)

    if os.path.exists(TLK_PATH):
        shutil.copy2(TLK_PATH, os.path.join(proj_dir, "dialog.tlk"))


def sync_if_active_project():
    """Flush runtime override/TLK changes back to whichever project is currently active."""
    p = get_active_project_path()
    if p and os.path.exists(p):
        sync_runtime_back_to_project(p)
        return p
    return None


def save_project(data, proj_path=None, sync_assets=True, activate=True, update_start_tables=True):
    p = proj_path or get_active_project_path()
    if not p:
        proj_id = data.get("id", "custom_mod")
        p = os.path.join(PROJECTS_DIR, f"{proj_id}.clproj")
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)

    if sync_assets and os.path.abspath(p) == os.path.abspath(get_active_project_path() or ""):
        sync_runtime_back_to_project(p)

    with open(PROJECT_CFG_OVERRIDE, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)
    update_gemrb_cfg(data)

    if activate:
        _write_active_project(p)
        eng = data.get("engine", {})
        if update_start_tables and eng.get("start_area"):
            _write_area_startup_tables(OVERRIDE_DIR, eng["start_area"], eng.get("start_x", 400), eng.get("start_y", 400))
        rebuild_key()
    return p


def _default_gemrb_cfg_lines():
    return [
        "# Supernatural: Chrome Lamented - GemRB Dev Configuration\n",
        "GameType = demo\n",
        "GameName = Supernatural: Chrome Lamented\n",
        "\n",
        "# Video\n",
        "Width = 800\n",
        "Height = 600\n",
        "Bpp = 32\n",
        "Fullscreen = 0\n",
        "TooltipDelay = 500\n",
        "\n",
        "# Audio\n",
        "AudioDriver = openal\n",
        "\n",
        "# Development shortcuts\n",
        "SkipIntroVideos = 1\n",
        "EnableCheatKeys = 1\n",
        "Logging = 1\n",
        "CaseSensitive = 1\n",
        "\n",
        "# Paths\n",
        f"GamePath = {GAME_DIR}\n",
        f"GemRBPath = {os.path.join(ROOT_DIR, 'gemrb_data')}\n",
        f"GUIScriptsPath = {os.path.join(ROOT_DIR, 'gemrb_data')}\n",
        f"PluginsPath = {os.path.join(ROOT_DIR, 'engine', 'build', 'gemrb', 'plugins')}\n",
        f"SavePath = {os.path.join(GAME_DIR, 'saves')}\n",
        f"CachePath = {os.path.join(GAME_DIR, 'cache')}\n",
        f"CustomFontPath = {OVERRIDE_DIR}\n",
    ]


def update_gemrb_cfg(data=None):
    """Create or update GemRB.cfg dynamically from ROOT_DIR and the active project manifest."""
    if data is None:
        data, _ = load_project()
    eng = data.get("engine", {})
    title = data.get("title", "Chrome Tools Module")
    width = int(eng.get("width", 800))
    height = int(eng.get("height", 600))
    fullscreen = 1 if eng.get("fullscreen", False) else 0
    skip_intro = 1 if eng.get("skip_title", False) else 0

    if os.path.exists(GEMRB_CFG_PATH):
        with open(GEMRB_CFG_PATH, "r", encoding="utf-8") as f:
            lines = f.readlines()
    else:
        lines = _default_gemrb_cfg_lines()

    replacements = {
        "GameName": title,
        "Width": str(width),
        "Height": str(height),
        "Fullscreen": str(fullscreen),
        "SkipIntroVideos": str(skip_intro),
        "GamePath": GAME_DIR,
        "GemRBPath": os.path.join(ROOT_DIR, "gemrb_data"),
        "GUIScriptsPath": os.path.join(ROOT_DIR, "gemrb_data"),
        "PluginsPath": os.path.join(ROOT_DIR, "engine", "build", "gemrb", "plugins"),
        "SavePath": os.path.join(GAME_DIR, "saves"),
        "CachePath": os.path.join(GAME_DIR, "cache"),
        "CustomFontPath": OVERRIDE_DIR,
    }
    out = []
    seen = set()
    for ln in lines:
        m = re.match(r"^\s*([A-Za-z0-9_]+)\s*=", ln)
        if m and m.group(1) in replacements:
            k = m.group(1)
            out.append(f"{k} = {replacements[k]}\n")
            seen.add(k)
        else:
            out.append(ln)
    for k, v in replacements.items():
        if k not in seen:
            out.append(f"{k} = {v}\n")
    with open(GEMRB_CFG_PATH, "w", encoding="utf-8") as f:
        f.writelines(out)


def ensure_runtime_ready():
    """Ensure local GemRB.cfg, runtime dirs, and baseline cursor/engine assets are present for this machine."""
    os.makedirs(os.path.join(GAME_DIR, "saves"), exist_ok=True)
    os.makedirs(os.path.join(GAME_DIR, "cache"), exist_ok=True)
    os.makedirs(OVERRIDE_DIR, exist_ok=True)

    # Restore any missing baseline files (e.g. cursors, gemrb.ini, core tables) without overwriting active edits
    base_ovr = os.path.join(ENGINE_BASE_DIR, "override")
    existing_lower = {fn.lower() for fn in os.listdir(OVERRIDE_DIR) if os.path.isfile(os.path.join(OVERRIDE_DIR, fn))}
    if os.path.isdir(base_ovr):
        for fn in os.listdir(base_ovr):
            sp = os.path.join(base_ovr, fn)
            if os.path.isfile(sp) and fn.lower() not in existing_lower:
                shutil.copy2(sp, os.path.join(OVERRIDE_DIR, fn))

    data, p = load_project()
    if p and os.path.exists(p) and not os.path.exists(ACTIVE_PROJ_FILE):
        _write_active_project(p)
    update_gemrb_cfg(data)
    return GEMRB_CFG_PATH


def activate_project(proj_path, save_previous=False):
    """Load a .clproj project into active game/override, game/dialog.tlk, GemRB.cfg, and chitin.key."""
    prev = get_active_project_path()
    if save_previous and prev and os.path.abspath(prev) != os.path.abspath(proj_path):
        sync_runtime_back_to_project(prev)

    data, p = load_project(proj_path)
    proj_id = data.get("id") or os.path.splitext(os.path.basename(p))[0]
    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")
    proj_tlk = os.path.join(proj_dir, "dialog.tlk")

    # Clean non-directory files + source/ in game/override/ so stale files from prior project don't linger
    if os.path.isdir(OVERRIDE_DIR):
        for fn in os.listdir(OVERRIDE_DIR):
            fp = os.path.join(OVERRIDE_DIR, fn)
            if os.path.isdir(fp):
                if fn in ("source", "work_gfx"):
                    shutil.rmtree(fp, ignore_errors=True)
            else:
                os.remove(fp)
    os.makedirs(SOURCE_DIR, exist_ok=True)

    # 1. Copy clean engine base
    base_ovr = os.path.join(ENGINE_BASE_DIR, "override")
    if os.path.isdir(base_ovr):
        for fn in os.listdir(base_ovr):
            src = os.path.join(base_ovr, fn)
            if os.path.isfile(src):
                _copy_case_clean(src, OVERRIDE_DIR, fn)
    base_tlk = os.path.join(ENGINE_BASE_DIR, "dialog.tlk")
    if os.path.exists(base_tlk):
        shutil.copy2(base_tlk, TLK_PATH)

    # 2. Overlay project override files and dialog.tlk
    if os.path.isdir(proj_ovr):
        for fn in os.listdir(proj_ovr):
            src = os.path.join(proj_ovr, fn)
            if fn == "source" and os.path.isdir(src):
                for sfn in os.listdir(src):
                    sp = os.path.join(src, sfn)
                    if os.path.isfile(sp):
                        _copy_case_clean(sp, SOURCE_DIR, sfn)
            elif os.path.isfile(src):
                _copy_case_clean(src, OVERRIDE_DIR, fn)
    if os.path.exists(proj_tlk):
        shutil.copy2(proj_tlk, TLK_PATH)

    # 3. Write project_config.json, update GemRB.cfg, startup tables, worldmap, chitin.key
    with open(PROJECT_CFG_OVERRIDE, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)
    eng = data.get("engine", {})
    if eng.get("start_area"):
        _write_area_startup_tables(OVERRIDE_DIR, eng["start_area"], eng.get("start_x", 400), eng.get("start_y", 400))
        update_worldmap_start_area(os.path.join(OVERRIDE_DIR, "worldmap.wmp"), eng["start_area"])
    update_gemrb_cfg(data)

    _write_active_project(p)

    key_cnt, _ = rebuild_key()
    return {"project": data, "path": p, "key_count": key_cnt}


def create_project(
    proj_id,
    title,
    subtitle="",
    author="Game Developer",
    start_area="AR0001",
    cols=20,
    rows=15,
    width=800,
    height=600,
    theme="grid",
    protag_name="Adventurer",
):
    """Create a clean modular .clproj project from scratch with dynamic blank map & starter assets."""
    clean_id = re.sub(r"[^a-z0-9_]", "", proj_id.lower())
    if not clean_id:
        raise ValueError("Project ID must contain alphanumeric characters.")
    ar_stem = re.sub(r"[^A-Za-z0-9_]", "", start_area).upper()[:8] or "AR0001"

    proj_dir = os.path.join(PROJECTS_DIR, clean_id)
    proj_ovr = os.path.join(proj_dir, "override")
    proj_src = os.path.join(proj_ovr, "source")
    os.makedirs(proj_src, exist_ok=True)

    # Copy base TLK & starter plates
    base_tlk = os.path.join(ENGINE_BASE_DIR, "dialog.tlk")
    if os.path.exists(base_tlk):
        shutil.copy2(base_tlk, os.path.join(proj_dir, "dialog.tlk"))

    generate_blank_area(ar_stem, cols=cols, rows=rows, title=title, area_script=ar_stem, theme=theme, dest_dir=proj_ovr, update_start_tables=True)
    generate_ui_plate(os.path.join(proj_ovr, "startwin.png"), title, f"{subtitle or 'Custom GemRB Module'}", w=width, h=height)
    generate_ui_plate(os.path.join(proj_ovr, "purple.png"), f"{title} — HUD Frame", "WORLD VIEW", w=800, h=240)
    generate_ui_plate(os.path.join(proj_ovr, "dlgscene.png"), f"{title} — DIALOG VIEW", "Customizable Scene Plate", w=736, h=284)
    generate_ui_plate(os.path.join(proj_ovr, "portr1L.png"), protag_name, "PROTAGONIST", w=210, h=330)

    # Starter BAF script
    with open(os.path.join(proj_src, f"{ar_stem.lower()}.baf"), "w", encoding="utf-8") as f:
        f.write(
            "IF\n"
            "\tOnCreation()\n"
            "THEN\n"
            "\tRESPONSE #100\n"
            '\t\tSetGlobal("MODULE_INIT","GLOBAL",1)\n'
            "END\n"
        )

    manifest = default_project_manifest(clean_id, title, subtitle=subtitle, author=author, start_area=ar_stem, w=width, h=height)
    manifest["title_screen"]["default_name"] = protag_name
    manifest["party"][0]["name"] = protag_name
    manifest["engine"]["start_x"] = (int(cols) * 64) // 2
    manifest["engine"]["start_y"] = (int(rows) * 64) // 2

    proj_file = os.path.join(PROJECTS_DIR, f"{clean_id}.clproj")
    with open(proj_file, "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2)

    res = activate_project(proj_file)
    from .bcs_mgr import compile_script
    compile_script(os.path.join(SOURCE_DIR, f"{ar_stem.lower()}.baf"))
    sync_runtime_back_to_project(proj_file)
    return res


def validate_module():
    """Check internal cross-references across Areas, Creatures, Items, Spells, Stores, Dialogs & Key."""
    from .area_mgr import read_area
    from .blueprint_mgr import list_creatures, list_items, list_spells, list_stores
    from .dlg_mgr import list_dialogs, read_dlg

    issues = []

    def _has_file(resref, exts):
        return bool(resref) and resolve_override_file(resref, exts=exts) is not None

    # 1. Validate Areas & All Linked References
    are_files = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".are"))
    area_cache = {}
    for af in are_files:
        try:
            a = read_area(af)
            area_cache[af.lower()] = a
        except Exception as exc:
            issues.append({"severity": "ERROR", "resource": af, "message": f"Malformed ARE V1.0: {exc}"})
            continue

        if a["wed"] and not _has_file(a["wed"], ["wed"]):
            issues.append({"severity": "ERROR", "resource": af, "message": f"Missing referenced WED: {a['wed']}.wed"})
        if a["script"] and not _has_file(a["script"], ["bcs"]):
            issues.append({"severity": "ERROR", "resource": af, "message": f"Missing area script: {a['script']}.bcs"})

        for act in a["actors"]:
            if act["cre"] and not _has_file(act["cre"], ["cre"]):
                issues.append({"severity": "ERROR", "resource": af, "message": f"Actor '{act['name']}' missing CRE: {act['cre']}.cre"})
            if act["dialog"] and not _has_file(act["dialog"], ["dlg"]):
                issues.append({"severity": "WARNING", "resource": af, "message": f"Actor '{act['name']}' missing DLG: {act['dialog']}.dlg"})
            if act["script_override"] and not _has_file(act["script_override"], ["bcs"]):
                issues.append({"severity": "WARNING", "resource": af, "message": f"Actor '{act['name']}' missing BCS: {act['script_override']}.bcs"})

        for cont in a.get("containers", []):
            if cont.get("key") and not _has_file(cont["key"], ["itm"]):
                issues.append({"severity": "WARNING", "resource": af, "message": f"Container '{cont['name']}' missing key ITM: {cont['key']}.itm"})
            for it in cont.get("items", []):
                if it.get("resref") and not _has_file(it["resref"], ["itm"]):
                    issues.append({"severity": "ERROR", "resource": af, "message": f"Container '{cont['name']}' holds missing ITM: {it['resref']}.itm"})

        for reg in a.get("regions", []):
            if reg["type"] == "Travel" and reg["dest"]:
                dest_file = reg["dest"].lower() + ".are"
                if not _has_file(reg["dest"], ["are"]):
                    issues.append({"severity": "ERROR", "resource": af, "message": f"Travel region '{reg['name']}' points to missing area {reg['dest']}.are"})
                else:
                    try:
                        da = read_area(dest_file)
                        ent_names = {e["name"].lower() for e in da["entrances"]}
                        if reg["entrance"] and reg["entrance"].lower() not in ent_names:
                            issues.append({"severity": "WARNING", "resource": af, "message": f"Travel region '{reg['name']}' targets missing entrance '{reg['entrance']}' in {dest_file}"})
                    except Exception:
                        pass

    # 2. Validate Dialogs
    _, tlk_entries = read_tlk()
    tlk_len = len(tlk_entries)
    dlgs, _ = list_dialogs()
    for dinfo in dlgs:
        try:
            d = read_dlg(os.path.join(OVERRIDE_DIR, dinfo["file"]))
        except Exception as exc:
            issues.append({"severity": "ERROR", "resource": dinfo["file"], "message": f"Malformed DLG: {exc}"})
            continue
        for st in d["states"]:
            if st["strref"] >= tlk_len:
                issues.append({"severity": "ERROR", "resource": dinfo["file"], "message": f"State #{st['index']} references invalid StrRef #{st['strref']}"})
            for tr in st["transitions"]:
                if not tr["exit"] and tr["next_state"] >= len(d["states"]) and (not tr["next_dlg"] or tr["next_dlg"].lower() == os.path.splitext(dinfo["file"])[0].lower()):
                    issues.append({"severity": "ERROR", "resource": dinfo["file"], "message": f"State #{st['index']} transition points to missing State #{tr['next_state']}"})

    # 3. Validate Blueprints & Stores
    for sto in list_stores():
        for si in sto.get("items", []):
            if si.get("resref") and not _has_file(si["resref"], ["itm"]):
                issues.append({"severity": "ERROR", "resource": sto["file"], "message": f"Store lists missing item: {si['resref']}.itm"})

    # 4. Check chitin.key consistency
    _, skipped = rebuild_key()
    for fn, reason in skipped:
        issues.append({"severity": "WARNING", "resource": fn, "message": f"Skipped by chitin.key: {reason}"})

    err_cnt = sum(1 for i in issues if i["severity"] == "ERROR")
    warn_cnt = sum(1 for i in issues if i["severity"] == "WARNING")
    return {
        "ok": err_cnt == 0,
        "errors": err_cnt,
        "warnings": warn_cnt,
        "areas_checked": len(are_files),
        "dialogs_checked": len(dlgs),
        "creatures_checked": len(list_creatures()),
        "items_checked": len(list_items()),
        "spells_checked": len(list_spells()),
        "stores_checked": len(list_stores()),
        "issues": issues,
    }


def search_module(query):
    """Search across Scripts, Dialogs, dialog.tlk, Areas, Creatures, Items, Spells, Stores & Tables."""
    q = (query or "").strip().lower()
    if not q:
        return {"matches": []}
    matches = []

    def _add(cat, fn, target, loc, snippet):
        if len(matches) < 250:
            matches.append({"category": cat, "file": fn, "target": target, "location": loc, "snippet": str(snippet)[:120]})

    # Scripts (.baf / .py)
    if os.path.isdir(SOURCE_DIR):
        for fn in sorted(os.listdir(SOURCE_DIR)):
            if fn.lower().endswith(".baf"):
                with open(os.path.join(SOURCE_DIR, fn), "r", encoding="utf-8", errors="replace") as f:
                    for ln_no, line in enumerate(f, 1):
                        if q in line.lower():
                            _add("Script", fn, fn, f"Line {ln_no}", line.strip())
    if os.path.isdir(GUISCRIPTS_DIR):
        for fn in sorted(os.listdir(GUISCRIPTS_DIR)):
            if fn.endswith(".py"):
                with open(os.path.join(GUISCRIPTS_DIR, fn), "r", encoding="utf-8", errors="replace") as f:
                    for ln_no, line in enumerate(f, 1):
                        if q in line.lower():
                            _add("GUIScript", fn, fn, f"Line {ln_no}", line.strip())

    # Dialogs (.dlg)
    from .dlg_mgr import list_dialogs, read_dlg
    _, tlk = read_tlk()
    for dinfo in list_dialogs()[0]:
        stem = os.path.splitext(dinfo["file"])[0]
        try:
            d = read_dlg(os.path.join(OVERRIDE_DIR, dinfo["file"]))
        except Exception:
            continue
        for st in d["states"]:
            txt = tlk[st["strref"]]["text"] if 0 <= st["strref"] < len(tlk) else ""
            if q in txt.lower() or q in st["condition"].lower():
                _add("Dialog", dinfo["file"], stem, f"State #{st['index']}", txt.replace("\r", " "))
            for r_i, tr in enumerate(st["transitions"]):
                rtxt = tlk[tr["text_ref"]]["text"] if tr["text_ref"] is not None and 0 <= tr["text_ref"] < len(tlk) else ""
                if q in rtxt.lower() or q in tr["action"].lower() or q in tr["condition"].lower():
                    _add("Dialog", dinfo["file"], stem, f"S{st['index']}/R{r_i}", rtxt or tr["action"])

    # Areas (.are)
    from .area_mgr import read_area
    for af in sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".are")):
        try:
            a = read_area(af)
        except Exception:
            continue
        for grp in ("actors", "regions", "containers", "doors", "entrances", "spawns", "ambients", "animations", "notes"):
            for obj in a.get(grp, []):
                blob = json.dumps(obj).lower()
                if q in blob:
                    _add("Area", af, af, f"{grp[:-1]}:{obj.get('name', obj.get('text', '#'))}", obj.get("name", obj.get("text", "")))

    # Blueprints
    from .blueprint_mgr import list_creatures, list_items, list_spells, list_stores
    for cre in list_creatures():
        if q in cre["file"].lower() or q in cre["long_name"].lower() or q in cre["script_name"].lower():
            _add("Creature", cre["file"], cre["file"], "CRE Blueprint", cre["long_name"])
    for it in list_items():
        if q in it["file"].lower() or q in it["name"].lower() or q in it["desc"].lower():
            _add("Item", it["file"], it["file"], "ITM Blueprint", it["name"])
    for sp in list_spells():
        if q in sp["file"].lower() or q in sp["name"].lower():
            _add("Spell", sp["file"], sp["file"], "SPL Blueprint", sp["name"])
    for st in list_stores():
        if q in st["file"].lower() or q in st["name"].lower():
            _add("Store", st["file"], st["file"], "STO Blueprint", st["name"])

    # dialog.tlk
    for i, e in enumerate(tlk):
        if q in e["text"].lower():
            _add("String Table", "dialog.tlk", str(i), f"StrRef #{i}", e["text"].replace("\r", " "))

    return {"matches": matches}


def compile_all_module():
    """Batch compile all .baf scripts, .d dialogs, rebuild chitin.key, and sync active project."""
    from .bcs_mgr import compile_script
    from .dlg_mgr import compile_dialog

    compiled_baf = []
    errors = []
    if os.path.isdir(SOURCE_DIR):
        for fn in sorted(os.listdir(SOURCE_DIR)):
            if fn.lower().endswith(".baf"):
                try:
                    compile_script(os.path.join(SOURCE_DIR, fn))
                    compiled_baf.append(fn)
                except Exception as exc:
                    errors.append(f"{fn}: {exc}")

    compiled_dlg = []
    if os.path.isdir(SOURCE_DIR):
        for fn in sorted(os.listdir(SOURCE_DIR)):
            if fn.lower().endswith(".d"):
                try:
                    compile_dialog(os.path.join(SOURCE_DIR, fn))
                    compiled_dlg.append(fn)
                except Exception as exc:
                    errors.append(f"{fn}: {exc}")

    key_cnt, _ = rebuild_key()
    active = get_active_project_path()
    if active:
        sync_runtime_back_to_project(active)
    return {
        "ok": len(errors) == 0,
        "compiled_baf": compiled_baf,
        "compiled_dlg": compiled_dlg,
        "key_count": key_cnt,
        "errors": errors,
    }


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Project manager runtime helpers")
    parser.add_argument("--sync-config", action="store_true", help="Generate/refresh GemRB.cfg, runtime dirs, and baseline assets for this workspace")
    args = parser.parse_args()
    if args.sync_config:
        cfg_path = ensure_runtime_ready()
        print(cfg_path)
