#!/usr/bin/env python3
"""
Deterministic Modular Project Builder for Chrome Tools & GemRB.

Builds and packages three self-contained Infinity Engine projects under projects/:
  1. blank_template.clproj  - Clean Blank Starting Template (dynamically generated AR0001)
  2. myfirstgame.clproj     - Complete Playable RPG & Production Tutorial (AR0200 & AR0201)
  3. scl.clproj             - Supernatural: Chrome Lamented (AR0100 & AR0110)

All visual assets are strictly programmer/dev-grid placeholders.
"""

import argparse
import os
import shutil
import struct
import sys
from PIL import Image, ImageDraw

TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if TOOLS_DIR not in sys.path:
    sys.path.insert(0, TOOLS_DIR)

from cl_toolkit import GAME_DIR, OVERRIDE_DIR, ROOT_DIR, SOURCE_DIR, TLK_PATH
from cl_toolkit.area_mgr import add_actor, add_area_object, set_area_script
from cl_toolkit.bcs_mgr import compile_script
from cl_toolkit.blueprint_mgr import new_creature, new_item, new_spell, new_store, update_creature
from cl_toolkit.dlg_mgr import compile_d_text_to_file as compile_d_text
from cl_toolkit.project_mgr import (
    ENGINE_BASE_DIR,
    PROJECTS_DIR,
    _load_font,
    _write_area_startup_tables,
    activate_project,
    default_project_manifest,
    generate_blank_area,
    generate_ui_plate,
    save_project,
    sync_runtime_back_to_project,
    update_worldmap_start_area,
)
from cl_toolkit.tlk_mgr import add_string, read_tlk, write_tlk


def _copy_engine_base_to_dir(proj_ovr, proj_dir):
    os.makedirs(proj_ovr, exist_ok=True)
    os.makedirs(os.path.join(proj_ovr, "source"), exist_ok=True)
    base_ovr = os.path.join(ENGINE_BASE_DIR, "override")
    if os.path.isdir(base_ovr):
        for fn in os.listdir(base_ovr):
            sp = os.path.join(base_ovr, fn)
            if os.path.isfile(sp):
                shutil.copy2(sp, os.path.join(proj_ovr, fn))
    base_tlk = os.path.join(ENGINE_BASE_DIR, "dialog.tlk")
    if os.path.exists(base_tlk):
        shutil.copy2(base_tlk, os.path.join(proj_dir, "dialog.tlk"))


def build_blank_template():
    """Build clean Blank Starter Template project (projects/blank_template.clproj)."""
    proj_id = "blank_template"
    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")
    shutil.rmtree(proj_dir, ignore_errors=True)
    _copy_engine_base_to_dir(proj_ovr, proj_dir)

    generate_blank_area(
        "ar0001",
        cols=20,
        rows=15,
        title="Blank Starter Area (AR0001)",
        area_script="AR0001",
        theme="grid",
        dest_dir=proj_ovr,
        update_start_tables=True,
    )
    update_worldmap_start_area(os.path.join(proj_ovr, "worldmap.wmp"), "AR0001")
    generate_ui_plate(os.path.join(proj_ovr, "startwin.png"), "Blank Module Template", "Clean Starting Project — Replace with Custom Title Screen", 800, 600)
    generate_ui_plate(os.path.join(proj_ovr, "purple.png"), "WORLD VIEW HUD Frame", "Customizable Bottom Interface Strip", 800, 240)
    generate_ui_plate(os.path.join(proj_ovr, "dlgscene.png"), "DIALOG VIEW Scene Plate", "Replace or Edit in GIMP", 736, 284)
    generate_ui_plate(os.path.join(proj_ovr, "portr1L.png"), "PROTAGONIST", "PORTRAIT SLOT 1", 210, 330)

    with open(os.path.join(proj_ovr, "source", "ar0001.baf"), "w", encoding="utf-8") as f:
        f.write(
            "// Blank Area Script Template\n"
            "IF\n\tOnCreation()\nTHEN\n\tRESPONSE #100\n"
            '\t\tSetGlobal("MODULE_STARTED","GLOBAL",1)\nEND\n'
        )

    manifest = default_project_manifest(
        proj_id,
        "Blank Template",
        subtitle="Clean Modular Infinity Engine Starter",
        author="Template",
        start_area="AR0001",
        w=800,
        h=600,
    )
    manifest["engine"]["skip_title"] = False
    proj_file = os.path.join(PROJECTS_DIR, f"{proj_id}.clproj")
    with open(proj_file, "w", encoding="utf-8") as f:
        import json
        json.dump(manifest, f, indent=2)

    activate_project(proj_file, save_previous=False)
    compile_script(os.path.join(SOURCE_DIR, "ar0001.baf"))
    add_area_object("ar0001.are", "note", {"x": 640, "y": 480, "text": "Center Starting Point (AR0001)", "color": 0})
    sync_runtime_back_to_project(proj_file)
    return proj_file


