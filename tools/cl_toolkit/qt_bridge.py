"""JSON bridge connecting the Qt6 Chrome Tools frontend with cl_toolkit backends."""

import json
import os
import re
import struct
import sys

from PIL import Image

from . import GUISCRIPTS_DIR, OVERRIDE_DIR, SOURCE_DIR, resolve_override_file
from .area_mgr import (
    add_actor,
    add_area_object,
    delete_area_object,
    list_areas,
    paint_area_mask,
    read_area,
    save_area_object,
    set_actor,
    set_area_script,
)
from .bcs_mgr import (
    compile_baf_text,
    decompile_bcs_text,
    list_scripts,
    load_scripting_catalog,
    new_script,
)
from .blueprint_mgr import (
    _parse_2da,
    _write_2da,
    delete_creature,
    delete_item,
    delete_spell,
    delete_store,
    duplicate_creature,
    list_creatures,
    list_items,
    list_spells,
    list_stores,
    list_tables,
    new_creature,
    new_item,
    new_spell,
    new_store,
    read_worldmap,
    update_creature,
    update_item,
    update_spell,
    update_store,
    update_worldmap_area,
)
from .dlg_mgr import (
    compile_d_text_to_file,
    decompile_dialog,
    decompile_dlg_to_d_text,
    list_dialogs,
    new_dialog,
    read_dlg,
    write_dlg,
)
from .gfx_mgr import (
    create_template_graphic,
    export_to_png,
    import_area_background,
    import_from_png,
    inspect_graphic,
    list_audio_and_ui,
    list_graphics,
    read_palette_preview,
    resize_area_background,
    sync_area_graphics,
)
from .history_mgr import (
    OP_LABELS,
    begin_snapshot,
    clear_history,
    commit_snapshot,
    get_history_status,
    redo as history_redo_op,
    undo as history_undo_op,
)
from .key_mgr import rebuild_key, show_aurora_palette
from .project_mgr import (
    activate_project,
    compile_all_module,
    create_project,
    generate_blank_area,
    list_projects,
    load_project,
    save_project,
    search_module,
    sync_if_active_project,
    sync_runtime_back_to_project,
    validate_module,
)
from .source_lib import (
    import_engine_source_asset,
    inspect_engine_source_asset,
    list_engine_source_assets,
    seed_starter_engine_assets,
)
from .tlk_mgr import add_string, read_tlk, set_string


def _cmd_palette(_payload):
    return show_aurora_palette()


def _cmd_project_list(_payload):
    proj, path = load_project()
    return {"projects": list_projects(), "active_path": path or "", "active_project": proj}


def _cmd_project_get(_payload):
    proj, path = load_project()
    return {"project": proj, "path": path or "", "areas": list_areas(), "creatures": [c["file"].rsplit(".", 1)[0] for c in list_creatures()]}


def _cmd_project_save(payload):
    incoming = payload["project"]
    path = payload.get("path") or None
    cur_proj, cur_path = load_project(path)
    target_path = path or cur_path
    # Preserve sibling-editor sections unless explicitly updated so saving Project Settings
    # never clobbers View Modes (ui_layout, world_view, options_defaults, dialog_view.window/flags)
    # or Area Map starting coordinates unless provided.
    if payload.get("preserve_sibling_sections", True) and isinstance(cur_proj, dict):
        merged = dict(cur_proj)
        for k, v in incoming.items():
            if isinstance(v, dict) and isinstance(cur_proj.get(k), dict) and k in ("dialog_view", "title_screen", "world_view", "engine", "options_defaults"):
                sec_merged = dict(cur_proj[k])
                sec_merged.update(v)
                merged[k] = sec_merged
            else:
                merged[k] = v
        proj = merged
    else:
        proj = incoming
    saved = save_project(proj, proj_path=target_path, sync_assets=True, activate=True)
    return {"ok": True, "path": saved, "project": proj}


def _cmd_project_activate(payload):
    res = activate_project(payload["path"], save_previous=payload.get("save_previous", True))
    clear_history()
    return res


def _cmd_project_create(payload):
    res = create_project(
        proj_id=payload["id"],
        title=payload["title"],
        subtitle=payload.get("subtitle", ""),
        author=payload.get("author", "Game Developer"),
        start_area=payload.get("start_area", "AR0001"),
        cols=int(payload.get("cols", 20)),
        rows=int(payload.get("rows", 15)),
        width=int(payload.get("width", 800)),
        height=int(payload.get("height", 600)),
        theme=payload.get("theme", "grid"),
        protag_name=payload.get("protag_name", "Adventurer"),
    )
    clear_history()
    return res


