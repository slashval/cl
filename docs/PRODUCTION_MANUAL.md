# Chrome Tools & cl-tool Game Production Manual {#production_manual}

**Chrome Tools** (`chrome-tools`) and the **CLI Toolkit** (`cl-tool`) provide an integrated, cross-platform Qt6 + Python game production pipeline for creating complete Infinity Engine & GemRB RPGs from a blank template to a playable shipped module.

---

## 1. Revamped Top Taskbar & Creation Wizards

The Chrome Tools window features an Aurora-style **Multi-Group Top Taskbar** and 7-menu bar (`File`, `Edit`, `View`, `Wizards`, `Tools`, `Build & Run`, `Help`):

| Taskbar Group | Controls | Purpose |
|---|---|---|
| **Project Group** | `Project Switcher` combo, `New Project`, `Open Project`, `Save All`, `Project Settings` | Switch instantly between `myfirstgame.clproj`, `scl.clproj`, `blank_template.clproj`, or custom projects and activate them for GemRB |
| **Creation Wizards** | `Area Wizard`, `NPC Wizard`, `Dialog Wizard`, `Script Wizard`, `Item/Store/Spell Wizard` | Launch step-by-step guided wizards that generate linked binary files (`.are`/`.wed`/`.tis`, `.cre`+`.dlg`+`.bcs`, `.itm`/`.sto`/`.spl`) with valid `dialog.tlk` entries |
| **Module Tools** | `Compile All`, `Validate Module`, `Global Search`, `Open in GIMP`, `Rebuild Index` | Batch compile `.baf`/`.d`/area tiles, check cross-reference integrity across all areas/blueprints, search every string/script/dialog, and round-trip edit graphics in GIMP |
| **Playtest Group** | `Play Mode` selector (`Title Screen`, `WORLD VIEW`, `DIALOG VIEW`, `Verify`) + `Run / Stop GemRB` | Launch the active `.clproj` game directly in GemRB concurrently alongside the editor |

---

## 2. Modular `.clproj` Project Architecture

Every game project is described by a `.clproj` JSON manifest stored in `projects/<id>.clproj` alongside `projects/<id>/override/` and `projects/<id>/dialog.tlk`:
- **No Hardcoded Engine Values**: Window title, video resolution, starting area, spawn coordinates, party roster, tracked variables/gauges, Title Screen buttons, Options defaults, **WORLD VIEW** HUD layout, and **DIALOG VIEW** scenes all live in `project_config.json` (synced from the `.clproj` manifest).
- **Dynamic Blank Area Generation**: Creating a new project or area dynamically generates clean grid placeholder files using registered IE extensions (`.are`, `.wed`, `.tis`, `.mos`, `SR.bmp`, `LM.bmp`, `HT.bmp`) sized precisely to your chosen tile grid (`cols x rows` of 64x64 tiles).

---

## 3. Complete Aurora-Parity Area Building (All 8 Object Categories)

In the **Area Map** workspace:
1. Choose any area in the module or click **New Area Wizard...**.
2. Use the Tool mode selector and Layer toggles (`Grid`, `Walkmesh`, `Lightmap`, `Heightmap`, `Actors`, `Regions`, `Containers`, `Doors`, `Entrances`, `Spawns`, `Ambients/Anim`, `Notes`):
   - **Actors (`.CRE`)**: Drag to reposition, edit override/class/race/general/default scripts, dialog, orientation, and creature blueprint.
   - **Regions & Triggers**: Place **Proximity Triggers**, **InfoPoints** (searchable lore plaques with `dialog.tlk` text), and **Travel Regions** (linking to another area's Entrance name), with trap difficulty & region script.
   - **Containers**: Place chests/pedestals/bags with lock difficulty, key item ResRef, trap detection, container script, and edit the **Container Item Inventory** list directly in the inspector.
   - **Doors**: Place interactive doors (`Open`/`Closed`, `Locked`/`Trapped`, Key Item ResRef, Door ID, Open/Close sound, Door Script).
   - **Entrances & Spawn Points**: Define area entry coordinates and dynamic creature spawn points.
   - **Ambients, BAM Animations & Automap Notes**: Place looping ambient `.WAV` emitters, animated map `.BAM` overlays, and labeled Automap notes.
3. Paint Walkability (`SR.bmp` walkable vs blocked), Lightmap warmth (`LM.bmp`), and Elevation (`HT.bmp`) directly on the canvas or export to **GIMP** with automatic re-slicing into `.TIS`/`.MOS`.

---

## 4. Play Modes: `WORLD VIEW` & `DIALOG VIEW`

Chrome Tools replaces game-specific HUD hacks with two first-class modular play modes editable in **View Modes (`WORLD VIEW` & `DIALOG VIEW`)**:
- **WORLD VIEW**: Top-down isometric exploration window with dynamic party portraits, live gauge/variable readouts bound to engine globals, and toolbar actions (`Dialog View`, `Inventory`, `Map`, `Options`, `Module Guide`, `Center Party`, `Pause`).
- **DIALOG VIEW**: Full-frame scene & conversation presentation window showing a customizable 600px scene plate (created/edited in GIMP), speaker prompt, live tracked variable readouts, interactive choice buttons that execute global/stat deltas and branch nodes, and instant return to **WORLD VIEW**.
