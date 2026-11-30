# Chrome Tools — Modular Infinity Engine & GemRB Production Suite {#mainpage}

A complete, cross-platform **Qt6 (`C++17`) Visual Toolset** (1:1 Aurora Toolset feature parity), **CLI Modding Toolkit (`cl-tool`)**, and **Modular GemRB Game Engine Runtime (`v0.9.5-git`)** for creating full Infinity Engine games from blank templates.

## Included Modules (`.clproj`)
- **`projects/myfirstgame.clproj`** — *My First Game*: A complete multi-area tutorial RPG with a Title Screen, Options Menu, Mentor & Merchant NPCs, Locked Chests, Doors, Spells, Store, and Quest progression.
- **`projects/scl.clproj`** — *Supernatural: Chrome Lamented*: Modern dark-mystery module built on the modular **WORLD VIEW** & **DIALOG VIEW** architecture.
- **`projects/blank_template.clproj`** — Clean dynamically generated blank module template (`AR0001`).

## Quick Start
```bash
# Launch the Qt6 Visual Toolset (defaults to active project, or pass --project)
chrome-tools --project /home/mem/Desktop/cl/projects/myfirstgame.clproj

# Switch active project & play in GemRB
cl-tool project activate /home/mem/Desktop/cl/projects/myfirstgame.clproj
./run_dev.sh
```

## Production Manuals & API Documentation
- @ref production_manual — Complete Chrome Tools & `cl-tool` Game Production Manual
- @ref tutorial_myfirstgame — Step-by-Step *My First Game* Tutorial
- @ref scripting_reference — Every BAF Action, Trigger, Object, Effect & `GemRB.*` Python Call
- @ref gemrb_engine_manual — Complete GemRB Engine, Configuration & `.2DA` Manual
- @ref ie_formats_manual — Infinity Engine Binary File Formats Specification
- @ref help_page — Keyboard Shortcuts & Quick Help
- @ref architecture_page — System Architecture Overview