def _draw_scl_blockout_graphics(dest_ovr):
    """Render clean placeholder dev-grid plates for S:CL without modifying core template logic."""
    f_title = _load_font(20)
    f_zone = _load_font(14)
    f_small = _load_font(12)

    # AR0100 custom crossroads wireframe overlay on 1600x1152
    res = generate_blank_area("ar0100", cols=25, rows=18, title="Supernatural: Chrome Lamented — Crossroads (AR0100)", area_script="AR0100", theme="urban", dest_dir=dest_ovr, update_start_tables=True)
    with Image.open(res["png"]) as src:
        img = src.convert("RGB")
    d = ImageDraw.Draw(img)
    # Street & left house / right motel / Impala prop blockouts
    d.rectangle([96, 160, 448, 480], fill=(54, 40, 46), outline=(220, 110, 120), width=2)
    d.text((135, 300), "[BLOCKOUT: 2-STORY HOUSE]", fill=(255, 195, 200), font=f_zone)
    d.rectangle([1152, 160, 1504, 480], fill=(42, 46, 64), outline=(115, 155, 235), width=2)
    d.text((1190, 300), "[BLOCKOUT: ROADSIDE MOTEL]", fill=(195, 220, 255), font=f_zone)
    d.rectangle([880, 416, 1088, 528], fill=(62, 54, 34), outline=(240, 195, 75), width=2)
    d.text((905, 462), "[PROP: '67 IMPALA]", fill=(255, 235, 160), font=f_small)
    img.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(res["png"])

    # UI plates
    generate_ui_plate(os.path.join(dest_ovr, "startwin.png"), "SUPERNATURAL: CHROME LAMENTED", "Modern Dark-Mystery GemRB Module", 800, 600, accent=(230, 180, 80))
    generate_ui_plate(os.path.join(dest_ovr, "purple.png"), "WORLD VIEW // CROSSROADS HUD", "DEAN & SAM LIFE / GUTS GAUGE STRIP", 800, 240, accent=(230, 180, 80))
    generate_ui_plate(os.path.join(dest_ovr, "dlgscene.png"), "'67 IMPALA — DIALOG VIEW", "Driver: Dean Winchester  |  Roadside Scene Frame", 736, 284, accent=(230, 180, 80))
    generate_ui_plate(os.path.join(dest_ovr, "deanport.png"), "DEAN WINCHESTER", "HUNTER  |  SLOT 1", 210, 330, accent=(230, 180, 80))
    generate_ui_plate(os.path.join(dest_ovr, "samport.png"), "SAM WINCHESTER", "HUNTER  |  SLOT 2", 210, 330, accent=(100, 195, 240))
    generate_ui_plate(os.path.join(dest_ovr, "portr1L.png"), "DEAN WINCHESTER", "PROTAGONIST", 210, 330, accent=(230, 180, 80))