def _cmd_area_load(payload):
    areas = list_areas()
    proj, _ = load_project()
    default_area = proj.get("engine", {}).get("start_area", "").lower() + ".are"
    req_name = payload.get("name", "").strip()
    if not req_name or not resolve_override_file(req_name, exts=["are"]):
        req_name = default_area if default_area in [a.lower() for a in areas] else (areas[0] if areas else "ar0100.are")
    info = read_area(req_name)
    wed_p = resolve_override_file(info["wed"], exts=["wed"])
    world_w, world_h = 1280, 960
    if wed_p:
        with open(wed_p, "rb") as f:
            ovl_off = struct.unpack("<I", f.read(20)[16:20])[0]
            f.seek(ovl_off)
            tw, th = struct.unpack("<HH", f.read(4))
            world_w, world_h = tw * 64, th * 64

    party_spawns = []
    start_ar = proj.get("engine", {}).get("start_area", "").lower()
    if info["wed"].lower() == start_ar:
        sp_p = resolve_override_file("startpos.2da")
        if sp_p:
            _, _, rows = _parse_2da(sp_p)
            xs = next((v for r, v in rows if r == "START_XPOS"), [])
            ys = next((v for r, v in rows if r == "START_YPOS"), [])
            party = proj.get("party", [])
            cnt = max(1, min(len(party) if party else 2, len(xs), len(ys)))
            for i in range(cnt):
                lbl = party[i]["name"] if i < len(party) else f"Slot {i+1}"
                party_spawns.append({"index": i, "x": int(xs[i]), "y": int(ys[i]), "label": lbl})

    stem = info["wed"].lower()
    png_p = resolve_override_file(stem, exts=["png"])
    if not png_p:
        tis_p = resolve_override_file(stem, exts=["tis"])
        if tis_p:
            _, png_p, _ = export_to_png(tis_p)
    sr_p = resolve_override_file(f"{info['wed']}SR", exts=["bmp"])
    lm_p = resolve_override_file(f"{info['wed']}LM", exts=["bmp"])
    ht_p = resolve_override_file(f"{info['wed']}HT", exts=["bmp"])
    mos_p = resolve_override_file(info["wed"], exts=["mos"])
    mos_png = ""
    if mos_p:
        _, mos_png, _ = export_to_png(mos_p)

    return {
        "areas": areas,
        "creatures": [c["file"].rsplit(".", 1)[0] for c in list_creatures()],
        "items": [it["file"].rsplit(".", 1)[0] for it in list_items()],
        "area": info,
        "world_w": world_w,
        "world_h": world_h,
        "is_start_area": info["wed"].lower() == start_ar,
        "party_spawns": party_spawns,
        "map_image": png_p or "",
        "sr_image": sr_p or "",
        "lm_image": lm_p or "",
        "ht_image": ht_p or "",
        "mos_image": mos_png,
    }


def _cmd_area_new(payload):
    resref = payload["resref"].strip().lower()
    title = payload.get("title", resref.upper())
    cols = int(payload.get("cols", 20))
    rows = int(payload.get("rows", 15))
    theme = payload.get("theme", "grid")
    script = payload.get("script", resref.upper())
    created = generate_blank_area(resref, cols=cols, rows=rows, title=title, area_script=script, theme=theme, update_start_tables=False)
    if payload.get("create_script", True):
        new_script(script, script_type="baf", template="area")
    rebuild_key()
    return {"ok": True, "area_file": f"{resref}.are", "created": created}


def _cmd_area_save_spawn(payload):
    idx = int(payload["index"])
    x, y = int(payload["x"]), int(payload["y"])
    sp_p = resolve_override_file("startpos.2da")
    hdr, cols, rows = _parse_2da(sp_p)
    for rname, vals in rows:
        if rname == "START_XPOS" and idx < len(vals):
            vals[idx] = str(x)
        elif rname == "START_YPOS" and idx < len(vals):
            vals[idx] = str(y)
    _write_2da(sp_p, hdr, cols, rows)
    if idx == 0:
        proj, ppath = load_project()
        proj.setdefault("engine", {})["start_x"] = x
        proj.setdefault("engine", {})["start_y"] = y
        save_project(proj, ppath)
    return {"ok": True}


def _write_startare_and_pos(stem, xs, ys):
    from . import OVERRIDE_DIR

    sa_p = resolve_override_file("startare", exts=["2da"]) or os.path.join(OVERRIDE_DIR, "startare.2da")
    with open(sa_p, "w", encoding="ascii") as f:
        f.write(
            "2DA V1.0\nBADVAL\n"
            "                        VALUE\n"
            f"START_AREA              {stem.upper()}\n"
            "START_XPOS              0\n"
            "START_YPOS              0\n"
        )
    sp_p = resolve_override_file("startpos", exts=["2da"]) or os.path.join(OVERRIDE_DIR, "startpos.2da")
    cols_hdr = "                    " + "".join(f"{i+1:<10d}" for i in range(len(xs)))
    x_row = "START_XPOS          " + "".join(f"{int(v):<10d}" for v in xs)
    y_row = "START_YPOS          " + "".join(f"{int(v):<10d}" for v in ys)
    with open(sp_p, "w", encoding="ascii") as f:
        f.write(f"2DA V1.0\n0\n{cols_hdr}\n{x_row}\n{y_row}\n")
    proj, ppath = load_project()
    proj.setdefault("engine", {})["start_area"] = stem.lower()
    if xs and ys:
        proj["engine"]["start_x"] = int(xs[0])
        proj["engine"]["start_y"] = int(ys[0])
    save_project(proj, ppath)
    rebuild_key()


