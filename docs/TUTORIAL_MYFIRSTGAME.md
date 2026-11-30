# Tutorial: Building a Complete RPG with `myfirstgame.clproj` {#tutorial_myfirstgame}

**`projects/myfirstgame.clproj`** (*My First Game: Echoes of the Courtyard*) is a complete, playable-from-start-to-finish starter RPG demonstrating every Chrome Tools feature and Infinity Engine subsystem. Open it anytime from the Top Taskbar **Project Switcher** or run:

```bash
cl-tool project activate /home/mem/Desktop/cl/projects/myfirstgame.clproj
chrome-tools --project /home/mem/Desktop/cl/projects/myfirstgame.clproj
/home/mem/Desktop/cl/run_dev.sh
```

---

## What Is Inside `myfirstgame.clproj`

1. **Title Screen & Options Menu**:
   - Interactive Title Screen (`startmfg.png`) with **Begin Adventure**, **Game Tutorial Guide**, **Options Menu** (Difficulty, Subtitles, Scroll Speed, Tooltip Delay, Gamma, Audio, Fullscreen), and **Quit**.
2. **Modular Party & Tracked Variables**:
   - Protagonist **Aria** (`protagon.cre`) + Companion **Rowan** (`rowan.cre`).
   - Tracked variables displayed dynamically in **WORLD VIEW** and **DIALOG VIEW**: `HP_POOL`, `COURAGE`, `GOLD_COIN`, and `QUEST_STEP`.
3. **Area 1 — `AR0200` (Wayfarer's Courtyard)**:
   - **Mentor Elder Vance** (`elder.cre`, `elder.dlg`): Explains the tutorial objectives, awards the courtyard quest (`SetGlobal("QUEST_STEP","GLOBAL",1)`), and can open **DIALOG VIEW**.
   - **Quartermaster Vera** (`vera.cre`, `vera.dlg`, `verasto.sto`): Interactive **Merchant Store** selling healing potions (`healpot.itm`) and lantern charms (`lantern.itm`).
   - **Supply Chest Container**: Locked chest holding the **Vault Iron Key (`ironkey.itm`)** and a **Healing Draught (`healpot.itm`)**.
   - **Waystone InfoPoint**: Interactive plaque displaying area lore from `dialog.tlk`.
   - **Courtyard Vault Door & Travel Trigger (`to_vault`)**: Links `AR0200` to `AR0201` (`FROM_COURTYARD` entrance), guarded by `guard01.cre` (`guard01.bcs` / `guard01.dlg`).
4. **Area 2 — `AR0201` (The Sunken Vault)**:
   - Accessible via the northern Courtyard Gate Travel Trigger.
   - **Relic Pedestal Container**: Holds the **Archivist's Signet (`signet.itm`)** needed to complete the quest.
   - **Sanctuary Exit Trigger (`to_court`)**: Returns the party to `AR0200` (`FROM_VAULT` entrance).
5. **Custom Spell (`heal01.spl`) & Automap Notes**:
   - **Sanctuary Mend** innate/priest spell healing HP via Effect Opcode `0x11` (`CurrentHPModifier`).
   - Automap pins marking the Mentor, Merchant, Supply Chest, and Vault Gate.

---

## Walkthrough: Modifying & Expanding `myfirstgame`

1. **Switch Project**: Select `myfirstgame` in the Top Taskbar **Project Switcher**.
2. **Inspect the Areas**: Open **Area Map** (`AR0200.are`), toggle **Containers**, **Doors**, **Regions**, and **Actors**, click the `Supply Chest`, and inspect its Key ResRef and Inventory Items (`ironkey.itm`, `healpot.itm`).
3. **Inspect the Conversation & Script**:
   - Open **Dialog Tree** → `elder.dlg` to see states, conditions (`Global("QUEST_STEP","GLOBAL",...)`), actions (`SetGlobal(...)`), and test branching inside **Conversation Playtester**.
   - Open **Script Editor** → `ar0200.baf` to see area initialization and add triggers/actions from the **Scripting Function Reference** dock.
4. **Add Your Own Content via Wizards**:
   - Click **NPC Wizard** in the Top Taskbar, create `smith01` (`Master Blacksmith`) in `AR0200` with auto-generated `smith01.dlg` and `smith01.bcs`.
   - Click **Item/Store/Spell Wizard** → create a custom magic blade, add it to `verasto.sto`, and save!
5. **Validate & Play**:
   - Click **Validate Module** in the Top Taskbar to check all links and `chitin.key` entries (`0 errors`).
   - Set **Play Mode** to `Title Screen` and click **Run GemRB** to test your Title Screen, Options Menu, **WORLD VIEW**, and **DIALOG VIEW**!
