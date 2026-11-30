# Infinity Engine File Formats Specification {#ie_formats_manual}

Complete binary layout and authoring reference for all Infinity Engine resource types supported by **Chrome Tools**, `cl-tool`, and **GemRB**.

## Resource Extension Registry (chitin.key)

| Extension | ResType Hex | Purpose | Editor Workspace |
|---|---:|---|---|
| `.are` | `0x03F2` | Area layout, actors, triggers, containers, doors, spawns, ambients, animations, notes | Area Map |
| `.wed` | `0x03E9` | World Environment Descriptor: tile grid, overlays, doors, wall polygons | Area Map |
| `.tis` | `0x03EB` | 64x64 indexed tileset graphics (8-byte `TIS V1  ` header + 5120B per tile) | Asset Browser / Area Sync |
| `.mos` | `0x03EC` | Minimap & static UI plate mosaic graphics (`MOS V1  `) | Asset Browser |
| `.bam` | `0x03E8` | Multi-frame / multi-cycle sprite & icon animations (`BAM V1  `) | Asset Browser |
| `.bmp` | `0x0001` | Area `SR` walkmesh (4-bit), `LM` lightmap (4/8-bit), `HT` heightmap | Area Map / GIMP |
| `.png` | `0x040B` | GemRB native lossless texture/portrait/HUD plate format | Asset Browser / View Modes |
| `.dlg` | `0x03F3` | Compiled conversation state machine referencing `dialog.tlk` (`DLG V1.0`) | Dialog Tree |
| `.bcs` | `0x03EF` | Compiled AI / area / trigger bytecode script | Script Editor |
| `.cre` | `0x03F1` | Creature blueprint (`CRE V1.0`, stats, portraits, scripts, inventory, spells) | Blueprints -> Creatures |
| `.itm` | `0x03ED` | Item blueprint (`ITM V1  `, weapon/armor/key/potion/consumable) | Blueprints -> Items |
| `.spl` | `0x03EE` | Spell & ability blueprint (`SPL V1  `, school, level, target, effects) | Blueprints -> Spells |
| `.sto` | `0x03F6` | Merchant store, inn, tavern, or temple (`STORV1.0`, markup & stock table) | Blueprints -> Stores |
| `.wmp` | `0x03F7` | Worldmap area nodes & travel links (`WMAPV1.0`) | Blueprints -> Worldmap |
| `.chu` | `0x03EA` | GUI window & control coordinates (`CHUIV1  `) | Asset Browser |
| `.2da` | `0x03F4` | Whitespace-delimited engine rules spreadsheet (`2DA V1.0`) | Blueprints -> 2DA/IDS Tables |
| `.ids` | `0x03F0` | Numeric-to-symbol identifier mappings (`action`, `trigger`, `object`, `effects`, `stats`) | Blueprints -> 2DA/IDS Tables |
| `.tlk` | - | Master localized text string table (`TLK V1  ` in `game/dialog.tlk`) | Blueprints -> String Table |
| `.key` | - | Resource index mapping every ResRef+Type to `override/` or `.bif` (`KEY V1  `) | Rebuild Resource Index |

---

## Key Header Layouts

### `ARE V1.0` Section Directory (284-byte Header)
| Offset | Size | Field |
|---|---:|---|
| `0x00` | 8 | Signature/Version (`AREAV1.0`) |
| `0x08` | 8 | `.WED` ResRef |
| `0x48` | 4 | Area Type Flags |
| `0x54` / `0x58` | 4 / 2 | Actors Offset (`uint32`) / Count (`uint16`) — 272B each |
| `0x5A` / `0x5C` | 2 / 4 | Regions/Triggers Count (`uint16`) / Offset (`uint32`) — 196B each |
| `0x60` / `0x64` | 4 / 4 | Spawn Points Offset (`uint32`) / Count (`uint32`) — 200B each |
| `0x68` / `0x6C` | 4 / 4 | Entrances Offset (`uint32`) / Count (`uint32`) — 104B each |
| `0x70` / `0x74` | 4 / 2 | Containers Offset (`uint32`) / Count (`uint16`) — 192B each |
| `0x76` / `0x78` | 2 / 4 | Container Items Count (`uint16`) / Offset (`uint32`) — 20B each |
| `0x7C` / `0x80` | 4 / 2 | Vertices Offset (`uint32`) / Count (`uint16`) — 4B (`int16 x, int16 y`) each |
| `0x82` / `0x84` | 2 / 4 | Ambients Count (`uint16`) / Offset (`uint32`) — 212B each |
| `0x94` | 8 | Area Script (`.BCS`) ResRef |
| `0xA4` / `0xA8` | 4 / 4 | Doors Count (`uint32`) / Offset (`uint32`) — 200B each |
| `0xAC` / `0xB0` | 4 / 4 | Animations Count (`uint32`) / Offset (`uint32`) — 76B each |
| `0xC4` / `0xC8` | 4 / 4 | Automap Notes Offset (`uint32`) / Count (`uint32`) — 52B each |

### `CRE V1.0` Key Fields (624B+ Header)
- `0x08` Long Name `StrRef`, `0x0C` Short Name `StrRef`
- `0x14` XP Value, `0x18` XP, `0x1C` Gold, `0x24` Current HP (`int16`), `0x26` Max HP (`int16`)
- `0x28` Animation ID (`uint32`), `0x34` Small Portrait, `0x3C` Large Portrait
- `0x46` Natural AC, `0x48` Effective AC, `0x52` THAC0 (`int8`), `0x53` Attacks/Round (`int8`)
- `0x234..0x236` Levels 1/2/3, `0x238..0x23E` `STR`, `STR_EX`, `INT`, `WIS`, `DEX`, `CON`, `CHA`
- `0x248..0x268` Script Slots (Override, Class, Race, General, Default)
- `0x270..0x27B` `EA`, `General`, `Race`, `Class`, `Specific`, `Gender`, `Alignment`
- `0x280` Scripting Name (32 chars), `0x2CC` Dialog ResRef
- `0x2A0` Known Spells Offset/Count, `0x2B8` Items Offset/Count, `0x2C0` Item Slots (`38 * int16`)

### `SPL V1  ` & `ITM V1  `
- Both share the `0x72` (114B) common header (`0x08` Unidentified Name `StrRef`, `0x0C` Identified Name `StrRef`, `0x34` Price/Level, `0x3A` Icon BAM, `0x50`/`0x54` Unid/Id Descriptions), followed by `56B` (`.ITM`) or `40B` (`.SPL`) extended capability headers and `48B` Feature Effect blocks referencing `effects.ids`.

### `STORV1.0` (156B Header + Drink/Item/Cure Arrays)
- `0x08` Store Type (`0=Store, 1=Tavern, 2=Inn, 3=Temple`), `0x0C` Store Name `StrRef`, `0x10` Flags (`1=Buy, 2=Sell, 4=Identify, 8=Steal`), `0x14` Sell Markup, `0x18` Buy Markup, `0x1C` Depreciation, `0x20` Steal Failure %, `0x34` Items For Sale Offset / `0x38` Item Count (28B per item entry).