def _cmd_area_place_party_start(payload):
    info = read_area(payload["area"])
    stem = info["wed"].lower()
    world_w = max(128, int(payload.get("world_w", 832)))
    world_h = max(128, int(payload.get("world_h", 448)))
    bx = max(20, min(world_w - 20, int(payload["x"])))
    by = max(20, min(world_h - 20, int(payload["y"])))
    offsets = [(0, 0), (40, 10), (-35, 30), (45, 35), (0, 55), (35, 55)]
    xs = [max(16, min(world_w - 16, bx + dx)) for dx, _ in offsets]
    ys = [max(16, min(world_h - 16, by + dy)) for _, dy in offsets]
    _write_startare_and_pos(stem, xs, ys)
    return {"ok": True, "start_area": stem, "x": bx, "y": by}


def _cmd_area_set_start(payload):
    info = read_area(payload["area"])
    stem = info["wed"].lower()
    world_w = max(128, int(payload.get("world_w", 832)))
    world_h = max(128, int(payload.get("world_h", 448)))
    sp_p = resolve_override_file("startpos", exts=["2da"])
    xs, ys = [], []
    if sp_p and os.path.exists(sp_p):
        _, _, rows = _parse_2da(sp_p)
        xs = [int(v) for v in next((v for r, v in rows if r == "START_XPOS"), [])]
        ys = [int(v) for v in next((v for r, v in rows if r == "START_YPOS"), [])]
    if len(xs) < 6 or len(ys) < 6 or any(x < 16 or x > world_w - 16 for x in xs) or any(y < 16 or y > world_h - 16 for y in ys):
        cx, cy = world_w // 2, world_h // 2
        offsets = [(0, 0), (40, 10), (-35, 30), (45, 35), (0, 55), (35, 55)]
        xs = [max(16, min(world_w - 16, cx + dx)) for dx, _ in offsets]
        ys = [max(16, min(world_h - 16, cy + dy)) for _, dy in offsets]
    _write_startare_and_pos(stem, xs[:6], ys[:6])
    return {"ok": True, "start_area": stem}


def _cmd_area_paint_sr(payload):
    return paint_area_mask(
        payload["wed"],
        "sr",
        payload["world_w"],
        payload["world_h"],
        payload.get("points", []),
        value=1 if payload.get("walkable", True) else 0,
        brush=payload.get("brush", 2),
    )


def _cmd_area_paint_mask(payload):
    return paint_area_mask(
        payload["wed"],
        payload.get("mask", "sr"),
        payload["world_w"],
        payload["world_h"],
        payload.get("points", []),
        value=int(payload.get("value", 1)),
        brush=int(payload.get("brush", 2)),
    )


def _cmd_dialog_list(_payload):
    rows, _ = list_dialogs()
    return {"dialogs": [r["file"] for r in rows]}


def _sceneplt_path():
    p = resolve_override_file("sceneplt", exts=["2da"])
    return p or os.path.join(OVERRIDE_DIR, "sceneplt.2da")


def _read_sceneplt():
    p = _sceneplt_path()
    if not os.path.exists(p):
        return []
    rules = []
    with open(p, "r", encoding="utf-8", errors="replace") as f:
        lines = [ln.strip() for ln in f if ln.strip() and not ln.strip().startswith("#")]
    for ln in lines[3:]:
        parts = ln.split()
        if len(parts) >= 5:
            rules.append({
                "id": parts[0],
                "type": parts[1].upper(),
                "key": parts[2],
                "state": parts[3],
                "plate": parts[4],
            })
    return rules


def _write_sceneplt(rules):
    p = _sceneplt_path()
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write("2DA V1.0\n*\n")
        f.write(f"{'':10s}{'TYPE':12s}{'KEY':12s}{'STATE':8s}{'PLATE'}\n")
        for idx, r in enumerate(rules, 1):
            rtype = (r.get("type") or "DIALOG").strip().upper()
            rkey = (r.get("key") or "*").strip()
            rstate = (r.get("state") or "*").strip()
            plate = (r.get("plate") or "dlgscene").strip()
            if not rkey or not plate:
                continue
            f.write(f"{str(idx):10s}{rtype:12s}{rkey:12s}{rstate:8s}{plate}\n")


