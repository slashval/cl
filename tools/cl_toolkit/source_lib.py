"""GemRB Engine Source Library indexer, inspector, and starter asset seeder."""

import os
import shutil
import struct

from . import OVERRIDE_DIR, ROOT_DIR
from .key_mgr import rebuild_key

GEMRB_DATA_DIR = os.path.join(ROOT_DIR, "gemrb_data")
SOURCE_ROOTS = (
    ("unhardcoded", os.path.join(GEMRB_DATA_DIR, "unhardcoded")),
    ("override", os.path.join(GEMRB_DATA_DIR, "override")),
)

TEXT_EXTS = {"2da", "ids", "py", "ini", "baf", "txt", "mus"}


def list_engine_source_assets(profile="all", ext="all", query=""):
    """Index all files across gemrb_data/unhardcoded and gemrb_data/override."""
    prof_l = (profile or "all").strip().lower()
    ext_l = (ext or "all").strip().lower().lstrip(".")
    q_l = (query or "").strip().lower()

    out = []
    for root_kind, base_dir in SOURCE_ROOTS:
        if not os.path.isdir(base_dir):
            continue
        for cur_root, _dirs, files in os.walk(base_dir):
            rel_sub = os.path.relpath(cur_root, base_dir).replace("\\", "/")
            prof_name = rel_sub.split("/")[0] if rel_sub != "." else "root"
            if prof_l not in ("", "all") and prof_name.lower() != prof_l:
                continue
            for fn in sorted(files):
                fp = os.path.join(cur_root, fn)
                ext_part = os.path.splitext(fn)[1].lower().lstrip(".")
                if ext_l not in ("", "all") and ext_part != ext_l:
                    continue
                if q_l and q_l not in fn.lower() and q_l not in prof_name.lower() and q_l not in ext_part:
                    continue
                rel_path = f"{root_kind}/{os.path.relpath(fp, base_dir).replace(os.sep, '/')}"
                out.append({
                    "rel_path": rel_path,
                    "name": fn,
                    "profile": prof_name,
                    "ext": ext_part.upper() or "FILE",
                    "bytes": os.path.getsize(fp),
                })
    out.sort(key=lambda r: (r["profile"], r["ext"], r["name"].lower()))
    return out


def _resolve_source_path(rel_path):
    clean = (rel_path or "").replace("\\", "/").lstrip("/")
    if "/" not in clean:
        raise FileNotFoundError(f"Invalid engine source relative path: {rel_path}")
    root_kind, sub = clean.split("/", 1)
    for rk, base_dir in SOURCE_ROOTS:
        if rk == root_kind:
            cand = os.path.abspath(os.path.join(base_dir, sub))
            if cand.startswith(os.path.abspath(base_dir) + os.sep) and os.path.isfile(cand):
                return cand
    raise FileNotFoundError(f"Engine source file not found: {rel_path}")


def inspect_engine_source_asset(rel_path):
    """Return human-readable summary and text preview for an engine source asset."""
    fp = _resolve_source_path(rel_path)
    ext = os.path.splitext(fp)[1].lower().lstrip(".")
    size = os.path.getsize(fp)
    info = {
        "rel_path": rel_path,
        "name": os.path.basename(fp),
        "path": fp,
        "ext": ext.upper(),
        "bytes": size,
        "text_preview": "",
        "summary": f"{os.path.basename(fp)} ({ext.upper()}, {size} bytes)",
    }

    if ext in TEXT_EXTS:
        with open(fp, "r", encoding="utf-8", errors="replace") as f:
            raw = f.read(24000)
        info["text_preview"] = raw
        lines = raw.splitlines()
        info["summary"] = f"{os.path.basename(fp)} — {ext.upper()} text/table ({len(lines)} lines, {size} bytes)"
        return info

    with open(fp, "rb") as f:
        d = f.read(512)

    if ext == "spl" and len(d) >= 0x72 and d[:4] == b"SPL ":
        lvl = struct.unpack("<I", d[0x34:0x38])[0]
        stype, _, _ = struct.unpack("<HHH", d[0x1C:0x22])
        ext_cnt = struct.unpack("<H", d[0x68:0x6A])[0]
        info["summary"] = f"IE Spell ({d[:8].decode('ascii', 'ignore').strip()}): Type={stype}, Level={lvl}, Abilities={ext_cnt}, Size={size}B"
    elif ext == "pro" and len(d) >= 0x30 and d[:4] == b"PRO ":
        ptype, speed = struct.unpack("<HH", d[0x08:0x0C])
        spark = d[0x2A] if len(d) > 0x2A else 0
        info["summary"] = f"IE Projectile ({d[:8].decode('ascii', 'ignore').strip()}): Type={ptype} (2=Single,3=AoE), Speed={speed}, Spark={spark}, Size={size}B"
    elif ext == "vvc" and len(d) >= 0x60 and d[:4] == b"VVC ":
        bam = d[0x08:0x10].split(b"\x00", 1)[0].decode("ascii", "ignore")
        disp, col = struct.unpack("<HH", d[0x18:0x1C])
        info["summary"] = f"IE Visual Effect (VVC V1.0): BAM='{bam}', DisplayFlags=0x{disp:04X}, ColorFlags=0x{col:04X}, Size={size}B"
    elif ext == "chu" and len(d) >= 16 and d[:4] == b"CHUI":
        wcnt = struct.unpack("<I", d[8:12])[0]
        info["summary"] = f"IE GUI Layout ({d[:8].decode('ascii', 'ignore').strip()}): Windows={wcnt}, Size={size}B"
    elif ext == "eff" and len(d) >= 0x30 and d[:4] == b"EFF ":
        op, tgt, pwr, p1, p2 = struct.unpack("<IIIII", d[0x10:0x24])
        info["summary"] = f"IE Effect V2.0: Opcode={op}, Target={tgt}, Power={pwr}, P1={p1}, P2={p2}"
    return info


