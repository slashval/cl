#!/usr/bin/env python3
"""
Manifest-Driven Project Asset Builder & Validator for Chrome Tools & GemRB.

Reads existing `.clproj` manifests and project folders under `projects/` rather than
overwriting user work with hardcoded definitions:
  - Non-destructively ensures baseline `_engine_base` files exist for each project
  - Ensures startup tables (`startare.2da`, `startpos.2da`), `worldmap.wmp`, and missing UI/map assets
    are derived directly from each project's `.clproj` manifest
  - Batch-compiles `.baf` / `.d` sources present in each project's `override/source/`
  - Rebuilds `chitin.key` and syncs the runtime back cleanly
"""

import argparse
import json
import os
import shutil
import sys
from glob import glob

TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if TOOLS_DIR not in sys.path:
    sys.path.insert(0, TOOLS_DIR)

from cl_toolkit import OVERRIDE_DIR, SOURCE_DIR
from cl_toolkit.bcs_mgr import compile_script
from cl_toolkit.dlg_mgr import compile_dialog
from cl_toolkit.gfx_mgr import sync_area_graphics
from cl_toolkit.key_mgr import rebuild_key
from cl_toolkit.project_mgr import (
    ENGINE_BASE_DIR,
    PROJECTS_DIR,
    _write_area_startup_tables,
    activate_project,
    create_project,
    default_project_manifest,
    generate_blank_area,
    generate_ui_plate,
    get_active_project_path,
    sync_runtime_back_to_project,
    update_worldmap_start_area,
)


def _fill_missing_engine_base(proj_ovr, proj_dir):
    """Copy only missing engine-base files into a project directory without overwriting edits."""
    os.makedirs(proj_ovr, exist_ok=True)
    os.makedirs(os.path.join(proj_ovr, "source"), exist_ok=True)
    base_ovr = os.path.join(ENGINE_BASE_DIR, "override")
    if os.path.isdir(base_ovr):
        for fn in os.listdir(base_ovr):
            sp = os.path.join(base_ovr, fn)
            dp = os.path.join(proj_ovr, fn)
            if os.path.isfile(sp) and not os.path.exists(dp):
                shutil.copy2(sp, dp)
    base_tlk = os.path.join(ENGINE_BASE_DIR, "dialog.tlk")
    proj_tlk = os.path.join(proj_dir, "dialog.tlk")
    if os.path.exists(base_tlk) and not os.path.exists(proj_tlk):
        shutil.copy2(base_tlk, proj_tlk)


def _has_override_file(ovr_dir, stem, exts):
    if not stem or not os.path.isdir(ovr_dir):
        return False
    want = {f"{stem.lower()}.{e.lower().lstrip('.')}" for e in exts}
    return any(fn.lower() in want for fn in os.listdir(ovr_dir))