def _cmd_dialog_load(payload):
    name = payload["name"]
    path = resolve_override_file(name, exts=["dlg"])
    if not path:
        raise FileNotFoundError(f"Dialog not found: {name}")
    data = read_dlg(path)
    _, tlk = read_tlk()

    def _txt(ref):
        if ref is None:
            return ""
        return tlk[ref]["text"].replace("\r", "") if 0 <= ref < len(tlk) else f"<#{ref}>"

    def _snd(ref):
        if ref is None or not (0 <= ref < len(tlk)):
            return ""
        return tlk[ref].get("sound", "")

    stem = os.path.splitext(os.path.basename(path))[0]
    rules = _read_sceneplt()
    dlg_plate = ""
    state_plates = {}
    for r in rules:
        if r["type"] == "DIALOG" and r["key"].lower() == stem.lower():
            dlg_plate = r["plate"]
        elif r["type"] == "STATE" and r["key"].lower() == stem.lower():
            state_plates[str(r["state"])] = r["plate"]

    data["scene_plate"] = dlg_plate
    for idx, st in enumerate(data["states"]):
        st["text"] = _txt(st["strref"])
        st["sound"] = _snd(st["strref"])
        st["scene_plate"] = state_plates.get(str(idx), "")
        for tr in st["transitions"]:
            tr["text"] = "" if tr["text_ref"] is None else _txt(tr["text_ref"])
            tr["journal_text"] = "" if tr["journal_ref"] is None else _txt(tr["journal_ref"])
    return {"name": stem, "dlg": data, "d_source": decompile_dlg_to_d_text(data, stem)}


def _cmd_dialog_save(payload):
    name = payload["name"].lower()
    dlg = payload["dlg"]
    for st in dlg["states"]:
        snd = (st.get("sound") or "").strip()
        st["strref"] = add_string(st.get("text", ""), sound=snd, reuse_existing=(not snd))
        for tr in st["transitions"]:
            t = tr.get("text", "")
            tr["text_ref"] = add_string(t, reuse_existing=True) if t.strip() else None
            jt = tr.get("journal_text", "")
            tr["journal_ref"] = add_string(jt, reuse_existing=True) if jt.strip() else None
    dlg_path = os.path.join(OVERRIDE_DIR, f"{name}.dlg")
    write_dlg(dlg, dlg_path)
    decompile_dialog(dlg_path)

    # Sync per-dialog and per-state Scene Plate rules into sceneplt.2da
    rules = [
        r for r in _read_sceneplt()
        if not (r["type"] in ("DIALOG", "STATE") and r["key"].lower() == name)
    ]
    dlg_plate = (dlg.get("scene_plate") or "").strip()
    if dlg_plate:
        rules.append({"type": "DIALOG", "key": name.upper(), "state": "*", "plate": dlg_plate})
    for idx, st in enumerate(dlg["states"]):
        sp = (st.get("scene_plate") or "").strip()
        if sp:
            rules.append({"type": "STATE", "key": name.upper(), "state": str(idx), "plate": sp})
    _write_sceneplt(rules)

    cnt, _ = rebuild_key()
    return {"ok": True, "key_count": cnt}


def _cmd_dialog_compile_d(payload):
    d_p, dlg_p, sc, cnt = compile_d_text_to_file(payload["text"], payload["name"])
    return {"ok": True, "states": sc, "key_count": cnt}


def _cmd_dialog_new(payload):
    _, dlg_p, sc, cnt = new_dialog(payload["name"], template=payload.get("template", "npc"))
    return {"file": os.path.basename(dlg_p), "states": sc, "key_count": cnt}


def _collect_script_project_symbols():
    import re

    proj, _ = load_project()
    areas = sorted({a.rsplit(".", 1)[0].upper() for a in list_areas()})
    dialogs = sorted({r["file"].rsplit(".", 1)[0].upper() for r in list_dialogs()[0]})
    creatures = sorted({c["file"].rsplit(".", 1)[0].upper() for c in list_creatures()})
    items = sorted({it["file"].rsplit(".", 1)[0].upper() for it in list_items()})
    spells = sorted({sp["file"].rsplit(".", 1)[0].upper() for sp in list_spells()})
    stores = sorted({st["file"].rsplit(".", 1)[0].upper() for st in list_stores()})
    vars_set = {v["name"].upper() for v in proj.get("variables", []) if v.get("name")}
    vars_set.add("SCENE_PLATE_ID")
    actor_names = set()
    entrances = set()
    for afile in list_areas():
        try:
            ar = read_area(afile)
            for ac in ar.get("actors", []):
                if ac.get("script_name"):
                    actor_names.add(ac["script_name"])
                if ac.get("name"):
                    actor_names.add(ac["name"])
            for ent in ar.get("entrances", []):
                if ent.get("name"):
                    entrances.add(ent["name"])
        except Exception:
            pass
    if os.path.isdir(SOURCE_DIR):
        for fn in os.listdir(SOURCE_DIR):
            if fn.lower().endswith(".baf"):
                try:
                    with open(os.path.join(SOURCE_DIR, fn), "r", encoding="utf-8", errors="replace") as f:
                        for m in re.finditer(r'(?:Global|SetGlobal|IncrementGlobal)\s*\(\s*"([^"]+)"', f.read(), re.I):
                            vars_set.add(m.group(1).upper())
                except Exception:
                    pass
    plates = {r.get("plate") for r in _read_sceneplt() if r.get("plate")}
    dv_plate = (proj.get("dialog_view") or {}).get("scene_plate")
    if dv_plate:
        plates.add(dv_plate)
    return {
        "areas": areas,
        "dialogs": dialogs,
        "creatures": sorted(set(creatures) | actor_names),
        "items": items,
        "spells": spells,
        "stores": stores,
        "variables": sorted(vars_set),
        "scene_plates": sorted(plates),
        "entrances": sorted(entrances),
    }


