"""Transactional Undo/Redo history manager using content-addressed delta snapshots."""

import hashlib
import json
import os
import shutil

from . import GAME_DIR, GUISCRIPTS_DIR, OVERRIDE_DIR, TLK_PATH
from .key_mgr import rebuild_key

MAX_HISTORY = 50
HISTORY_DIR = os.path.join(GAME_DIR, ".undo_history")
BLOBS_DIR = os.path.join(HISTORY_DIR, "blobs")
META_PATH = os.path.join(HISTORY_DIR, "history.json")
INDEX_PATH = os.path.join(HISTORY_DIR, "stat_index.json")

OP_LABELS = {
    "project_save": "Update Project Settings",
    "view_mode_set": "Update View Modes & UI Layout",
    "area_new": "Create Area",
    "area_set_script": "Change Area Script",
    "area_set_actor": "Edit Area Actor",
    "area_add_actor": "Place Area Actor",
    "area_add_obj": "Place Area Object",
    "area_save_obj": "Edit Area Object",
    "area_delete_obj": "Delete Area Object",
    "area_save_spawn": "Move Party Spawn",
    "area_place_party_start": "Place Party Start",
    "area_set_start": "Set Starting Area",
    "area_paint_sr": "Paint Walkmesh",
    "area_paint_mask": "Paint Area Mask",
    "area_sync_gfx": "Sync Area Graphics",
    "area_resize_bg": "Resize Area Background",
    "area_import_bg": "Import Area Background",
    "dialog_save": "Edit Dialog",
    "dialog_new": "Create Dialog",
    "dialog_compile_d": "Compile Dialog (.D)",
    "script_save": "Save Script",
    "script_new": "Create Script",
    "asset_new": "Create Asset",
    "asset_import": "Import Asset",
    "asset_sync": "Sync Asset",
    "source_lib_import": "Import Engine Source Asset",
    "source_lib_seed": "Seed Engine Starter Assets",
    "cre_new": "Create Creature",
    "cre_dup": "Duplicate Creature",
    "cre_del": "Delete Creature",
    "cre_save": "Edit Creature",
    "itm_new": "Create Item",
    "itm_del": "Delete Item",
    "itm_save": "Edit Item",
    "spl_new": "Create Spell",
    "spl_del": "Delete Spell",
    "spl_save": "Edit Spell",
    "sto_new": "Create Store",
    "sto_del": "Delete Store",
    "sto_save": "Edit Store",
    "wmp_save": "Edit Worldmap",
    "table_save": "Edit 2DA/IDS Table",
    "tlk_set": "Edit String Table",
    "tlk_add": "Add String Entry",
    "wizard_npc": "Run NPC Wizard",
}


def _ensure_dirs():
    os.makedirs(BLOBS_DIR, exist_ok=True)


def _load_json(path, default):
    if not os.path.exists(path):
        return default
    try:
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    except Exception:
        return default


def _save_json(path, data):
    _ensure_dirs()
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)
    os.replace(tmp, path)


def _tracked_files():
    """Return map of normalized logical path -> absolute filesystem path."""
    from .project_mgr import get_active_project_path

    tracked = {}
    if os.path.isdir(OVERRIDE_DIR):
        for fn in os.listdir(OVERRIDE_DIR):
            fp = os.path.join(OVERRIDE_DIR, fn)
            if fn == "work_gfx":
                continue
            if os.path.isfile(fp):
                tracked[f"ovr/{fn}"] = fp
        src_dir = os.path.join(OVERRIDE_DIR, "source")
        if os.path.isdir(src_dir):
            for fn in os.listdir(src_dir):
                fp = os.path.join(src_dir, fn)
                if os.path.isfile(fp):
                    tracked[f"src/{fn}"] = fp

    if os.path.isdir(GUISCRIPTS_DIR):
        for fn in os.listdir(GUISCRIPTS_DIR):
            if fn.endswith(".py"):
                fp = os.path.join(GUISCRIPTS_DIR, fn)
                if os.path.isfile(fp):
                    tracked[f"gui/{fn}"] = fp

    if os.path.isfile(TLK_PATH):
        tracked["tlk/dialog.tlk"] = TLK_PATH

    proj_p = get_active_project_path()
    if proj_p and os.path.isfile(proj_p):
        tracked[f"proj/{os.path.basename(proj_p)}"] = proj_p

    return tracked


def _resolve_logical_path(rel):
    kind, name = rel.split("/", 1)
    if kind == "ovr":
        return os.path.join(OVERRIDE_DIR, name)
    if kind == "src":
        return os.path.join(OVERRIDE_DIR, "source", name)
    if kind == "gui":
        return os.path.join(GUISCRIPTS_DIR, name)
    if kind == "tlk":
        return TLK_PATH
    if kind == "proj":
        from .project_mgr import PROJECTS_DIR
        return os.path.join(PROJECTS_DIR, name)
    raise ValueError(f"Unknown history path scope: {rel}")


def _hash_and_store_blob(abs_path):
    with open(abs_path, "rb") as f:
        data = f.read()
    digest = hashlib.sha1(data).hexdigest()
    bpath = os.path.join(BLOBS_DIR, digest)
    if not os.path.exists(bpath):
        _ensure_dirs()
        with open(bpath, "wb") as bf:
            bf.write(data)
    return digest


