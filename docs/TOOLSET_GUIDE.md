# Chrome Tools & CLI Reference Guide {#toolset_guide_page}

See @ref production_manual for the complete GUI production manual, @ref tutorial_myfirstgame for the starter RPG walkthrough, and @ref scripting_reference for all BAF/Python functions.

## CLI Toolkit (`cl-tool` & `cl-*` Commands)

All CLI commands operate on the currently active `.clproj` module:

```bash
cl-tool project list
cl-tool project activate /home/mem/Desktop/cl/projects/myfirstgame.clproj
cl-tool project create mymod --title "My Custom RPG" --author "Me"
cl-tool project validate
cl-tool project search "signet"
cl-tool project compile-all
cl-tool area list / inspect ar0200 / map ar0200
cl-tool dialog list / inspect elder / new npc01
cl-tool script list / docs Global / compile mymod.baf
cl-tool creature list / item list / spell list / store list
```