def _classify_script(fn, kind):
    low = fn.lower()
    if kind in ("baf", "bcs"):
        if low.startswith("ar"):
            return "Area Scripts (.baf / .bcs)"
        if low.startswith(("scene", "cav", "cut")):
            return "Cutscenes & Triggers (.baf / .bcs)"
        return "NPC & Entity Scripts (.baf / .bcs)"
    if kind == "gui":
        if low in ("messagewindow.py", "uicontrols.py", "guiworld.py", "start.py", "setupgame.py", "game.py", "quitgame.py"):
            return "Demo UI — Core & HUD (.py)"
        if low in ("sceneplate.py", "projectconfig.py"):
            return "Demo UI — Scene Plate & Config (.py)"
        if low in ("guiinv.py", "guima.py", "guiopt.py", "guijnrl.py", "guimg.py", "guipr.py", "loadscreen.py", "autodetect.py", "tests.py"):
            return "Demo UI — Screens & Tests (.py)"
        return "Demo UI — Custom Modules (.py)"
    return "Shared GemRB GUIScripts (.py)"


def _cmd_script_list(_payload):
    from . import SHARED_GUISCRIPTS_DIR

    res = list_scripts()
    items = []
    seen = set()
    for fn in res["baf"]:
        seen.add(fn.rsplit(".", 1)[0].lower())
        items.append({"label": fn, "kind": "baf", "group": _classify_script(fn, "baf"), "path": os.path.join(SOURCE_DIR, fn)})
    for fn in res["bcs"]:
        stem = fn.rsplit(".", 1)[0].lower()
        if stem not in seen:
            items.append({"label": fn, "kind": "bcs", "group": _classify_script(fn, "bcs"), "path": os.path.join(OVERRIDE_DIR, fn)})
    for fn in res["gui"]:
        items.append({"label": fn, "kind": "gui", "group": _classify_script(fn, "gui"), "path": os.path.join(GUISCRIPTS_DIR, fn)})
    for fn in res.get("shared_gui", []):
        items.append({"label": f"shared/{fn}", "kind": "gui", "group": _classify_script(fn, "shared_gui"), "path": os.path.join(SHARED_GUISCRIPTS_DIR, fn)})
    cat = load_scripting_catalog()
    return {"scripts": items, "catalog": cat, "project_symbols": _collect_script_project_symbols()}


def _cmd_script_load(payload):
    path = payload["path"]
    kind = payload["kind"]
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        txt = f.read()
    if kind == "bcs":
        txt = decompile_bcs_text(txt)
        kind = "baf"
        path = os.path.join(SOURCE_DIR, os.path.basename(path).rsplit(".", 1)[0].lower() + ".baf")
    return {"kind": kind, "path": path, "text": txt}


def _cmd_script_save(payload):
    kind = payload["kind"]
    path = payload["path"]
    text = payload["text"]
    if kind == "gui":
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        compile(text, path, "exec")
        return {"ok": True, "msg": f"Saved & validated {os.path.basename(path)}"}
    os.makedirs(SOURCE_DIR, exist_ok=True)
    bcs_txt = compile_baf_text(text)
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)
    stem = os.path.splitext(os.path.basename(path))[0].lower()
    bcs_path = os.path.join(OVERRIDE_DIR, f"{stem}.bcs")
    with open(bcs_path, "w", encoding="utf-8") as f:
        f.write(bcs_txt)
    cnt, _ = rebuild_key()
    return {"ok": True, "msg": f"Compiled {stem}.baf -> {stem}.bcs (chitin.key={cnt})"}


def _cmd_script_validate(payload):
    kind = payload.get("kind", "baf")
    text = payload.get("text", "")
    if kind == "gui":
        compile(text, payload.get("path", "<script.py>"), "exec")
        return {"ok": True, "msg": "Python GUIScript syntax is valid."}
    bcs = compile_baf_text(text)
    lines = bcs.count("\n")
    return {"ok": True, "msg": f"BAF syntax valid ({lines} compiled BCS lines)."}


def _cmd_script_new(payload):
    kind, path, _ = new_script(payload["name"], script_type=payload.get("type", "baf"), template=payload.get("template", "area"))
    return {"kind": kind, "path": path, "label": os.path.basename(path)}


def _cmd_asset_list(payload):
    rows = list_graphics(kind=payload.get("type") or None)
    assets = [{"file": r[0], "ext": r[1], "bytes": r[2]} for r in rows]
    for a in list_audio_and_ui():
        if not payload.get("type") or a["ext"].lower() == payload["type"].lower():
            assets.append(a)
    return {"assets": assets}