def _capture_state():
    """Return (state_map: rel->sha1, new_stat_index: rel->[size, mtime_ns, sha1])."""
    stat_index = _load_json(INDEX_PATH, {})
    state = {}
    new_index = {}
    for rel, apath in _tracked_files().items():
        try:
            st = os.stat(apath)
        except OSError:
            continue
        cached = stat_index.get(rel)
        if (
            isinstance(cached, list)
            and len(cached) == 3
            and cached[0] == st.st_size
            and cached[1] == st.st_mtime_ns
            and os.path.exists(os.path.join(BLOBS_DIR, cached[2]))
        ):
            digest = cached[2]
        else:
            digest = _hash_and_store_blob(apath)
        state[rel] = digest
        new_index[rel] = [st.st_size, st.st_mtime_ns, digest]
    _save_json(INDEX_PATH, new_index)
    return state


def get_history_status():
    hist = _load_json(META_PATH, {"undo": [], "redo": []})
    undo_s = hist.get("undo", [])
    redo_s = hist.get("redo", [])
    return {
        "can_undo": len(undo_s) > 0,
        "undo_label": undo_s[-1]["label"] if undo_s else "",
        "undo_count": len(undo_s),
        "can_redo": len(redo_s) > 0,
        "redo_label": redo_s[-1]["label"] if redo_s else "",
        "redo_count": len(redo_s),
    }


def clear_history():
    if os.path.isdir(HISTORY_DIR):
        shutil.rmtree(HISTORY_DIR, ignore_errors=True)


def begin_snapshot():
    """Capture pre-mutation state before executing a handler."""
    return _capture_state()


def commit_snapshot(pre_state, op_name):
    """Compare post-mutation state with pre_state and push delta entry if any files changed."""
    post_state = _capture_state()
    all_keys = sorted(set(pre_state.keys()) | set(post_state.keys()))
    changes = []
    for k in all_keys:
        b = pre_state.get(k)
        a = post_state.get(k)
        if b != a:
            changes.append({"rel": k, "before": b, "after": a})
    if not changes:
        return get_history_status()

    hist = _load_json(META_PATH, {"undo": [], "redo": []})
    undo_s = hist.get("undo", [])
    undo_s.append({
        "op": op_name,
        "label": OP_LABELS.get(op_name, op_name),
        "changes": changes,
    })
    if len(undo_s) > MAX_HISTORY:
        undo_s = undo_s[-MAX_HISTORY:]
    hist["undo"] = undo_s
    hist["redo"] = []
    _save_json(META_PATH, hist)
    return get_history_status()


def _apply_changes(changes, use_after):
    from .project_mgr import get_active_project_path, sync_runtime_back_to_project, PROJECTS_DIR

    proj_p = get_active_project_path()
    proj_id = ""
    if proj_p and os.path.exists(proj_p):
        proj_id = _load_json(proj_p, {}).get("id") or os.path.splitext(os.path.basename(proj_p))[0]
    proj_ovr = os.path.join(PROJECTS_DIR, proj_id, "override") if proj_id else ""

    for ch in changes:
        rel = ch["rel"]
        target_digest = ch["after"] if use_after else ch["before"]
        apath = _resolve_logical_path(rel)
        if target_digest is None:
            if os.path.exists(apath):
                os.remove(apath)
            # Also remove matching copy from project override/source when undoing file creation
            if proj_ovr:
                kind, name = rel.split("/", 1)
                if kind == "ovr":
                    pp = os.path.join(proj_ovr, name)
                    if os.path.exists(pp):
                        os.remove(pp)
                elif kind == "src":
                    pp = os.path.join(proj_ovr, "source", name)
                    if os.path.exists(pp):
                        os.remove(pp)
        else:
            bpath = os.path.join(BLOBS_DIR, target_digest)
            if os.path.exists(bpath):
                os.makedirs(os.path.dirname(apath), exist_ok=True)
                shutil.copy2(bpath, apath)

    if proj_p:
        sync_runtime_back_to_project(proj_p)
    rebuild_key()
    _capture_state()


def undo():
    hist = _load_json(META_PATH, {"undo": [], "redo": []})
    undo_s = hist.get("undo", [])
    redo_s = hist.get("redo", [])
    if not undo_s:
        return {"ok": False, "label": "", **get_history_status()}
    entry = undo_s.pop()
    _apply_changes(entry["changes"], use_after=False)
    redo_s.append(entry)
    hist["undo"] = undo_s
    hist["redo"] = redo_s
    _save_json(META_PATH, hist)
    return {"ok": True, "label": entry["label"], **get_history_status()}


def redo():
    hist = _load_json(META_PATH, {"undo": [], "redo": []})
    undo_s = hist.get("undo", [])
    redo_s = hist.get("redo", [])
    if not redo_s:
        return {"ok": False, "label": "", **get_history_status()}
    entry = redo_s.pop()
    _apply_changes(entry["changes"], use_after=True)
    undo_s.append(entry)
    hist["undo"] = undo_s
    hist["redo"] = redo_s
    _save_json(META_PATH, hist)
    return {"ok": True, "label": entry["label"], **get_history_status()}
