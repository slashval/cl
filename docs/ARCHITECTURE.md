# Modular Architecture Overview {#architecture_page}

## System Architecture

```
chrome-tools (Qt6 C++17 GUI) <── JSON over stdin/stdout ──> cl_toolkit.qt_bridge
        │                                                            │
        ▼                                                            ▼
  projects/<id>.clproj                                      cl_toolkit Python Core
  projects/<id>/override/                                    ├── project_mgr (Projects, Validator, Search)
  projects/<id>/dialog.tlk                                   ├── area_mgr (All 8 ARE V1.0 object types)
        │                                                    ├── blueprint_mgr (CRE, ITM, SPL, STO, WMP, 2DA)
        │ Activates project                                  ├── dlg_mgr / bcs_mgr / tlk_mgr / key_mgr / gfx_mgr
        ▼
  game/override/ + game/override/project_config.json + GemRB.cfg
        │
        ▼
  GemRB 0.9.5-git Modular Runtime (gemrb_data/GUIScripts/demo/)
   ├── Start.py         (Modular Title Screen, Tutorial Guide, Options Menu)
   ├── SetupGame.py     (Dynamic Party Spawner & Global Variable Init)
   └── MessageWindow.py (Modular WORLD VIEW <-> DIALOG VIEW Runtime)
```

## Key Principles
1. **Zero Hardcoded Game Identity**: Game titles, resolutions, parties, variables, UI plates, and areas live in `.clproj` / `project_config.json`.
2. **Universal Engine Prefab**: One compiled `gemrb` binary and one shared `GUIScripts` UI layer run `myfirstgame.clproj`, `scl.clproj`, `blank_template.clproj`, or any new module created with the Wizards.
3. **Round-Trip External Art Integration**: Standard `.png` / `.bmp` assets open in GIMP and automatically slice/re-pack back into `.tis`, `.mos`, and `.bam` when saved.