def _cmd_asset_preview(payload):
    name = payload["name"]
    ext = os.path.splitext(name)[1].lower().lstrip(".")
    if ext in ("wav", "ogg", "chu", "mus"):
        p = resolve_override_file(name, exts=[ext]) or ""
        info = {"file": name, "path": p, "format": ext.upper(), "bytes": os.path.getsize(p) if p and os.path.exists(p) else 0}
        return {"info": info, "preview": "", "meta": None, "palette": []}
    info = inspect_graphic(name)
    if ext in ("png", "bmp"):
        pal = read_palette_preview(info["path"])
        return {"info": info, "preview": info["path"], "meta": None, "palette": pal}
    _, dest, meta = export_to_png(info["path"])
    pal = read_palette_preview(dest)
    return {"info": info, "preview": dest, "meta": meta, "palette": pal}


def _cmd_asset_gimp_prep(payload):
    name = payload["name"]
    path = resolve_override_file(name, exts=["png", "bmp", "tis", "mos", "bam"])
    if not path:
        raise FileNotFoundError(f"Asset not found: {name}")
    fname = os.path.basename(path)
    ext_l = os.path.splitext(fname)[1].lower().lstrip(".")
    needs_reimport = ext_l in ("tis", "mos", "bam")
    if needs_reimport:
        _, edit_path, _ = export_to_png(path)
    else:
        edit_path = path
    return {"source": path, "edit_file": edit_path, "fname": fname, "ext": ext_l, "needs_reimport": needs_reimport}


def _cmd_asset_sync(payload):
    edit_path = payload["edit_file"]
    fname = payload["fname"]
    ext_l = payload["ext"]
    stem = os.path.splitext(fname)[0]
    if payload.get("needs_reimport"):
        import_from_png(edit_path, fname, target_type=ext_l)
    elif ext_l == "png" and resolve_override_file(stem, exts=["tis"]):
        sync_area_graphics(stem)
    else:
        rebuild_key()
    return {"ok": True}


def _cmd_bp_list(_payload):
    return {
        "creatures": list_creatures(),
        "items": list_items(),
        "spells": list_spells(),
        "stores": list_stores(),
        "worldmap": read_worldmap(),
        "tables": list_tables(include_ids=True),
        "areas": list_areas(),
    }


def _cmd_table_load(payload):
    p = resolve_override_file(payload["name"], exts=["2da", "ids"])
    hdr, cols, rows = _parse_2da(p)
    return {"path": p, "header": hdr, "cols": cols, "rows": [{"name": r, "vals": v} for r, v in rows]}


def _cmd_table_save(payload):
    p = payload["path"]
    rows = [(r["name"], r["vals"]) for r in payload["rows"]]
    _write_2da(p, payload["header"], payload["cols"], rows)
    rebuild_key()
    return {"ok": True}


def _cmd_tlk_list(payload):
    _, entries = read_tlk()
    q = (payload.get("search") or "").strip().lower()
    out = [{"strref": i, "text": e["text"], "sound": e.get("sound", "")} for i, e in enumerate(entries) if (not q or q in e["text"].lower())]
    return {"total": len(entries), "entries": out}


def _cmd_view_mode_get(_payload):
    proj, path = load_project()
    wv = proj.get("world_view", {})
    dv = proj.get("dialog_view", {})
    ts = proj.get("title_screen", {})
    opt = proj.get("options_defaults", {})
    return {
        "project": proj,
        "path": path or "",
        "world_view": wv,
        "dialog_view": dv,
        "title_screen": ts,
        "options_defaults": opt,
        "ui_layout": proj.get("ui_layout", {}),
        "hud_plate_file": resolve_override_file(wv.get("hud_plate", "purple"), exts=["png"]) or "",
        "scene_plate_file": resolve_override_file(dv.get("scene_plate", "dlgscene"), exts=["png"]) or "",
        "title_plate_file": resolve_override_file(ts.get("background", "startwin"), exts=["png"]) or "",
        "portrait_file": resolve_override_file(wv.get("primary_portrait", "portr1L"), exts=["png"]) or "",
        "scene_plates": _read_sceneplt(),
    }


def _cmd_view_mode_set(payload):
    proj, path = load_project()
    for key in ("world_view", "dialog_view", "title_screen", "options_defaults", "ui_layout"):
        if key in payload:
            proj[key] = payload[key]
    if "scene_plates" in payload:
        _write_sceneplt(payload["scene_plates"])
    save_project(proj, proj_path=path, sync_assets=True, activate=True, update_start_tables=False)
    return {"ok": True}


