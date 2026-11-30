# Chrome Tools — User Guide & Keyboard Shortcuts {#help_page}

Welcome to **Chrome Tools**, the modular cross-platform Qt6 game production suite for Infinity Engine & GemRB modules.

---

## Keyboard Shortcuts

All keyboard shortcuts live in this Help guide rather than cluttering buttons, tabs, or toolbars.

### Global Window & Project Shortcuts
| Shortcut | Action |
|---|---|
| `Ctrl+S` | Save all active changes and rebuild `chitin.key` |
| `Ctrl+O` | Open a `.clproj` Project file |
| `Ctrl+Shift+N` | Launch **New Project / Module Wizard** |
| `Ctrl+R` | Reload project resources from disk |
| `Ctrl+F` | Open **Global Module Search & Jump** across scripts, dialogs, areas, blueprints, and `dialog.tlk` |
| `Ctrl+Shift+V` | Run **Module Consistency Validator** |
| `Ctrl+B` | **Batch Compile All** (`BAF` -> `BCS`, `.D` -> `.DLG`, `chitin.key`) |
| `Ctrl+G` | Open currently selected texture, map, portrait, or plate in GIMP |
| `F1` | Switch to **Project Settings** |
| `F2` | Switch to **Area Map** |
| `F3` | Switch to **Dialog Tree** |
| `F4` | Switch to **Script Editor** |
| `F5` | Launch or stop **GemRB** concurrently in selected Play Mode |
| `F6` | Switch to **Asset Browser** |
| `F7` | Switch to **Blueprints & Tables** |
| `F8` | Switch to **View Modes (`WORLD VIEW` & `DIALOG VIEW`)** |
| `F12` | Open this **User Guide & Keyboard Shortcuts** dialog |
| `Ctrl+Q` | Quit Chrome Tools |

### Area Map Controls
| Interaction | Behavior |
|---|---|
| Left Click | Select object / Place chosen object / Paint Walkmesh, Lightmap, or Heightmap |
| Left Drag on Token | Move Actor, Container, Door, Region, Entrance, Spawn Point, Ambient, or Automap Note and commit to `.ARE` |
| Middle or Right Drag | Pan camera across the area canvas |
| Mouse Wheel | Zoom toward / away from cursor |
| `Delete` | Delete currently selected area object (with confirmation) |

---

## Documentation Manuals Included in Doxygen

Click **Open Doxygen Reference** above (or open `docs/html/index.html`) to read the complete manuals:
- **Production Manual**: Complete Chrome Tools & `cl-tool` production workflows (`PRODUCTION_MANUAL.md`)
- **My First Game Tutorial**: Step-by-step walkthrough of `projects/myfirstgame.clproj` (`TUTORIAL_MYFIRSTGAME.md`)
- **Scripting & Engine API Reference**: Every BAF Action, Trigger, Object, Effect Opcode, and GemRB Python API call (`SCRIPTING_REFERENCE.md`)
- **GemRB Engine Complete Manual**: `GemRB.cfg`, `gemrb.ini`, debug keys, subsystems, and `.2DA` tables (`GEMRB_ENGINE_MANUAL.md`)
- **Infinity Engine Formats**: Byte-level specs for all 20 binary formats (`INFINITY_ENGINE_FORMATS.md`)