def import_engine_source_asset(rel_path, target_name=None):
    """Copy a GemRB engine source asset into game/override/ and sync back to active project."""
    from .project_mgr import get_active_project_path, sync_runtime_back_to_project

    fp = _resolve_source_path(rel_path)
    orig = os.path.basename(fp)
    dest_name = (os.path.basename(target_name).strip() if target_name else orig) or orig
    ext = os.path.splitext(orig)[1]
    if target_name and not os.path.splitext(dest_name)[1] and ext:
        dest_name += ext
    os.makedirs(OVERRIDE_DIR, exist_ok=True)
    dest = os.path.join(OVERRIDE_DIR, dest_name)
    shutil.copy2(fp, dest)
    cnt, _ = rebuild_key()
    active = get_active_project_path()
    if active:
        sync_runtime_back_to_project(active)
    return {"ok": True, "file": dest_name, "path": dest, "key_count": cnt}


STARTER_PACK = [
    ("unhardcoded/shared/gemact.ids", "gemact.ids"),
    ("unhardcoded/shared/gemtrig.ids", "gemtrig.ids"),
    ("unhardcoded/shared/flmstrk.pro", "flmstrk.pro"),
    ("unhardcoded/shared/axeflm.pro", "axeflm.pro"),
    ("unhardcoded/shared/inarea5.pro", "inarea5.pro"),
    ("unhardcoded/shared/invtrav.pro", "invtrav.pro"),
    ("unhardcoded/shared/cow.pro", "cow.pro"),
    ("unhardcoded/shared/detect.spl", "detect.spl"),
    ("unhardcoded/shared/findtrap.spl", "findtrap.spl"),
    ("unhardcoded/shared/bardsong.spl", "bardsong.spl"),
    ("unhardcoded/shared/panic.spl", "panic.spl"),
    ("unhardcoded/shared/mfmiss5.spl", "mfmiss5.spl"),
    ("unhardcoded/bg2/sanctry.vvc", "sanctry.vvc"),
    ("unhardcoded/bg2/spentaci.vvc", "spentaci.vvc"),
    ("unhardcoded/bg2/spshield.vvc", "spshield.vvc"),
    ("unhardcoded/shared/aligns.2da", "aligns.2da"),
    ("unhardcoded/shared/ability.2da", "ability.2da"),
    ("unhardcoded/shared/dmginfo.2da", "dmginfo.2da"),
    ("unhardcoded/shared/difflvls.2da", "difflvls.2da"),
    ("unhardcoded/shared/luck.2da", "luck.2da"),
]


def seed_starter_engine_assets(include_myfirstgame=True):
    """Populate _engine_base (and optionally myfirstgame) with core IE starter tables, spells, projectiles & VVCs."""
    from .project_mgr import ENGINE_BASE_DIR, PROJECTS_DIR, get_active_project_path, activate_project

    targets = [os.path.join(ENGINE_BASE_DIR, "override")]
    if include_myfirstgame:
        mfg_ovr = os.path.join(PROJECTS_DIR, "myfirstgame", "override")
        if os.path.isdir(PROJECTS_DIR):
            os.makedirs(mfg_ovr, exist_ok=True)
            targets.append(mfg_ovr)

    copied = 0
    for rel_path, dest_name in STARTER_PACK:
        try:
            src = _resolve_source_path(rel_path)
        except FileNotFoundError:
            continue
        for tdir in targets:
            os.makedirs(tdir, exist_ok=True)
            dest = os.path.join(tdir, dest_name)
            if not os.path.exists(dest):
                shutil.copy2(src, dest)
                copied += 1

    active = get_active_project_path()
    if active:
        activate_project(active, save_previous=False)
    else:
        rebuild_key()
    return {"ok": True, "seeded_files": copied}