def _cmd_wizard_npc(payload):
    resref = payload["resref"].strip().lower()
    cre = update_creature(
        new_creature(resref, base=payload.get("base", "protagon"), long_name=payload.get("name", resref.title()), hp=int(payload.get("hp", 30)), dlg=resref.upper() if payload.get("create_dlg") else "", script=resref.upper() if payload.get("create_bcs") else "", portrait=payload.get("portrait", "portr1L"))["file"],
        stats={"str": int(payload.get("str", 12)), "dex": int(payload.get("dex", 12)), "con": int(payload.get("con", 12)), "int": int(payload.get("int", 10)), "wis": int(payload.get("wis", 10)), "cha": int(payload.get("cha", 10))},
        ac=int(payload.get("ac", 8)),
        thac0=int(payload.get("thac0", 18)),
        ea=int(payload.get("ea", 128)),
    )
    if payload.get("create_dlg"):
        new_dialog(resref, template=payload.get("dlg_template", "npc"))
    if payload.get("create_bcs"):
        new_script(resref, script_type="baf", template=payload.get("bcs_template", "npc"))
    if payload.get("place_in_area"):
        add_actor(
            payload["place_in_area"],
            payload.get("name", resref.title())[:30],
            resref.upper(),
            int(payload.get("x", 400)),
            int(payload.get("y", 400)),
            dlg=resref.upper() if payload.get("create_dlg") else "",
            script=resref.upper() if payload.get("create_bcs") else "",
        )
    active = load_project()[1]
    if active:
        sync_runtime_back_to_project(active)
    return {"ok": True, "creature": cre}