def build_scl_project():
    """Package and optimize projects/scl.clproj onto the modular project & WORLD/DIALOG VIEW system."""
    proj_id = "scl"
    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")

    # Preserve existing AR0110 / riddler / scripts if present in either game/override or projects/scl/override
    preserved = {}
    for src_dir in (proj_ovr, OVERRIDE_DIR):
        if not os.path.isdir(src_dir):
            continue
        for fn in os.listdir(src_dir):
            low = fn.lower()
            if any(low.startswith(p) for p in ("ar0110", "riddler", "cav0end", "scene01", "randw")) and os.path.isfile(os.path.join(src_dir, fn)):
                if fn not in preserved:
                    preserved[fn] = open(os.path.join(src_dir, fn), "rb").read()

    shutil.rmtree(proj_dir, ignore_errors=True)
    _copy_engine_base_to_dir(proj_ovr, proj_dir)
    for fn, blob in preserved.items():
        with open(os.path.join(proj_ovr, fn), "wb") as f:
            f.write(blob)

    _draw_scl_blockout_graphics(proj_ovr)
    _write_area_startup_tables(proj_ovr, "AR0100", 740, 580)
    update_worldmap_start_area(os.path.join(proj_ovr, "worldmap.wmp"), "AR0100")

    manifest = {
        "schema_version": 1,
        "id": "scl",
        "title": "Supernatural: Chrome Lamented",
        "subtitle": "Classic Infinity Engine Road-Mystery RPG",
        "author": "Chrome Lamented Team",
        "version": "0.2.0",
        "engine": {
            "width": 800,
            "height": 600,
            "fullscreen": False,
            "skip_title": True,
            "theme_music": "theme.mus",
            "start_area": "AR0100",
            "start_x": 740,
            "start_y": 580,
        },
        "title_screen": {
            "background": "startwin",
            "new_game_label": "Enter Crossroads",
            "allow_custom_name": True,
            "default_name": "Dean Winchester",
            "guide_title": "Supernatural: Chrome Lamented — Field Notes",
            "guide_text": "Investigate Crossroads Area AR0100 with Dean and Sam Winchester.\nUse WORLD VIEW to explore and press (D) for DIALOG VIEW.",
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
            {"slot": 1, "cre": "protagon", "name": "Dean Winchester", "sound": "male001", "str": 14, "portrait": "deanport"},
            {"slot": 2, "cre": "protagon", "name": "Sam Winchester", "sound": "male001", "str": 13, "portrait": "samport"},
        ],
        "variables": [
            {"name": "DEAN_LIFE", "label": "Dean LIFE", "initial": 100, "min": 0, "max": 100},
            {"name": "DEAN_GUTS", "label": "Dean GUTS", "initial": 85, "min": 0, "max": 100},
            {"name": "SAM_LIFE", "label": "Sam LIFE", "initial": 100, "min": 0, "max": 100},
            {"name": "SAM_GUTS", "label": "Sam GUTS", "initial": 90, "min": 0, "max": 100},
            {"name": "IMPALA_ODO", "label": "Miles", "initial": 6720, "min": 0, "max": 999999},
        ],
        "world_view": {
            "banner": "Supernatural: Chrome Lamented // Crossroads (AR0100)",
            "hud_plate": "purple",
            "primary_portrait": "deanport",
            "gauges": ["DEAN_LIFE", "DEAN_GUTS", "SAM_GUTS", "IMPALA_ODO"],
            "action_label": "Impala Scene (Dialog)",
        },
        "dialog_view": {
            "dialog_mode": "cinematic",
            "title": "Supernatural: Chrome Lamented — DIALOG VIEW",
            "scene_plate": "dlgscene",
            "window": {
                "center_on_screen": True,
                "x": 60, "y": 16, "w": 720, "h": 420,
                "bg_r": 12, "bg_g": 16, "bg_b": 22, "bg_a": 244,
                "speaker_r": 255, "speaker_g": 220, "speaker_b": 120,
                "text_r": 232, "text_g": 238, "text_b": 246,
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

    proj_file = os.path.join(PROJECTS_DIR, f"{proj_id}.clproj")
    with open(proj_file, "w", encoding="utf-8") as f:
        import json
        json.dump(manifest, f, indent=2)

    activate_project(proj_file, save_previous=False)
    with open(os.path.join(SOURCE_DIR, "ar0100.baf"), "w", encoding="utf-8") as f:
        f.write(
            "IF\n\tOnCreation()\nTHEN\n\tRESPONSE #100\n"
            '\t\tSetGlobal("CrossroadsEntered","GLOBAL",1)\nEND\n'
        )
    compile_script(os.path.join(SOURCE_DIR, "ar0100.baf"))
    if os.path.exists(os.path.join(OVERRIDE_DIR, "riddler.cre")):
        add_actor("ar0100.are", "Crossroads Guide", "RIDDLER", 850, 743, dlg="RIDDLER", script="")
    add_area_object("ar0100.are", "note", {"x": 850, "y": 743, "text": "Crossroads Intersection", "color": 1})
    sync_runtime_back_to_project(proj_file)
    return proj_file


def build_myfirstgame_project():
    """
    Build projects/myfirstgame.clproj: a complete, playable starter RPG & tutorial module
    with Title Screen, Options Menu, two linked areas (AR0200 Courtyard & AR0201 Sunken Vault),
    Mentor NPC, Merchant Store, Vault Guardian, Locked Chest & Pedestal Containers, Doors,
    InfoPoints, Travel Triggers, Spells, Items, BAF Scripts, Dialogs, WORLD VIEW & DIALOG VIEW.
    """
    proj_id = "myfirstgame"
    proj_dir = os.path.join(PROJECTS_DIR, proj_id)
    proj_ovr = os.path.join(proj_dir, "override")
    shutil.rmtree(proj_dir, ignore_errors=True)
    _copy_engine_base_to_dir(proj_ovr, proj_dir)

    # Generate AR0200 (Wayfarer's Courtyard) and AR0201 (The Sunken Vault)
    a1 = generate_blank_area("ar0200", cols=20, rows=15, title="Wayfarer's Courtyard (AR0200)", area_script="AR0200", theme="courtyard", dest_dir=proj_ovr, update_start_tables=True)
    a2 = generate_blank_area("ar0201", cols=16, rows=12, title="The Sunken Vault (AR0201)", area_script="AR0201", theme="dungeon", dest_dir=proj_ovr, update_start_tables=False)

    # Draw crisp zone blockouts on AR0200 & AR0201 PNGs for visual clarity
    f_lbl = _load_font(13)
    with Image.open(a1["png"]) as src:
        img1 = src.convert("RGB")
    d1 = ImageDraw.Draw(img1)
    d1.rectangle([480, 96, 800, 190], fill=(34, 48, 62), outline=(140, 210, 255), width=2)
    d1.text((535, 134), "[NORTH GATE -> SUNKEN VAULT (AR0201)]", fill=(200, 240, 255), font=f_lbl)
    d1.rectangle([180, 340, 420, 560], fill=(38, 52, 42), outline=(120, 220, 150), width=2)
    d1.text((225, 440), "[MENTOR COURTYARD]", fill=(200, 255, 220), font=f_lbl)
    d1.rectangle([860, 340, 1120, 560], fill=(54, 46, 34), outline=(240, 195, 90), width=2)
    d1.text((905, 440), "[MERCHANT PAVILION]", fill=(255, 235, 175), font=f_lbl)
    img1.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(a1["png"])

    with Image.open(a2["png"]) as src:
        img2 = src.convert("RGB")
    d2 = ImageDraw.Draw(img2)
    d2.rectangle([420, 240, 620, 380], fill=(54, 42, 68), outline=(210, 165, 255), width=2)
    d2.text((445, 302), "[RELIC SANCTUM]", fill=(235, 210, 255), font=f_lbl)
    img2.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(a2["png"])

    generate_ui_plate(os.path.join(proj_ovr, "startwin.png"), "MY FIRST GAME: ECHOES OF THE COURTYARD", "Interactive RPG Tutorial Module // Built in Chrome Tools", 800, 600, accent=(110, 215, 165))
    generate_ui_plate(os.path.join(proj_ovr, "purple.png"), "WORLD VIEW // MY FIRST GAME", "COURAGE | GOLD | QUEST STEP | QUICK ACTIONS", 800, 240, accent=(110, 215, 165))
    generate_ui_plate(os.path.join(proj_ovr, "dlgscene.png"), "ELDER VANCE — DIALOG VIEW", "Wayfarer's Courtyard Counseling Alcove", 736, 284, accent=(110, 215, 165))
    generate_ui_plate(os.path.join(proj_ovr, "port1.png"), "ARIA (PROTAGONIST)", "ADVENTURER  |  SLOT 1", 210, 330, accent=(110, 215, 165))
    generate_ui_plate(os.path.join(proj_ovr, "port2.png"), "ROWAN (ALLY)", "SCOUT  |  SLOT 2", 210, 330, accent=(120, 190, 250))

    manifest = {
        "schema_version": 1,
        "id": "myfirstgame",
        "title": "My First Game: Echoes of the Courtyard",
        "subtitle": "Complete RPG Starter & Chrome Tools Tutorial",
        "author": "Chrome Tools Starter",
        "version": "1.0.0",
        "engine": {
            "width": 800,
            "height": 600,
            "fullscreen": False,
            "skip_title": False,
            "theme_music": "theme.mus",
            "start_area": "AR0200",
            "start_x": 640,
            "start_y": 540,
        },
        "title_screen": {
            "background": "startwin",
            "new_game_label": "Begin Adventure",
            "allow_custom_name": True,
            "default_name": "Aria",
            "guide_title": "My First Game — Player & Modder Guide",
            "guide_text": (
                "Welcome to MY FIRST GAME: ECHOES OF THE COURTYARD!\n\n"
                "OBJECTIVE:\n"
                "1. Speak with Elder Vance in the Courtyard (AR0200) to accept the Archivist Signet quest.\n"
                "2. Check the Supply Chest for the Vault Iron Key, or trade with Quartermaster Vera.\n"
                "3. Enter the North Gate into The Sunken Vault (AR0201) and recover the Archivist's Signet.\n"
                "4. Return to Elder Vance or test choices in DIALOG VIEW (press D).\n\n"
                "CHROME TOOLS TUTORIAL:\n"
                "Open projects/myfirstgame.clproj in Chrome Tools to edit every area, container, door, store, spell, script, and dialog."
            ),
        },
        "options_defaults": {
            "difficulty": 2,
            "subtitles": True,
            "mouse_scroll": 36,
            "tooltip_delay": 500,
            "brightness": 22,
            "contrast": 1,
            "audio_enabled": True,
        },
        "party": [
            {"slot": 1, "cre": "protagon", "name": "Aria", "sound": "male001", "str": 14, "portrait": "port1"},
            {"slot": 2, "cre": "protagon", "name": "Rowan", "sound": "male001", "str": 13, "portrait": "port2"},
        ],
        "variables": [
            {"name": "COURAGE", "label": "Courage", "initial": 50, "min": 0, "max": 100},
            {"name": "GOLD_COIN", "label": "Gold", "initial": 150, "min": 0, "max": 99999},
            {"name": "QUEST_STEP", "label": "Quest", "initial": 0, "min": 0, "max": 3},
        ],
        "world_view": {
            "banner": "My First Game // Wayfarer's Courtyard (AR0200)",
            "hud_plate": "purple",
            "primary_portrait": "port1",
            "gauges": ["COURAGE", "GOLD_COIN", "QUEST_STEP"],
            "action_label": "Dialog View",
        },
        "dialog_view": {
            "dialog_mode": "cinematic",
            "title": "My First Game — DIALOG VIEW",
            "scene_plate": "dlgscene",
            "window": {
                "center_on_screen": True,
                "x": 60, "y": 16, "w": 720, "h": 420,
                "bg_r": 12, "bg_g": 16, "bg_b": 22, "bg_a": 244,
                "speaker_r": 255, "speaker_g": 220, "speaker_b": 120,
                "text_r": 232, "text_g": 238, "text_b": 246,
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

    proj_file = os.path.join(PROJECTS_DIR, f"{proj_id}.clproj")
    with open(proj_file, "w", encoding="utf-8") as f:
        import json
        json.dump(manifest, f, indent=2)

    activate_project(proj_file, save_previous=False)
    update_worldmap_start_area(os.path.join(OVERRIDE_DIR, "worldmap.wmp"), "AR0200")

    # Build Items
    new_item("ironkey", base="ruby", item_name="Vault Iron Key", desc="Unlocks the northern Courtyard Vault gate and chest.", price=5, weight=1, icon="ruby32")
    new_item("healpot", base="ruby", item_name="Healing Draught", desc="Restores vitality during exploration.", price=35, weight=1, icon="ruby32")
    new_item("signet", base="ruby", item_name="Archivist's Signet", desc="Ancient courtyard relic sought by Elder Vance.", price=250, weight=1, icon="ruby32")
    new_item("lantern", base="ruby", item_name="Watchman's Lantern", desc="Wards off shadows inside the Sunken Vault.", price=45, weight=2, icon="ruby32")

    # Build Spell & Merchant Store
    new_spell("heal01", spell_name="Sanctuary Mend", desc="Mends wounds of a single ally.", spell_type=4, level=1, icon="RUBY32", target=5, sp_range=30, cast_time=1, opcode=17, param1=18)
    new_store("verasto", store_name="Vera's Courtyard Outfitter", stype=0, sell_markup=110, buy_markup=60, items=[
        {"resref": "healpot", "stock": 5, "infinite": True},
        {"resref": "lantern", "stock": 2, "infinite": False},
        {"resref": "ruby", "stock": 3, "infinite": False},
    ])

    # Build Creatures
    new_creature("elder", base="protagon", long_name="Elder Vance", hp=35, dlg="ELDER", script="", portrait="port1")
    new_creature("vera", base="protagon", long_name="Quartermaster Vera", hp=30, dlg="VERA", script="", portrait="port2")
    new_creature("guard01", base="protagon", long_name="Vault Warden", hp=45, dlg="GUARD01", script="GUARD01", portrait="port1")

    # Build Dialogs (.d -> .dlg)
    compile_d_text(
        """BEGIN ~ELDER~ 7
IF ~Global("QUEST_STEP","GLOBAL",0)~ THEN BEGIN 0
  SAY ~Greetings, Aria! The ancient Archivist's Signet is locked within the Sunken Vault to the north.~
  IF ~~ THEN REPLY ~We will recover the Signet right away.~ DO ~SetGlobal("QUEST_STEP","GLOBAL",1)~ JOURNAL ~Elder Vance asked us to retrieve the Archivist's Signet from AR0201.~ EXIT
  IF ~~ THEN REPLY ~Where can we find a key for the Vault?~ DO ~SetGlobal("QUEST_STEP","GLOBAL",1)~ GOTO 1
END
IF ~Global("QUEST_STEP","GLOBAL",1)~ THEN BEGIN 1
  SAY ~Search the Courtyard Supply Chest nearby for the Iron Key, or speak with Vera at the east pavilion.~
  IF ~~ THEN REPLY ~Understood. Farewell for now.~ EXIT
END
IF ~PartyHasItem("signet")~ THEN BEGIN 2
  SAY ~You recovered the Archivist's Signet! The courtyard is safe thanks to your courage.~
  IF ~~ THEN REPLY ~Happy to help, Elder.~ DO ~SetGlobal("QUEST_STEP","GLOBAL",3) AddexperienceParty(250)~ JOURNAL ~Returned the Archivist's Signet to Elder Vance and completed My First Game!~ EXIT
END
""",
        "elder",
    )
    compile_d_text(
        """BEGIN ~VERA~ 7
IF ~True()~ THEN BEGIN 0
  SAY ~Need potions or a lantern before heading north into the Sunken Vault?~
  IF ~~ THEN REPLY ~Show me what you have for sale.~ DO ~StartStore("verasto",LastTalkedToBy)~ EXIT
  IF ~~ THEN REPLY ~Just browsing, thank you.~ EXIT
END
""",
        "vera",
    )
    compile_d_text(
        """BEGIN ~GUARD01~ 7
IF ~True()~ THEN BEGIN 0
  SAY ~Stay alert beyond the North Gate — the Sunken Vault holds the Signet pedestal.~
  IF ~~ THEN REPLY ~We are prepared.~ EXIT
END
""",
        "guard01",
    )

    # Build Scripts (.baf -> .bcs)
    with open(os.path.join(SOURCE_DIR, "ar0200.baf"), "w", encoding="utf-8") as f:
        f.write(
            "// Wayfarer's Courtyard Startup Script\n"
            "IF\n\tOnCreation()\nTHEN\n\tRESPONSE #100\n"
            '\t\tSetGlobal("COURTYARD_VISITED","GLOBAL",1)\n'
            "\t\tWeather(0)\nEND\n"
        )
    with open(os.path.join(SOURCE_DIR, "ar0201.baf"), "w", encoding="utf-8") as f:
        f.write(
            "// Sunken Vault Area Script\n"
            "IF\n\tOnCreation()\nTHEN\n\tRESPONSE #100\n"
            '\t\tSetGlobal("VAULT_DISCOVERED","GLOBAL",1)\nEND\n'
        )
    with open(os.path.join(SOURCE_DIR, "guard01.baf"), "w", encoding="utf-8") as f:
        f.write(
            "// Vault Warden AI Script\n"
            "IF\n\tSee(Player1)\n\tGlobal(\"GUARD01_GREETED\",\"GLOBAL\",0)\nTHEN\n\tRESPONSE #100\n"
            "\t\tSetGlobal(\"GUARD01_GREETED\",\"GLOBAL\",1)\n"
            "\t\tRandomTurn()\nEND\n"
        )
    compile_script(os.path.join(SOURCE_DIR, "ar0200.baf"))
    compile_script(os.path.join(SOURCE_DIR, "ar0201.baf"))
    compile_script(os.path.join(SOURCE_DIR, "guard01.baf"))

    # Populate AR0200 with ALL 8 ARE V1.0 object types!
    add_actor("ar0200.are", "Elder Vance", "ELDER", 310, 450, dlg="ELDER", script="")
    add_actor("ar0200.are", "Quartermaster Vera", "VERA", 990, 450, dlg="VERA", script="")
    add_actor("ar0200.are", "Vault Warden", "GUARD01", 640, 225, dlg="GUARD01", script="GUARD01")
    add_area_object("ar0200.are", "entrance", {"name": "FROM_VAULT", "x": 640, "y": 240, "face": 0})
    add_area_object("ar0200.are", "region", {"name": "to_vault", "type_id": 2, "x": 640, "y": 145, "w": 220, "h": 60, "dest": "AR0201", "entrance": "FROM_COURTYARD"})
    add_area_object("ar0200.are", "region", {"name": "Waystone Plaque", "type_id": 1, "x": 500, "y": 490, "w": 56, "h": 56, "info_text": "Carved Courtyard Waystone: North Gate -> The Sunken Vault (AR0201)."})
    add_area_object("ar0200.are", "container", {"name": "Supply Chest", "x": 400, "y": 530, "type_id": 2, "lock_diff": 0, "locked": False, "items": [{"resref": "IRONKEY", "charges": 1}, {"resref": "HEALPOT", "charges": 2}]})
    add_area_object("ar0200.are", "door", {"name": "North Gate", "door_id": "DOOR01", "x": 640, "y": 185, "locked": False, "key": "IRONKEY"})
    add_area_object("ar0200.are", "spawn", {"name": "Courtyard Patrol", "x": 820, "y": 660, "creatures": ["RABBIT"], "frequency": 40, "max_creatures": 1})
    add_area_object("ar0200.are", "ambient", {"name": "Courtyard Wind", "x": 640, "y": 480, "radius": 500, "volume": 65, "wav": "AMB_D18"})
    add_area_object("ar0200.are", "animation", {"name": "Waystone Portal Swirl", "x": 640, "y": 150, "bam": "SWIRL"})
    add_area_object("ar0200.are", "note", {"x": 310, "y": 450, "text": "Elder Vance (Quest Start)", "color": 0})
    add_area_object("ar0200.are", "note", {"x": 990, "y": 450, "text": "Quartermaster Vera (Store)", "color": 2})

    # Populate AR0201 (The Sunken Vault)
    add_area_object("ar0201.are", "entrance", {"name": "FROM_COURTYARD", "x": 512, "y": 580, "face": 8})
    add_area_object("ar0201.are", "region", {"name": "to_courtyard", "type_id": 2, "x": 512, "y": 670, "w": 180, "h": 56, "dest": "AR0200", "entrance": "FROM_VAULT"})
    add_area_object("ar0201.are", "container", {"name": "Relic Pedestal", "x": 512, "y": 310, "type_id": 12, "lock_diff": 20, "locked": False, "key": "IRONKEY", "items": [{"resref": "SIGNET", "charges": 1}]})
    add_area_object("ar0201.are", "note", {"x": 512, "y": 310, "text": "Archivist's Signet Pedestal", "color": 3})

    sync_runtime_back_to_project(proj_file)
    return proj_file


def main():
    parser = argparse.ArgumentParser(description="Build modular Chrome Tools projects.")
    parser.add_argument("--all-projects", action="store_true", help="Build blank_template, scl, and myfirstgame projects.")
    parser.add_argument("--project", choices=["blank", "scl", "myfirstgame"], help="Build a single project.")
    args = parser.parse_args()

    os.makedirs(PROJECTS_DIR, exist_ok=True)
    if args.project == "blank":
        p = build_blank_template()
        print("Built:", p)
    elif args.project == "scl":
        p = build_scl_project()
        print("Built:", p)
    elif args.project == "myfirstgame":
        p = build_myfirstgame_project()
        print("Built:", p)
    else:
        p1 = build_blank_template()
        p2 = build_scl_project()
        p3 = build_myfirstgame_project()
        activate_project(p3, save_previous=False)
        print("Built all 3 projects:", p1, p2, p3)


if __name__ == "__main__":
    main()