def rebuild_project_from_manifest(proj_file):
    """Sync missing derived assets and compile scripts/dialogs using ONLY the project's files & `.clproj`."""
    with open(proj_file, "r", encoding="utf-8") as f:
        manifest = json.load(f)

    proj_id = manifest.get("id") or os.path.splitext(os.path.basename(proj_file))[0]
    title = manifest.get("title") or proj_id
    subtitle = manifest.get("subtitle") or "Modular GemRB Module"
    eng = manifest.get("engine") or {}
    ts = manifest.get("title_screen") or {}
    wv = manifest.get("world_view") or {}
    dv = manifest.get("dialog_view") or {}

    width = int(eng.get("width", 800))
    height = int(eng.get("height", 600))
    start_area = (eng.get("start_area") or "AR0001").strip().upper()
    start_x = int(eng.get("start_x", 400))
    start_y = int(eng.get("start_y", 300))

    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")
    _fill_missing_engine_base(proj_ovr, proj_dir)

    # Ensure start area exists (create blank only if missing completely)
    ar_stem = start_area.lower()
    if not _has_override_file(proj_ovr, ar_stem, ["are"]):
        generate_blank_area(
            ar_stem,
            cols=20,
            rows=15,
            title=f"{title} ({start_area})",
            area_script=start_area,
            theme="grid",
            dest_dir=proj_ovr,
            update_start_tables=False,
        )
    elif _has_override_file(proj_ovr, ar_stem, ["png"]) and not _has_override_file(proj_ovr, ar_stem, ["tis"]):
        # Derive missing TIS/MOS/WED/masks from user's PNG in active runtime
        pass

    # Generate only missing UI plates from manifest names/titles
    plates = [
        ((ts.get("background") or "startwin").strip(), title, subtitle, width, height, (95, 175, 225)),
        ((wv.get("hud_plate") or "purple").strip(), f"{title} — HUD Frame", "WORLD VIEW", 800, 240, (95, 175, 225)),
        ((dv.get("scene_plate") or "dlgscene").strip(), f"{title} — DIALOG VIEW", "Customizable Scene Plate", 736, 284, (95, 175, 225)),
        ((wv.get("primary_portrait") or "portr1L").strip(), (manifest.get("party") or [{}])[0].get("name") or title, "PORTRAIT", 210, 330, (95, 175, 225)),
    ]
    for stem, hdr, sub, pw, ph, acc in plates:
        if stem and not _has_override_file(proj_ovr, stem, ["png", "mos"]):
            generate_ui_plate(os.path.join(proj_ovr, f"{stem.lower()}.png"), hdr, sub, w=pw, h=ph, accent=acc)

    # Ensure startup tables exist (without overwriting customized party positions if startpos already exists & matches)
    if not _has_override_file(proj_ovr, "startare", ["2da"]) or not _has_override_file(proj_ovr, "startpos", ["2da"]):
        _write_area_startup_tables(proj_ovr, start_area, start_x, start_y)
    wmp_p = os.path.join(proj_ovr, "worldmap.wmp")
    if os.path.exists(wmp_p):
        update_worldmap_start_area(wmp_p, start_area)

    # Activate project, compile its sources, rebuild missing area TIS/MOS from PNGs, rebuild chitin.key, and sync back
    activate_project(proj_file, save_previous=False)
    for fn in sorted(os.listdir(OVERRIDE_DIR)):
        if fn.lower().endswith(".png"):
            st = os.path.splitext(fn)[0].lower()
            if _has_override_file(OVERRIDE_DIR, st, ["are"]) and not _has_override_file(OVERRIDE_DIR, st, ["tis"]):
                sync_area_graphics(st)
    if os.path.isdir(SOURCE_DIR):
        for fn in sorted(os.listdir(SOURCE_DIR)):
            fp = os.path.join(SOURCE_DIR, fn)
            if fn.lower().endswith(".baf"):
                compile_script(fp)
            elif fn.lower().endswith(".d"):
                compile_dialog(fp)
    rebuild_key()
    sync_runtime_back_to_project(proj_file)
    return proj_file


def discover_project_files():
    os.makedirs(PROJECTS_DIR, exist_ok=True)
    return sorted(glob(os.path.join(PROJECTS_DIR, "*.clproj")))


def ensure_default_blank_template():
    blank_file = os.path.join(PROJECTS_DIR, "blank_template.clproj")
    if os.path.exists(blank_file):
        return blank_file
    create_project(
        "blank_template",
        "Blank Template",
        subtitle="Clean Modular Infinity Engine Starter",
        author="Template",
        start_area="AR0001",
        cols=20,
        rows=15,
        width=800,
        height=600,
        theme="grid",
        protag_name="Adventurer",
    )
    return blank_file


def main():
    parser = argparse.ArgumentParser(description="Non-destructively sync and compile Chrome Tools projects from their .clproj files.")
    parser.add_argument("--all-projects", "--sync-projects", action="store_true", dest="sync_all", help="Compile & sync derived assets for all existing projects under projects/.")
    parser.add_argument("--project", help="Rebuild derived assets for a single .clproj filename or project ID.")
    parser.add_argument("--bootstrap-blank", action="store_true", help="Create projects/blank_template.clproj if no projects exist.")
    args = parser.parse_args()

    os.makedirs(PROJECTS_DIR, exist_ok=True)
    prev_active = get_active_project_path()

    if args.bootstrap_blank and not discover_project_files():
        p = ensure_default_blank_template()
        print("Bootstrapped:", p)
        return

    if args.project:
        cand = args.project
        if not os.path.exists(cand):
            cand = os.path.join(PROJECTS_DIR, cand if cand.endswith(".clproj") else f"{cand}.clproj")
        if not os.path.exists(cand):
            raise FileNotFoundError(f"Project manifest not found: {args.project}")
        p = rebuild_project_from_manifest(cand)
        print("Synced from manifest:", p)
        return

    proj_files = discover_project_files()
    if not proj_files:
        proj_files = [ensure_default_blank_template()]
    built = [rebuild_project_from_manifest(p) for p in proj_files]
    if prev_active and os.path.exists(prev_active):
        activate_project(prev_active, save_previous=False)
    print(f"Synced {len(built)} projects from disk manifests:", ", ".join(os.path.basename(x) for x in built))


if __name__ == "__main__":
    main()