HANDLERS = {
    "palette": _cmd_palette,
    "key_rebuild": lambda _p: {"count": rebuild_key()[0]},
    "project_list": _cmd_project_list,
    "project_get": _cmd_project_get,
    "project_save": _cmd_project_save,
    "project_sync": lambda _p: {"ok": True, "synced_path": sync_if_active_project() or "", "key_count": rebuild_key()[0]},
    "project_activate": _cmd_project_activate,
    "project_create": _cmd_project_create,
    "module_validate": lambda _p: validate_module(),
    "module_search": lambda p: search_module(p.get("query", "")),
    "module_compile_all": lambda _p: compile_all_module(),
    "wizard_npc": _cmd_wizard_npc,
    "area_load": _cmd_area_load,
    "area_new": _cmd_area_new,
    "area_set_script": lambda p: set_area_script(p["area"], p["script"]),
    "area_set_actor": lambda p: set_actor(
        p["area"], p["actor"], pos=p.get("pos"), dlg=p.get("dlg"), script=p.get("script"), cre=p.get("cre"), new_name=p.get("new_name"), orientation=p.get("orientation")
    ),
    "area_add_actor": lambda p: add_actor(
        p["area"], p["name"], p["cre"], p["x"], p["y"], dlg=p.get("dlg", ""), script=p.get("script", "")
    ),
    "area_add_obj": lambda p: add_area_object(p["area"], p["kind"], p["obj"]),
    "area_save_obj": lambda p: save_area_object(p["area"], p["kind"], p["index"], p["obj"]),
    "area_delete_obj": lambda p: delete_area_object(p["area"], p["kind"], p["index"]),
    "area_save_spawn": _cmd_area_save_spawn,
    "area_place_party_start": _cmd_area_place_party_start,
    "area_set_start": _cmd_area_set_start,
    "area_paint_sr": _cmd_area_paint_sr,
    "area_paint_mask": _cmd_area_paint_mask,
    "area_sync_gfx": lambda p: {"ok": bool(sync_area_graphics(p["stem"]))},
    "area_resize_bg": lambda p: {
        "ok": bool(
            resize_area_background(
                p["stem"],
                cols=int(p["cols"]),
                rows=int(p["rows"]),
                mode=p.get("mode", "pad"),
            )
        )
    },
    "area_import_bg": lambda p: {
        "ok": bool(
            import_area_background(
                p["stem"],
                p["src"],
                target_cols=p.get("target_cols"),
                target_rows=p.get("target_rows"),
            )
        )
    },
    "dialog_list": _cmd_dialog_list,
    "dialog_load": _cmd_dialog_load,
    "dialog_save": _cmd_dialog_save,
    "dialog_new": _cmd_dialog_new,
    "dialog_compile_d": _cmd_dialog_compile_d,
    "script_list": _cmd_script_list,
    "script_project_symbols": lambda _p: _collect_script_project_symbols(),
    "script_load": _cmd_script_load,
    "script_save": _cmd_script_save,
    "script_validate": _cmd_script_validate,
    "script_new": _cmd_script_new,
    "asset_list": _cmd_asset_list,
    "asset_preview": _cmd_asset_preview,
    "asset_new": lambda p: {"file": os.path.basename(create_template_graphic(p["name"], kind=p["type"], size=p.get("size"))[0])},
    "asset_import": lambda p: {"file": os.path.basename(import_from_png(p["png"], p["target"], target_type=p.get("type"))[0])},
    "asset_gimp_prep": _cmd_asset_gimp_prep,
    "asset_sync": _cmd_asset_sync,
    "source_lib_list": lambda p: {
        "assets": list_engine_source_assets(
            profile=p.get("profile", "all"),
            ext=p.get("ext", "all"),
            query=p.get("query", ""),
        )
    },
    "source_lib_inspect": lambda p: inspect_engine_source_asset(p["rel_path"]),
    "source_lib_import": lambda p: import_engine_source_asset(p["rel_path"], target_name=p.get("target_name")),
    "source_lib_seed": lambda _p: seed_starter_engine_assets(),
    "bp_list": _cmd_bp_list,
    "cre_new": lambda p: new_creature(p["name"], base=p.get("base", "protagon"), long_name=p.get("long_name")),
    "cre_dup": lambda p: duplicate_creature(p["src"], p["dst"]),
    "cre_del": lambda p: delete_creature(p["file"]),
    "cre_save": lambda p: update_creature(
        p["file"],
        long_name=p.get("long_name"),
        hp=p.get("hp"),
        ac=p.get("ac"),
        thac0=p.get("thac0"),
        gold=p.get("gold"),
        xp_val=p.get("xp_val"),
        level=p.get("level"),
        stats=p.get("stats"),
        anim_id=p.get("anim_id"),
        ea=p.get("ea"),
        dlg=p.get("dlg"),
        script=p.get("script"),
        script_class=p.get("script_class"),
        script_general=p.get("script_general"),
        portrait=p.get("portrait"),
        script_name=p.get("script_name"),
        spells=p.get("spells"),
    ),
    "itm_new": lambda p: new_item(p["name"], base=p.get("base", "ruby"), item_name=p.get("item_name")),
    "itm_del": lambda p: delete_item(p["file"]),
    "itm_save": lambda p: update_item(
        p["file"],
        item_name=p.get("name"),
        unid_name=p.get("unid_name"),
        desc=p.get("desc"),
        price=p.get("price"),
        weight=p.get("weight"),
        icon=p.get("icon"),
        itype=p.get("type"),
        min_str=p.get("min_str"),
        lore=p.get("lore"),
        enchantment=p.get("enchantment"),
        max_stack=p.get("max_stack"),
        effects=p.get("effects"),
    ),
    "spl_new": lambda p: new_spell(
        p["name"],
        spell_name=p.get("spell_name"),
        desc=p.get("desc"),
        spell_type=p.get("spell_type", 4),
        level=p.get("level", 1),
        icon=p.get("icon", "RUBY32"),
    ),
    "spl_save": lambda p: update_spell(
        p["file"],
        spell_name=p.get("name"),
        desc=p.get("desc"),
        spell_type=p.get("spell_type", 4),
        level=p.get("level", 1),
        icon=p.get("icon", "RUBY32"),
        target=p.get("target", 5),
        sp_range=p.get("range", 30),
        cast_time=p.get("casting_time", 1),
        opcode=p.get("opcode", 17),
        param1=p.get("param1", 15),
        effects=p.get("effects"),
    ),
    "spl_del": lambda p: delete_spell(p["file"]),
    "sto_new": lambda p: new_store(
        p["name"],
        store_name=p.get("store_name"),
        stype=p.get("type", 0),
        items=p.get("items", []),
    ),
    "sto_save": lambda p: update_store(
        p["file"],
        store_name=p.get("name"),
        stype=p.get("type", 0),
        sell_markup=p.get("sell_markup", 120),
        buy_markup=p.get("buy_markup", 60),
        lore=p.get("lore", 10),
        id_price=p.get("id_price", 25),
        items=p.get("items"),
    ),
    "sto_del": lambda p: delete_store(p["file"]),
    "wmp_save": lambda p: update_worldmap_area(
        p["index"], p["resref"], long_name=p.get("long_name", ""), caption=p.get("caption", ""), x=p.get("x", 100), y=p.get("y", 100)
    ),
    "table_load": _cmd_table_load,
    "table_save": _cmd_table_save,
    "tlk_list": _cmd_tlk_list,
    "tlk_set": lambda p: {"strref": set_string(int(p["strref"]), p["text"])},
    "tlk_add": lambda p: {"strref": add_string(p["text"])},
    "view_mode_get": _cmd_view_mode_get,
    "view_mode_set": _cmd_view_mode_set,
    "history_undo": lambda _p: history_undo_op(),
    "history_redo": lambda _p: history_redo_op(),
    "history_status": lambda _p: get_history_status(),
}


def main():
    op = sys.argv[1]
    raw = sys.stdin.read().strip()
    payload = json.loads(raw) if raw else {}
    try:
        is_mut = op in OP_LABELS
        pre = begin_snapshot() if is_mut else None
        res = HANDLERS[op](payload)
        if is_mut and pre is not None:
            sync_if_active_project()
            hstat = commit_snapshot(pre, op)
            if isinstance(res, dict):
                res["_history"] = hstat
    except Exception as exc:
        sys.stderr.write(f"{exc}\n")
        sys.exit(1)
    print(json.dumps(res))


if __name__ == "__main__":
    main()
