# GemRB Engine Complete Manual {#gemrb_engine_manual}

Complete configuration, subsystem architecture, runtime cheat keys, and `.2DA` table reference compiled from this repository's local GemRB (`v0.9.5-git`) documentation and engine sources.

## 1. Engine Architecture & Resource Resolution Order

1. `override/` directory & active project assets (highest priority — any file placed here overrides archives)
2. `chitin.key` BIF/directory index (`KeyFile`)
3. `gemrb_data/override/<GameType>/` & `gemrb_data/override/shared/`
4. `gemrb_data/unhardcoded/<GameType>/` & `gemrb_data/unhardcoded/shared/` (default GemRB tables, projectiles, effects)
5. `GUIScripts/<GameType>/` & `GUIScripts/` Python UI runtime


## 2. GemRB Engine Extensions vs Vanilla IE

```text
Changes to the original engines
*******************************


Generally the changes were designed to be compatible with the original game files. No additional fields added (so far), only previously unused parts are used.

1. Items entries:
Item entries in stores, containers, creatures will have additional flags. These flags will extend the usage of HasItem, DestroyItem, TakeItem scripting functions. The first four flags should be familiar.

IE_ITEM_IDENTIFIED = 1
IE_ITEM_UNSTEALABLE = 2
IE_ITEM_STOLEN = 4
IE_ITEM_UNDROPPABLE = 8
//these are GemRB extensions
IE_ITEM_ACQUIRED = 0x10
IE_ITEM_DESTRUCTIBLE = 0x20
IE_ITEM_EQUIPPED = 0x40
IE_ITEM_STACKED = 0x80

This will make possible scripts like these:
HasAnyItem(STOLEN)
TakeAllStolenItem()
DropAllEquippedItem()
HasItem("SWORD",EQUIPPED|IDENTIFIED)

2. Journal entries:
Journal entries will have an additional Group ID. This group ID will make it possible to remove a group of journal entries along with adding a new one of the same group using solely the dialog structure. This eliminates the problem of residue entries. Also, you don't have to remember the journal entry strref, just assign a unique group (quest ID).
The quest ID byte will be stored on offset 0x0002 in the transition table entry.
The former flags field (it was a dword) will be a word. Its highest bit will be the group flag. Unless this flag is set, the behaviour will be the same as before. If you set this flag, then all journal entries set with the same id will be removed before adding the new one. The scripting actions will also accept an additional quest ID parameter.
```

## 3. Developer & Debug Cheat Keys

```text
CHEAT AND DEBUG KEYS
--------------------


Following is a list of cheats you can use during development of GemRB.
If you implement a new cheatkey, try to assign the same key as in the
original engine (if you implement a similar function).
This list can be incomplete and obsolete - for current status, look into
gemrb/plugins/Core/GameControl.cpp, functions GameControl::OnKeyRelease() 
and GameControl::Draw().

For an easier read, check out the more comprehensive version of this doc
on the website: https://gemrb.org/Cheats.html

Cheat keys are enabled by default. To activate them, either type command
GemRB.EnableCheatKeys(1) on console (pops-up with CTRL+SPACE key combination),
put EnableCheatKeys=1 in the GemRB config or Cheats=1 under game options in
baldur.ini/icewind.ini/torment.ini found in the top game directory.

GameControl control must be focused for the keys to be recognized, so it
might be needed to 'click' the GameControl (i.e. map) first.


Ctrl-A - Alters the animation ID of the actor. You have to hover your
         mouse over it.

Ctrl-C - Force casts a hardcoded spell. The last selected actor is the
         caster and the target is the door/actor currently under the
         pointer. This currently casts knock (SPWI207).

Ctrl-D - Trap or trapped container pointed w/ mouse is disarmed.

Ctrl-F - Toggles fullscreen mode

Ctrl-G - Dumps the global (game) object. Currently shows only loaded areas.

Ctrl-I - Triggers an interaction between the last pointed npc and a random
         party member.

Ctrl-J - Teleports (jumps) selected actors to current mouse position.

Ctrl-K - Kicks the actor out of the party.

Ctrl-L - Plays the S056ICBL animation over the actor. (This exists in PST only)
	 TODO: iterate through animations, like the IE does.

Ctrl-M - Prints (on terminal or DOS window) useful info on pointed actor, door
         container or infopoint and current map

Ctrl-P - Centers the viewport on the selected actor.

Ctrl-Q - The pointed actor will join the party.

Ctrl-R - Resurrects pointed actor. If she's already alive, just heals.

Ctrl-S - Alters the stance (animation state) of the actor. You have to
         hover your mouse over it.

Ctrl-T - Advances time by one hour.

Ctrl-V - Explores a small, random part of the pointed area.

Ctrl-X - Prints (on terminal or DOS window) name of current area script
         and current mouse position converted to game coordinates.

Ctrl-Y - Kills pointed actor or unlocks the pointed door/container, even
         if it requires a key.

Ctrl-Z - Same as Ctrl-A but backward

Ctrl-1 - Changes the armour level

Ctrl-4 - Toggles debug flag DEBUG_SHOW_INFOPOINTS (show all
         traps, infopoints and wallgroups)

Ctrl-6 - Toggles debug flag DEBUG_SHOW_LIGHTMAP (show the lightmap)

Ctrl-7 - Toggle drawing of Fog-Of-War (actually explored bitmap atm.)
         in GameControl.

Ctrl-8 - Toggle drawing of searchmap over the area in GameControl.

ALT    - Toggles debug flag DEBUG_SHOW_CONTAINERS (show all containers
          and doors)

TAB    - Sets debug flag DEBUG_XXX while pressed (unused)
```

## 4. `gemrb.ini` Game Rules Options

```text
GAME-SPECIFIC CONFIGURATION FILE GEMRB.INI
******************************************

Contents
--------
  - Introduction
  - INI File Format
  - Options Values Types
  - List of Options


Introduction
------------ 

gemrb.ini is a file containing game-specific configuration for GemRB
engine.  It's used for options with simple value types which are
specific to GemRB and which are not intended to be usually changed by
a user. More complicated configuration data (tables, etc.) are kept in
their own files. User specific configuration is in other file (GemRB.cfg).

Options that do not deal strictly with data availability and diversity
may be freely changed. Some that may be interesting to users include:
AutoSearchHidden, BreakableWeapons, DeathOnZeroStat, NameEveryoneOnTab,
HasSpecificDamageBonus (mod required), SimplifiedDisruption,
HealOn100Plus, KnowWorld, ProperBackstab, SelectiveMagicRes,
ShopsRechargeItems, StealIsAttack and TeamMovement.

[FIXME: eventually, this file could be searched for in user's config directory too]

This file's path can be 
  <source_dir>/gemrb/override/<game_type>/gemrb.ini
  <install_share_dir>/gemrb/override/<game_type>/gemrb.ini
  <install_dir>/override/<game_type>/gemrb.ini


INI File Format
---------------

gemrb.ini file is in Windows *.INI format. That means it's line
oriented, consisting of a list of options, each on its own
line. Options are grouped into sections, each section labeled with
section name in [brackets]. Comments have to be on their own line, they
start with a semicolon (;) and last to the end of the line.

Options are in this file described in the format optionname = <type>.
For the moment all the options have to be in [resources] section.


Options Values Types
--------------------
These are types of values used in description of particular options.

  resref - resource identifier as defined in KEY file, string of at most
      8 characters. The case is not important, but is usually written in
      all upper-case to be easily distinguished.

  string

  rgba_color - hexadecimal RGBA quadruplet written as #rrggbbaa, 
      e.g. #00ff00ff is opaque bright green.

  number - unsigned integer number

  bool - boolean value, for now either 0 (false) or 1 (true)


List of Options
---------------

MainCursorsImage = <resref>
- - - - - - - - - - -
Name of image resource with main cursor images (e.g. CURSORS)

TextCursorBAM = <resref>
- - - - - - - - - - -
Name of bitmap resource with text cursor image (e.g. PST: CARET)

ScrollCursorBAM = <resref>
- - - - - - - - - - - - - -
Name of bitmap resource with scroll cursor images (e.g. BG2: CURSARW)

ButtonFont = <resref>
- - - - - - - - - - - 
Name of bitmap resource used for button font in dialog windows
(e.g. BG1: STONESML)

TextFont = <resref>
- - - - - - - - - - -
Font used to display overhead or floating text

MovieFont = <resref>
- - - - - - - - - - -
Name of bitmap resource used for the movie subtitles

TooltipFont = <resref>
- - - - - - - - - - - -
Name of bitmap resource with font used to display tooltips 
(e.g. PST: TRMTFONT)


TooltipBack = <resref>
- - - - - - - - - - - -
Sprite displayed behind the tooltip text, if any. Leave undefined when
tooltips don't use background bitmap.
(e.g. BG1: TOOLTIP)


TooltipMargin = <number>
- - - - - - - - - - - - -
Space between tooltip text and sides of TooltipBack (x2)


TooltipSpeed = <number>
- - - - - - - - - - - - -
Speed of tooltip unrolling. 0 if tooltips are not scrolls.


GroundCircleBAM1 = <resref>
GroundCircleBAM2 = <resref>
GroundCircleBAM3 = <resref>/<int>
- - - - - - - - - - - - - - - - -
Sprites displayed as a ground circle under actors (PST only).
Actually, there should be this directive for each ground circle
size, from 1 to 3 (sizes in PST).

If the ResRef is immediately followed by a slash and a number, 
the bitmap is scaled down by this factor. That's used in PST, 
where resources exist for circle sizes 2 and 3 only.
(e.g. GroundCircleBAM1 = wmpickl/3)


INIConfig = <filename>
- - - - - - - - - - - -
Name of INI file from the original game. This file is searched for in
the game root directory.


Palette16 = <resref>
Palette32 = <resref>
Palette256 = <resref>
- - - - - - - - - - -
Palette bitmap resources for various number of colors in a gradient.
Each pixel line in these files is for one base color. Pixels in the
row then define the gradient of that color.


TextScreenSpeed = <number>
- - - - - - - - - - - -
Controls the base narrated text scrolling speed. It's later adjusted by
font size and text width.


3EdRules = <bool>
- - - - - - - - -
Toggles whether the game (data) is using the 3rd edition rules. Blindly
toggling it will do no good!


AllStringsTagged = <bool>
- - - - - - - - - - - - -
If set to 1, .tlk tokens are always resolved regardless of the token
flag in dialog.tlk. Normally only BG2 has token flags (0), all other
games have this option set to 1.


AreaVisitedVar = <bool>
- - - - - - - - - - - -
Toggles whether also AREANAME_visited variables are set when an actor
enters an area. Used in the IWD scripts and worldmaps.


AreaOverride = <bool>
- - - - - - - - - - -
Toggles use of area customisation scripts. Used to implement the PST
random modron mazes.


AutomapINI = <bool>
- - - - - - - - - -
If set to 1, automap entries will be done PST style.


AutoSearchHidden = <bool>
- - - - - - - - - - - - -
Toggles whether character automatically search for hidden doors.


BetterOfHearing
- - - - - - - - - - - -
Toggles whether hearing range is larger than the visual one.


BiographyIsRes = <bool>
- - - - - - - - - - - -
Toggles whether to expect the biography extension as "res" or "bio".


BreakableWeapons = <bool>
- - - - - - - - - - - -
Determines if weapons can randomly break when used (1% chance in bg1).


CastingSounds = <bool>
- - - - - - - - - - - -
Toggles whether the game supports casting sounds.


ChallengeRating = <bool>
- - - - - - - - - - - - -
Toggles whether the game supports challenge ratings. Affects experience
gains.


CharNameIsGabber = <bool>
- - - - - - - - - - - - -
Toggles whether Player1 is treated as a protagonist, talker, gabber in
dialogs and interactions.


CheckAbilities = <bool>
- - - - - - - - - - -
Determines if character abilities should matter in item usability checks.


CutsceneAreascripts = <bool>
- - - - - - - - - -
Determines whether area scripts should run during cutscenes or not.


DeathOnZeroStat = <bool>
- - - - - - - - - - -
Determines whether characters should die if any of their primary stats
reaches zero.


DialogueScrolls = <bool>
- - - - - - - - - - - - -
If set to 1, dialogue window behaves as in PS:T - i.e. talk between 
Nameless One and others is appended into the window as it comes. If set to
0 (default) each new pair of NPC's talk and Nameless One's replies is
written from the start of the page, like in BG2.


EnhancedCastingSounds = <bool>
- - - - - - - - - - - - - - - -
Toggles whether the game supports enhanced casting sounds (bg2).


EnhancedEffects = <bool>
- - - - - - - - - - - - -
Toggles whether the game supports enhanced effects (iwd2). This has to
do with the data (EFF version), so do not change it on a whim.


FistStat = <number>
- - - - - - - - -
Which stat determines the fist weapon (defaults to IE_CLASS).


ForceAreaScript = <bool>
- - - - - - - - - - - - -
Toggle always running area scripts, even in dialog.


FlexibleWorldmap = <bool>
- - - - - - - - - - - - -
Toggles whether the game supports worldmap extensions.


GreyDisabledControls = <bool>
- - - - - - - - - - - - -
Toggles whether the game greyscales disabled control states.


Happiness = <bool>
- - - - - - - - - - -
Whether the game supports NPC happiness. All come with happy.2da, even though
PST and IWD2 don't use it.


HasBeastsINI = <bool>
- - - - - - - - - - -
Whether original game data contains beasts.ini and quests.ini files
with descriptions of monsters and quests (PST only).


HasContinuation = <bool>
- - - - - - - - - - - - -
If set to 1, -1 as an area song entry has special meaning; the song is
looked up in the previous master area's song header instead.


HasDPLAYER = <bool>
- - - - - - - - - - 
If set to 1, then NPCs will get a default player script (DPLAYER2) set
when they join the party. PST has no such feature. 


HasEEEffects = <bool>
- - - - - - - - - - -
If set to 1, then certain enhanced edition effect behaviours will be used.


HasEXPTABLE = <bool>
- - - - - - - - - - -
If set to 1, then an exptable.2da file is responsible of storing quest
based experience awards. If the option doesn't exist, then the engine
will use xplist.2da table for a similar feature. AddXP2da and AddXPVar
scripting actions use this option to determine which .2da file to use.
XPList is bg2 specific, while exptable is an iwd2 feature.


HasFloatMenu = <bool>
- - - - - - - - - - -
Used for the PST float menu implementation. Not portable without extra
guiscript work.


HasHideInShadows = <bool>
- - - - - - - - - - - -
Enable this if the characters also have the IE_HIDEINSHADOWS stat besides
IE_STEALTH.


HasInfopointDialogs = <bool>
- - - - - - - - - - - - - - 
Determines whether ARE files can contain dialog references for infopoints.
Of the original games only PST uses this feature but it only needs to be
switched off for BG1 since those fields contain garbage there.


HasKaputz = <bool>
- - - - - - - - - -
If set to 1, then death variables will be in a separate context.
This is PST specific.


HasNoNPCFlag = <bool>
- - - - - - - - - - -
Detail about how infopoints react when used (all except iwd2).


HasPartyINI = <bool>
- - - - - - - - - - -
If set to 1, then there is a party.ini file describing pre-generated 
parties. Normally only IWD2 has this option set.


HasPickSound = <bool>
- - - - - - - - - - -
If set to 1, items have a pick up sound resource reference instead of a
description icon. PST has this option.


HasResDataIni = <bool>
- - - - - - - - - - - -
Determines whether the game stores some sounds in separate resource
INI files and where they are ("resdata").


HasSongList = <bool>
- - - - - - - - - - -
If set to 1, then the music files are listed in a songlist.2da file.
Otherwise the music files are listed in a music.2da file. Original
BG1 and PST doesn't have either of these files (the list is hardcoded
into the engine), GemRB supplies a music.2da file for them.


HasSoundsIni = <bool>
- - - - - - - - - - -
Determines whether the game stores some sounds in separate resource
INI files and where they are ("sounds").


HasSpecificDamageBonus = <bool>
- - - - - - - - - - - - - - -
Determines if the game supports specific damage bonus like for example +10%
extra cold damage.


HasSpellList = <bool>
- - - - - - - - - - -
Toggles whether the game has separate spell lists. Used in iwd2 for the
wider selection of spell books/types.


HasUsePointFlag = <bool>
- - - - - - - - - - - - -
Detail about how infopoints react when used (iwd2).


HasWeaponSets = <bool>
- - - - - - - - - - - - -
Does the game support several weapon sets, shield slots like iwd2?


HighlightOutlineOnly = <bool>
- - - - - - - - - - - - - - -
Toggles whether the game highlights only the outline of doors and containers
(HighlightOutlineOnly=1, in BG1), or highlights the complete surface of the
object (HighlightOutlineOnly=0, all except BG1).


IgnoreButtonFrames = <bool>
- - - - - - - - - - - - - -
If set to 1, buttons will ignore frame numbers as set in button CHU
resource, and always use frames 0, 1, 2, 3 from their associated
BAM. (PST, ...)


ImplicitAreaAnimBackground = <bool>
- - - - - - - - - - - - - -
If set to 1, area animations will have a different renderering order.
This is used to fix some animations in the IWD line of games


InPartyAllowsDead = <bool>
- - - - - - - - - - - - - -
If set to 0, the InParty() trigger will always return 0 for dead
PCs.


IWD2DeathVarFormat = <bool>
- - - - - - - - - - - - - -
Toggles whether the game uses the IWD2 death var format ("_DEAD%s").


IWDMapDimensions = <bool>
- - - - - - - - - - - - -
If set to 1, then the minimap dimensions are using the IWD specific ratio.


IWDRestSpawns = <bool>
- - - - - - - - - - - -
If set to 1, a simpler rest interruption spawning algorithm is used.


IWD2ScriptName = <bool>
- - - - - - - - - - - -
If set to 1, then areas always override the scripting name of the creature.
Normally there is an area flag for this.


JournalHasSections = <bool>
- - - - - - - - - - - - - -
Toggles whether the journal is split in multiple sections ala BG2.


KnowWorld = <bool>
- - - - - - - - - -
Determines whether the worldmap is already fully explored at the start.
All areas are marked as visited.


LevelslotPerClass = <bool>
- - - - - - - - - - - - - -
Toggles whether the game expects separate stats for class levels. All but
IWD2 have to share only 3.


LowerLabelText = <bool>
- - - - - - - - - - - -
Set to 1 if label text should be converted to lower-case.


MagicBit = <bool>
- - - - - - - - -
Toggles whether the magic item bit is used for marking items as
undroppable (iwd2 - yes).


MaximumAbility = 25|40
- - - - - - - - - - - -
Determines the maximum value of character abilities. Setting it to absurd
values might cause problems. Its value should be 40 for IWD2, 25 for all
other games.


MeleeHeaderUsesProjectile = <bool>
- - - - - - - - -
Toggles whether melee hitting headers should use their set projectile or not.
Disabled by default everywhere.


NameEveryoneOnTab = <bool>
- - - - - - - - -
Toggles whether holding TAB shows only the HP of party members in overhead text
or also the names of every visible actor.


NoDropCanMove = <bool>
- - - - - - - - - - - -
Toggles whether undroppable items can be moved around.


NoNewVariables = <bool>
- - - - - - - - - - - -
Toggles whether the engine can create new variables in the Game structure.


OneByteAnimationID = <bool>
- - - - - - - - - - - - - -
If set to 1, then only the lower byte of the animation ID will be used 
to index the avatar.2da table. The upper byte is responsible for various
displaying properties (clown colour, transparency). This option is 1 for
original PST.  /warning/ Some other unrelated, but PST specific, features
are also controlled by this flag. One such example is the avatar icon
size in the saved games. If set to 1, then the avatar portrait won't be 
shrunk further. Otherwise the saved portrait bmp's will be shrunk 2:1.


OnScreenText = <bool>
- - - - - - - - - - -
Toggles whether the game displays text on the game area instead of the
message window (pst).


ProperBackstab = <bool>
- - - - - - - - - - -
Determines how many checks the backstabbing code does before treating an
attack as a backstab.


ProtagonistTalks = <bool>
- - - - - - - - - - - - -
If set to 1, only protagonist speaks with stranger for the whole party (PST).


PSTStateFlags = <bool>
- - - - - - - - - - - -
Toggles whether to interpret state flags like PST. For example, the
invisibility state flag is different there.


RedrawTile = <bool>
- - - - - - - - -
Force redraw of some overlay tiles??


RandomBanterDialogs = <bool>
- - - - - - - - - - - - - - -
Toggles whether banter dialogs are randomly activated (as in BG1)
rather than explicitly scripted (as in BG2).


ReverseDoor = <bool>
- - - - - - - - - - -
If set to 1, doors will have a reversed open/closed state. PST quirk.


ReverseToHit = <bool>
- - - - - - - - - -
Determines whether higher armor class is better (iwd2) or worse (the rest).


SaveForHalfDamage = <bool>
- - - - - - - - - - - - -
Toggles whether actors can save for half damage even when spells are not
set up that way traditionally. Used in PST via the resource effect field.


SelectiveMagicRes = <bool>
- - - - - - - - - - - -
Determines whether the magic resistance applies to all effects, even the
beneficial ones.


SellableCritsNoConv = <bool>
- - - - - - - - - - - -
Determines whether critical items are sellable or not (some games use it for
a conversable bit instead).


SimplifiedDisruption = <bool>
- - - - - - - - - - - - - - -
Use the ToBEx simplified "concentration" checks, ie. damage only disrupts
casting if enough was made ([1D20 + luck] < [spell level + damage taken]).


ShopsRechargeItems = <bool>
- - - - - - - - - - - - - -
If set, selling limited-use items to shops will refill their charge counter.


SmallFog = <bool>
- - - - - - - - - - -
Whether fog-of-war maintained in Map::ExploredBitmap is aligned with
map boundary (SmallFog=1, like in PST) or the fog is half a tile
larger in each of four cardinal directions (SmallFog=0, e.g. in BG2)


SoundFolders = <bool>
- - - - - - - - - - -
If set to 1, then there are separate directories for each player
character soundset. IWD/HOW/IWD2 specific.


SpawnIni = <bool>
- - - - - - - - -
Determines whether the game stores spawns in external INI files.


SpellBookIconHack = <bool>
- - - - - - - - - - - -
Enables the spell book icon name hack needed for ToB.


StartActive = <bool>
- - - - - - - - - - -
Toggles whether actors start active (script activated) or not.


StealIsAttack = <bool>
- - - - - - - - - -
Determines whether a detected stealing attempt causes the shopkeep to turn hostile.


StepTime = <number>
- - - - - - - - - -
Determines how long a single step is, i.e. how fast characters move. For measurements see #106.


StrrefSaveGame = <bool>
- - - - - - - - - - -
Determines whether the GameScript action SaveGame uses the int0 paramater
to lookup a strref, or to look in savegame.2da for the save game name.


TeamMovement = <bool>
- - - - - - - - - - -
If set to 1, the team always moves to the protagonist (first player).
This option is 1 for original PST.


UpperButtonText = <bool>
- - - - - - - - - - - - -
Set to 1 if button labels should be converted to upper-case (e.g. BG2)

DamageInnocentRep = <bool>
- - - - - - - - - - - - -
Set to 1 if damaging INNOCENT characters should result in a reputation hit.
Killing INNOCENT characters is not affected by this flag.
```

## 5. Default Initialization Options (`defaults.ini`)

```text
ENCODING SPECIFICATION - DEFAULT.INI, KOREAN.INI, ...
****************************************************************

GemRB needs information about encoding used in game data (specifically, in
DIALOG.TLK and DIALOGF.TLK) to properly lowercase and uppercase strings.

Naming
------

default.ini is standard encoding for all western language-games.
korean.ini is encoding used for all Korean versions of games.

To use e.g. korean.ini for encoding, specify "Encoding=korean" in GemRB.cfg.
Default is default.ini.

Format
------

File format is an INI file. In the encoding section you can specify the
TLKEncoding and optionally disable spaces with NoSpaces (used in CJK languages).

Example:

  [encoding]
  TLKEncoding = WINDOWS-1250

  NoSpaces = 1
```

## 6. Rules Tables Overview

```text
GemRB includes several 2DA tables under gemrb/unhardcoded and gemrb/override.
Some are tables present only in some games, made available elsewhere, so we can
use a shared data model. For those, more documentation is available on IESDP:
https://gibberlings3.github.io/iesdp/files/2da/index.htm

The few in gemrb/override are there to force consistency, since they have
precedence over any file in the game. We try to minimize their number, as they
are generally not compatible with mods. Many are there to prevent leftover
files from previous games to have unwanted effects.

The rest are tables that represent data that was hardcoded in the engines.
They generally include their own basic documentation, while the more
complicated ones have documentation in Tables/.
```

## 7. Engine Subsystems Reference

### Charcolors.txt

```text
There are 4 distinct palettes.

Known values of palette (p) are:
0 Body
1 Weapon
2 Shield (or Off-hand weapon)
3 Helmet

Each has 7 colour slots at most.
Known values of slots (s) are:
Body:
 0 - Metal
 1 - Minor
 2 - Major
 3 - Skin
 4 - Leather
 5 - Armor
 6 - Hair

Weapon:
 0 - Crossguard
 ..
 5 - Grip
 6 - Blade

etc.

The combined palette location is given in <p><s> format, where both numbers are 4 bits.



In GemRB we store these values in the 7 stats starting at IE_COLORS.
Each stat stores four colour gradients (each as a byte).
The n-th stat contains the n-th colour for body, weapon, shield, helmet, from
least significant to most significant byte.
```

### Containers.txt

```text
Container specification (based on IESDP)

Relevant structures:
--------------------

typedef struct {
  char containername[32];
  short posx, posy;
  short type;
  short lockdiff;
  long flags;
  short trapdetect;
  short trapremove;
  short trapped;
  short trapvisible;
  short launchx, launchy;
  short p1x, p1y, p2x, p2y; //minimum bounding box
  long firstitem;
  long itemcount;
  char trapscript[8];
  long firstvertex;
  short vertexcount;
  short unknown56;
  char scriptname[32];
  char keyitem[8];
  short unknown80;
  short unknown82;
  long strref;             //STRREF!!!
  char unused[56];
} area_container;


Description:
------------
The container's name is not really relevant, it is used only in editors. Scripts reference a container by
the scriptname field. The container's position determines the opening location. 
All container types are similar, except that only a few got a special graphics (BAM), see containr.2da in GemRB.
The ground piles are special containers of type 4. Ground pile containers show the item's ground icon instead of
the container's trigger polygon. Containers could be locked, the lockdiff field determines the difficulty to open
them by force. The trapdetect and trapremove fields determine the trap detection and removal difficulties.
The trapped field shows if the trap is still trapped, and the trapvisible field  (GemRB implements it as a countdown)
shows if the trap is still visible. The launch point determines the origin of spells cast by the trap script.
The bounding box has effect on the polygon only. The trapscript is not necessarily a trap, this script is always running
not like the door's script. There are several triggers that might affect this script. (OpenFail, Open, Lockpick fail).
The firstitem/itemcount fields point to the inventory of the container (or ground pile).
The keyitem determines if there is a key. (There should be a keyremoval field like with doors, but it isn't yet found).
The strref is the openfail message (when it is 100% impossible to open).

Container flags:
----------------
0x00000001 - The container is locked, opening by brute force, key or lockpick is needed.
0x00000002 - ?
0x00000004 - ?
0x00000008 - The script isn't removed when it is triggered.
0x00000010 - ?
0x00000020 - The container is disabled, the polygon is still active, but the container is not accessible to PC's
```

### Doors.txt

```text
Door specification (based on IESDP)

Relevant structures:
--------------------

typedef struct {
  char doorid[8];          //matched with area_door.doorid
  short closed;            //this is largely unknown, probably it shows which tile represents the closed state
  short firstdoortileidx;  //door tile cell indices are 16 bit values
  short countdoortileidx;
  short countpolygonopen;  //wallpolygon count for the open door state
  short countpolygonclose; //wallpolygon count for the closed door state
  long offsetpolygonopen;  //wallpolygon offset for the open door state
  long offsetpolygonclose; //wallpolygon offset for the closed door state
} wed_door;

typedef struct {
  char doorname[32];         //scripting name
  char doorid[8];            //wed reference
  long flags;                //door flags, see below
  long firstvertexopen;      //first open vertex index
  short countvertexopen;     //count of open vertices
  short countvertexclose;    //count of closed vertices
  long firstvertexclose;     //first closed vertex index
  short op1x,op1y,op2x,op2y; //minimum bounding box for open
  short cp1x,cp1y,cp2x,cp2y; //minimum bounding box for close
  long firstblockopen;       //first open impeded blocks (for searchmap)
  short countblockopen;      //count of open impeded blocks
  short countblockclose;     //count of closed impeded blocks
  long firstblockclose;      //first closed impeded blocks (for searchmap)
  long unknown54;            //unused in tob
  char openres[8];           //opening sound resource reference
  char closeres[8];          //closing sound resource reference
  long cursortype;           //mouse cursor type (when mouse is over the door polygon)
  short trapdetect;          //difficulty of detecting a trap
  short trapremoval;         //difficulty of removing a trap
  short trapflags;           //
  short trapdetflags;        //
  short launchx, launchy;    //traps are launched from this point
  char key[8];               //key item resource reference
  char openscript[8];        //(trap) script, activated at first triggering (opening door)
  long locked;               //
  long lockremoval;          //difficulty of opening the door
  short locp1x, locp1y;      //open location 1
  short locp2x, locp2y;      //open location 2
  long strref;               //check this for missing strings STRREF!!!
  char regionlink[24];
  long nameref;              //check this for missing strings  STRREF!!!
  char dlgref[8];            //?
  char unknownc0[8];         //?
} area_door;

Description:
------------

Scripts reference the door using the doorname field (Scripting Name).
The relation between the two structures (wed/area) is established by the doorid field.
Each door is a 'wall', the wall polygons are stored in the wed part of the door.
The doors also reference two sets of tiles (also in the wed).
Each door is a special info point with a separate trigger area (polygon) for the open/closed state.
The bounding boxes are used when rendering the trigger area polygons (actually, could be auto-generated).
The impeded blocks are superpositioned on the searchmap, they block passage, vision (unless door is transparent) or
changing the door's state (unless door is sliding).
The opening/closing sounds of a door are modifiable, though there is a default one (PST has no default sounds).
If a door is hidden, then the default sound is different.
The cursor type applies when the mouse is over the trigger area of the door (both states have the same cursor).
If a door has a script assigned and the trap is detectable the trap detection difficulty determines the chance of
success. If the difficulty is exactly 100, then it is impossible to detect (a flaw in the original engine lets >100
values to be detectable). In the impossible case, a message (strref) will be displayed.
The trap removal difficulty is similarly handled. If trapflags is nonzero, then the trap is still active.
If Trapdetflags is nonzero, then the trap is still visible. (GemRB will implement the latter as a counter which
counts down until 0). The trap (if the script starts a spell) is fired from the launch point.
The key resource has meaning only if the door is locked. If it is empty, then the door cannot be unlocked by key.
The door is also openable by brute force, the difficulty for this is stored in lockremoval.
The actor who operates the door will walk up to the closest of the open locations.
Regionlink is a reference to a travel region which is blocked by the door, if the door is closed.
//not tested
Nameref is the name of the door in case of a dialog. DlgRef is the door's dialog.

The door flags are these:

Value          Meaning if set
-----          --------------
0x00000001 -   The door is closed (PST), the door is open (other games). When a door's state is changed,
 (OpenDoor/CloseDoor actions), its (trap) script is triggered.
0x00000002 -   The door is locked, the lock difficulty must be set to nonzero to have this any effect.
0x00000004 -   The script isn't removed when it is triggered.
0x00000008 -   The trap (script) is detectable (fair to set it for real traps).
0x00000010 -   Broken?
0x00000020 -   Can't close?
0x00000040 -   An info trigger is linked to this door.
0x00000080 -   Secret door
0x00000100 -   Secret door already found (purple outline)
0x00000200 -   The impeded doors are ignored concerning vision (door is transparent)
0x00000400 -   The key object is removed when unlocking the door
0x00000800 -   The impeded blocks are ignored when opening the door (sliding door)
0x00001000 -   ?
0x00002000 -   ?
0x00004000 -   ?
0x00008000 -   ?
```

### Effects.txt

```text
A kind of 'specification' for the IE game effects.
This description uses the IESDP effect structure definition with updates.

V1.0 effect struct (you need to convert it to V2 on the fly)
typedef struct {
  short feature; //opcode
  unsigned char target; //target type
  unsigned char power;  //level
  parameter par1;
  parameter par2;
  unsigned char timing; //timing method
  unsigned char resist; //resistance type
  long duration;  
  unsigned char prob2; //usually 100
  unsigned char prob1; //usually 0
  char resource[8];    //1. resource
  long count;
  long sides;
  long stype;
  long sbonus;
  long unknown2c; //unused in V1.0, but copied over to 2.0
} feat_block;

//effect body (V2.0 effects)
//please note that in an .eff file there is an additional header
//before these (the first 8 bytes are doubled)
Offset Size (data type) Description
0x0000 4 (char array) For on disk effects, this is a copy of the Signature field from the header. For embedded EFF V2.0 structures, this is zeroed out.
0x0004 4 (char array) For on disk effects, this is a copy of the Version field from the header. For embedded EFF V2.0 structures, this is zeroed out.
0x0008 4 (dword) Effect type
0x000c 4 (dword) Target type
0x0010 4 (dword) Power (level)
0x0014 4 (dword) NP1
0x0018 4 (dword) NP2
0x001c 4 (dword) Flags (timing method)
 0 - duration
 1 - permanent
 2 - while equipped (source of effect)
 3 - delayed duration (after delay duration)
 4 - delayed (after delay it is permanent)
 5 - special, delayed, unsaved
 6 - special, duration
 7 - special, ?
 8 - permanent, unsaved
 9 - permanent after death
 10 - trigger (just expired)

0x0020 4 (dword) Time (duration)
0x0024 2 (word) Probability 1
0x0026 2 (word) Probability 2
0x0028 8 (resref) resource
0x0030 4 (dword) die sides/max level
0x0034 4 (dword) dice count/min level
0x0038 4 (dword) save type (stype)
0x003c 4 (dword) save bonus (sbonus)
0x0040 4 (dword) Is Variable? (same as 0x2c in EFF V1.0)
0x0044 4 (dword) Spell School (used for dispelling)
0x0048 4*3 (dword) Unknown
0x0054 4 (dword) Resistance Type (resist)
0x0058 4 (dword) NP3
0x005c 4 (dword) NP4
0x0060 4*2 (dword) unknown
0x0068 8 (resref) VVC
0x0070 8 (resref) 3. resource
0x0078 4*2 (point) Source point
0x0080 4*2 (point) Target point
0x0088 4 (dword) Source type of effect (0 - none, 1 - item, 2 - spell)
0x008c 8 (resref) Source of Effect (used for equipping and dispelling)
0x0094 4 (dword) resource flags
0x0098 4 (dword) projectile
0x009c 4 (dword) item slot
0x00a0 32 (bytes) variable
0x00c0 4*2 (dword) unknown
0x00c8 4 (dword) Secondary Type (used for dispelling)
0x00cc 4*15 (dword) unknown


An effect's lifecycle:
(apply time)
1. Check if it affects the target
- if percentages don't match, drop it
- if level limits don't match, drop it (some effects don't have this)
- if resistable, check for resistance (once for an applied block)
- if saving throw applies, check for it (once for an applied block)
2. If it is a delayed effect
- precalculate the time of onset (in game time) (store it in the duration field).
- put it on the fx list
3. If it is an instant effect (some opcodes ignore delays, so they are always instant)

(in each update cycle in creatures)
1. copy the original stats to the modified stats
2. apply all effects in their original order
- if the effect isn't in time (delayed or delayed duration, 3 or 4), skip it
- if a delayed effect reached time: change it to permanent (i think this is a different permanent)
- if a delayed duration effect reached time: change it to duration
- if the effect is permanent (1 or 9), apply it (some effects couldn't be permanent, these effects just apply, then go away)
- if the effect reached end (duration), set a special timing method (10)
- if an effect reached expiration (10) remove it from the queue

(dispelling/removal)
There should be a way of:
1. Dispelling all by power level  ( remove all effects <= power level)
2. Dispelling all by source of effect ( remove all effects == soe)
3. Dispelling all or first that matches a spell school or secondary type
- there is a 'dispellable' flag in the effects which normally disables dispelling. But there should be a 'forced dispel' flag.
4  On death: remove all effects except (9)

(saving)
Effects that are not saved: 2 -'while equipped'


(probability, gemrb specific)
If the low probability field was set to 100, then the high probability field contains the
stat which determines the chance of the effect. For example:
100/136 would determine the chance of the effect based on the caster's detect illusions skill.
```

### Multithreaded_pathfinding.md

# Multithreaded pathfinding

The path calculation runs off the main thread, on a small pool of worker threads. Previously the whole search ran inline in `Path Map::FindPath()`, called directly from `Movable::WalkTo`, so the main thread was blocked for as long as the search took.
The pathfinding is the single most expensive operation happening during a frame, and every millisecond spent in the pathfinding algorithm previously landed directly in the frame time.

This system avoids it: the caller only asks for a path and picks the result up a tick or two later, so the search is not part of the frame at all.

The sections below introduce the important pieces in the order they depend on each other: first what a path request is, then how the algorithm was made callable off the main thread, then the data it is computed against, then the scheduler that ties those together, and finally the life cycle of a single request.

## A path request

The central concept is the *path request*. Previously, asking for a path and getting one were the same operation - `WalkTo` called `FindPath` and had the answer when the call returned. Those two are separate now: the caller files a request, and the answer arrives later.

A request is a self-contained description of one search, represented by `FindPathRequest`. It holds the source and destination, the requesting actor's searchmap position, its circle size, its walking speed, the pathfinding flags, the type of the operation that asked for it (and the requesting actor's script name for logging purposes).

All of that is *copied* into the request at the moment it is filed, on the main thread. This is the important property: a request carries values, not references into the game. The two pointers it does hold - the requesting `Movable` and the `Map` - are used for identity comparison only, to recognize "this is the actor that asked", and are never dereferenced on a pathfinding worker thread.

Every request carries a priority. Worker throughput is finite, so when several requests are pending at once, the order they are served in decides whose delay the player actually notices. A party member ordered to move is being watched directly and any lag is obvious; a background NPC wandering on the far side of the map is not. Priorities exist to spend the workers on the former first.

There are three queued levels, picked in `Actor::GetFindPathRequestPriority`:

1. `Highest` - party members.
2. `High` - NPCs in combat.
3. `Normal` - everything else: background wandering, random walks, repositioning.

Each level has its own queue, and a worker looking for work scans them in that order. In the first queue that holds anything unclaimed, it takes the request that has waited longest. The priority decides which queue is served and the age decides who goes first inside it. Requests handed over by the same `Sync` count as equally old, and among those the pick is arbitrary. A `Normal` request therefore waits for as long as anything more urgent is pending, which is the intended trade - it is also why a request cannot sit unanswered forever, see the expiry at the end of the life cycle below.

There is also a fourth priority value, `Immediate`, which doesn't have its own queue: when a request of this priority is issued, it bypasses the queues' system entirely and computes the path in-place, before the call returns. That is what the main thread uses when the game is configured to run without workers, and this could also be potentially used when certain part of a game would require to get an immediate path (for example some scripted events which would break when having delayed paths).

Filing a request returns a `FindPathRequestId` - a small value the caller keeps in order to poll for the result later, or to cancel the request.

## Making the algorithm callable off the main thread

A request is only useful if something can compute it away from the main thread, and with the algorithm as it was, nothing really could.
`FindPath` was a `Map` method that reached for live game state whenever it needed anything - the terrain, the traversability cache, the actors. None of that can be touched from another thread while the main thread keeps mutating it.

The whole algorithm lives in the `PathFinder` class now. It is fully static and holds no state of its own, it has no `Map` dependency, and everything it reads is passed in as an argument. This is what makes the rest possible: the algorithm reads only what it is handed, so it can be pointed at a copy of interesting parts the world instead of the live state. `Map` keeps its pathfinding methods, but they are now thin wrappers that pass `Map`'s own data down to `PathFinder`.

The per-run scratch storage inside `FindPath` (the open set, the closed set, the parents and the distances) used to be `static`, to avoid reallocating it on every call. It is `thread_local` now, so each worker keeps its own set and the reuse is preserved.

## The copy of the world: snapshots

Since a worker may not read live game state without guarding half of the engine with locks, it has to be given a copy. That copy is called a *snapshot*, and one is published per map, once a frame (when needed), by the main thread.

Three kinds of data are needed to run a search, and each one required something new to make copying it viable.

**The terrain.** `TileProps` holds the searchmap, the material map, the height map and the light map. It used to live inside `Map.h`; it has its own files now.
`OwningTileProps` is a deep copy owning its own buffer. It is needed because a worker has to *modify* the terrain it searches: before running the search it erases the requesting actor's own footprint from the searchmap, so that the actor does not block itself. That cannot be done to the live terrain while the main thread is drawing from it, so it is done to a private copy.

**The traversability cache.** This is a per-searchmap-tile record of how many actors cover a cell and whether any of them cannot be bumped.
Each actor contributes a token - 1 when it is bumpable, 15 when it is not - and the cell holds their sum, so 0 means empty and 15 or more means a non-bumpable actor is present. At searchmap resolution it is one byte per tile, small enough to copy outright when a snapshot is taken.

**The actors.** `ActorSearchMapData` is a small record holding a pointer for identity, the position, the searchmap position, the circle size and two flags. After a worker clears the requesting actor's footprint it has to repaint the footprints of neighboring actors that the erase may have clipped, and this is the data it needs to do that without ever touching an `Actor`.

Snapshots are handed to workers as shared handles rather than by value. When a new one is published the handle is swapped, so a worker still reading the previous snapshot is unaffected and keeps a stable, immutable view for as long as it needs to. The traversability data is the one exception, since it is updated in place and cannot be shared directly. It is re-snapshotted by the first worker that claims a request for that map after the data changed, which keeps the copy off the main thread, and every other worker claiming against the same version gets it for the cost of a mere refcount bump.

## The scheduler

`PathFinderScheduler` is the component that orchestrates the whole pathfinding system.
It owns the worker threads, manages queues, stores requests until a worker takes them, and publishes the snapshots.

All of its public methods must be called from the main thread; the workers only ever touch its internals and never reach into the live state.

It holds four things worth naming:

1. `incomingRequests` - a queue of requests filed during the current frame, not yet handed to anyone.
2. `workerScheduledQueuesByPriority` - one queue per priority, this is what the workers take from.
3. `workerFoundPaths` - one output slot per worker, each with its own mutex, this is where a worker publishes a finished result.
4. the per-map snapshots described above.

`PathFinderScheduler::Sync` is the once-a-frame handoff between the two sides, called at the end of `Game::UpdateScripts`. It refreshes the snapshots, moves the frame's incoming requests into the priority queues, collects whatever the workers finished, drops requests that were cancelled or have waited too long, and wakes the workers if there is anything left to take.

## Keeping the main thread unblocked

The whole point of introducing this system is to keep the search cost out of the frame time, and that can be easily wasted: a main thread which no longer waits for a path, but waits instead for a mutex some worker happens to be holding, has gained little to nothing. In order to prevent this, the rule, the scheduler is built around, is that the main thread must never wait on a worker.

This is possible because a *worker thread* touches shared state only twice per request, and never while it is performing any heavy computations. First at the start, to claim the request and take the snapshot handles it needs - both under the same lock, so it is one acquisition and not two. Then at the end, to publish the result.
The actual search happens between those two points and works only on immutable data, so it needs no synchronization at all.

That first synchronization point is the one that needs extra care. Every worker has to go through that lock, and a worker holds it for the whole selection phase, so with several of them cycling the main thread can arrive to find a queue of workers in front of it. The costs are not symmetric here: a worker that waits a moment before picking up its next request loses nothing, while a main thread that waits for workers, produces a hitch in the frame. For this reason the workers are the ones made to wait: the main thread raises a flag before it wants the lock, and a worker seeing that flag switches to a short `try_lock_for` and back off instead of queueing up. The main thread does not queue either - it takes the lock with a 5 ms deadline and retries next frame if it does not get in.

The second synchronization point needs no such protocol. Each output slot belongs to a single worker, so workers never meet there at all, and the main thread only ever try_locks the slots and takes whatever is ready. There is no queue that could form and nothing the main thread has to be protected from.

## How an actor waits for its path

`Movable` carries a `MovementState`, with four values: `NoMovement`, `FindPathScheduled`, `PathSearchFailed` and `Moving`. The first three all mean the actor is not walking; `HasMovementInProgress` (and `Scriptable::InMove`, which defers to it) is the test for "is this actor going anywhere", and answers true only for `Moving` and `FindPathScheduled`.

It is necessary because "the actor holds a path" and "the actor is going somewhere" stopped being the same thing. An actor waiting for its first path holds nothing yet, and an actor re-pathing holds an old path it is still walking. The path alone can no longer distinguish those cases.

The re-pathing case is worth spelling out: filing a new request does not clear the current path, and `DoStep` deliberately keeps walking it until the new one arrives. Stopping for the round trip would be plainly visible as an actor stutter, and it would happen constantly while chasing, since a chase re-paths every few frames.

`PathSearchFailed` exists for the opposite reason: a result has to outlive the frame it arrived in. The move actions in `Actions.cpp` and `GSUtils.cpp` give up on an unreachable destination with

```cpp
if (!actor->InMove() || actor->Destination != point) actor->WalkTo(point, ...);
if (!actor->InMove()) { actor->ClearPath(); Sender->ReleaseCurrentAction(); }
```

which the synchronous pathfinder satisfied by resolving the search between the two checks. Asynchronously the failure lands 1+ tick later, when the second check is long past, and the first check - seeing an idle actor - would refile the same request before the second one could ever fire. So a failed `WalkTo` search parks the actor in `PathSearchFailed` along with the destination it failed for. The next `WalkTo` for that same destination files nothing, drops to `NoMovement` and returns, and the action's `!InMove()` gives up exactly as it did in the legacy implementation. Any other destination clears the state and gets a real search.

## Life cycle of a path request

This section describes current logical flow of what happens in order, when a Movable wants to use the new pathfinder.

1. Something wants to move - the player, a script, or the actor's own AI - and calls `WalkTo`, `RunAwayFrom` or `AddWayPoint` on a `Movable`.

2. `Movable::ScheduleFindPath` builds the request, copying in everything the search will need. It has to happen now, on the main thread, because the worker must not read the actor later.

3. `PathFinderScheduler::RequestPath` cancels any request the same actor filed earlier, stores the new one in `incomingRequests` and returns its ID. The actor keeps the ID and switches movement state to `FindPathScheduled`.

4. At the end of the frame, `Sync` refreshes the snapshots, moves the request into the queue matching its priority, and wakes the workers.

5. Awaken worker takes the queue mutex, scans the queues highest priority first, claims the longest-waiting request nobody has taken in the first queue that has one, marks it as taken, grabs the snapshot handles and releases the mutex.

6. With no locks held, the worker copies the terrain out of its handle, clears the requesting actor's footprint from that copy and runs `PathFinder::FindPath`. If the search fails and the request allows it, it is retried once while ignoring other actors.

7. The worker locks its own output slot and moves the result in. The request stays in the queue, still marked as taken, so no other worker picks it up.

8. The main thread collects the result, either in `DrainCompletedPathsEarly` early in the next tick, before any actor is stepped, or in the next `Sync`. Whichever site collects it, reconciles it against the queues: if the request is no longer scheduled it was cancelled while being computed, and the result is dropped.

9. On its next `DoStep` the actor polls the state of his request ID, sees it is waiting, takes the result and hands it to `OnPathCalculated`, which applies it according to the request type - replacing the current path for a walk, appending for a waypoint - and switches the movement state to `Moving`. If nothing was found, a walk request goes to `PathSearchFailed` (see above) and the other request types go back to `NoMovement`.

A request that is never answered is dropped after 60 frames and reported as "no path found", so an actor cannot wait forever. If a request leaves the scheduler for any other reason - the most realistic one being the map it belonged to getting unloaded - the actor notices on its next `DoStep` that the scheduler no longer knows the id, and resolves its own state instead of waiting.

## Configuration

There are 2 config knobs.

`PathfinderThreadsCount` - how many worker threads to spawn. Correct values range from -1 to 65535:

| value     | meaning                                         |
|-----------|-------------------------------------------------|
| `-1`      | automatic detection (the default)               |
| `0`       | the path calculations run on the main thread    |
| `1-65535` | set explicitly how many workers will be spawned |

The automatic detection runs when the configuration is loaded and comes down to `Clamp(hardware_concurrency() - 1, 2, 8)`: one worker per hardware thread beyond the one the main thread needs. Any explicit value in the config file wins, including 0.

The top of the user provided range is a limit on `uint16_t` feeding to `PathFinderScheduler::Start()`.

`PathfinderMainThreadMode` - what the main thread should do when there are no workers. It is ignored completely as long as at least one worker was spawned. Two values:

**`immediate`** computes the path inside the request call, before it returns, and hands the result straight to the actor. The queues, the snapshots and the delivery delay are not used at all. This is the closest to the legacy behavior: the actor starts moving in the same tick it was ordered to, and the search cost sits in the frame time.

**`queued`** runs the whole scheduler as usual - the request goes into a queue, a snapshot is taken, the result is published into an output slot and collected a tick or two later - except that the worker side is driven by the main thread itself, from inside `Sync`. The timing matches the multithreaded case exactly; the only thing missing is the concurrency.

The distinction matters when hunting a bug, because the three configurations differ in exactly two properties and can be used as a bisection:

| configuration          | delayed delivery | concurrent |
|------------------------|------------------|------------|
| N workers              | yes              | yes        |
| 0 workers, `queued`    | yes              | no         |
| 0 workers, `immediate` | no               | no         |

If something misbehaves with workers enabled, switching to `queued` tells which half it came from. Still reproduces - the cause is the delayed delivery or the scheduler logic, and threading is not involved at all. Disappears - it is a data race or an ordering problem between threads. Dropping further to `immediate` takes the new timing away as well, so anything still reproducing there was not introduced by this system.

`queued` is a diagnostic mode, not something to ship: the search still runs on the main thread, so it costs roughly what `immediate` costs, and on top of that the result arrives late. It is strictly worse than `immediate` for a player and strictly more informative for a developer.

If thread creation fails, the mode follows the number of workers actually spawned, so a failed start still lands in a working configuration rather than breaking.

## Other notes

The delivery delay is a real behavioral change against the legacy implementation, and not merely an implementation detail. An actor ordered to move does not start moving in the same tick anymore; it starts one or two ticks later. Everything downstream of that had to be adjusted, most notably the failed-search handling: the legacy `WalkTo` knew immediately whether a path was found, while now that answer only arrives with the result, so things like the path-retry budget are counted when the result lands.
If anything would ever collapse due to introduction of this system, the game can always switch to the `immediate` requests' priority for a certain section.

`Scriptable::InMove` now tests the movement state rather than path emptiness, so an actor waiting for a path counts as being in move. Without that, a caller could raise a second, conflicting order into the window before the result arrives.

Cancelling a path request is now handled by `Movable`, including on destruction, so an actor cannot leave a request behind pointing at itself. Deleting a `Map` purges every request, result and snapshot belonging to it first, under the pathfinder lock, so no worker can be holding anything that refers to it.

### Note on configuration

#### Thread scaling 

Generally no performance difference between 1-3 threads on any reasonably modern system. 
Advice: if a system has support for 4+ HW threads, set number of workers to minimum 3. For systems with HW support for less than 4 threads, set it to 2.
One worker thread may not keep up with the piling up requests in very NPC heavy scenarios.

`PathfinderThreadsCount=-1` applies this automatically, in `DetectPathfinderThreadsCount()` (`InterfaceConfig.cpp`), unless the config file says otherwise.

The lower bound of 2 holds even on machines with fewer than 2 hardware threads to spare. Dropping to a single worker there could be functionally harming: weak hardware is where each worker is slowest, so it is the least able to absorb a burst of requests, and some extreme cases can saturate one worker on a machine like a Raspberry Pi.

The upper bound of 8 is about balance between handling requests' burst and keeping the workers resources (contention for the requests and memory needed per-worker) under control. Ordering the whole party to move, files up to 6 requests in a single frame, all at `Highest` priority, and nearby wandering NPCs add more on top. A machine with 9 or more hardware threads has the cores to answer a whole party move in one go, so it is allowed to.

Note that `hardware_concurrency()` reports online CPUs and does not account for affinity masks or container CPU quotas, so a process restricted to fewer cores than the machine has may still be given more workers that it should.

#### Single-threaded modes

The immediate mode turns out to be better in terms of perf, than the legacy implementation. This comes as a little surprise to me, but it must be the changes to the traversability cache that paid this difference.
The queued with 0 threads was expected to be slower: we must pay the cost of maintaining the whole queues machinery on top of existing path searches, but the results show also it's comparable or sometimes better.

### Projectile.txt

```text
Projectile extension flags for GemRB

These flags reside in the .pro format on offset 0x2c

1       Bounce from walls
2       Continue on original path as travel projectile after explosion
4       Freeze as travel projectile after explosion
8       No travel path (move to destination immediately, thus skipping the travel phase)
16      Trail bams got the same orientation behaviour as the travel bam
32      Curved path 
64      Random starting frame for travel projectile
128     Pillar type projectiles (instead of orientations, the cycles are drawn vertically on top of each other)
256     Half transparent travel projectile (not blend, but could be combined with it)
512     Static tinted travel projectile
1024    Create another projectile with an ID one less than the current one (missile iteration)
2048    Tile the whole area of effect with the travel bam
4096    Freefalling trajectory (appears horizontally over the target)
8192    Incoming trajectory (appears diagonally over the target)
16384   The area of effect is a line from source to target
32768   The area of effect is a line (wall) crossing target, ahead of source
65536   Draw behind (under) the target
0x20000 Draw pop in/hold/pop out animation sequence
0x40000 Internal flag for 0x20000 (after pop in phase was done) - could be used to play 2 phases, first shadow, then travel bam
0x80000 Slowly fade out a freezed projectile (used with flag 0x4)
0x100000 Display string in setup (string reference is stored on offset 0x30)
0x200000 Random movement instead of path

These fields are in the .pro format in the Extension structure:
0x228 - ResRef - spread animation (RESOURCE2 in areapro.2da)
0x230 - ResRef - secondary animation (RESOURCE3 in areapro.2da)
0x238 - ResRef - area sound (SOUND2 in areapro.2da)
0x240 - Dword  - flags in areapro.2da

Other areapro.2da fields
0x21c - ResRef - RESOURCE1
0x208 - ResRef - SOUND1

See areapro.2da for more information.
```

### Triggers.txt

```text
Door          Container    Travel   Trap              Info     Actor
LastEntered       Opened        -            -        Entered/IsOverMe  -        LastHitter
LastTrigger       Closed        -            -        -                 Clicked  LastSummoner
LastUnlocked      Unlocked      -            -        -                 -        LastTalkedTo
LastDisarmFailed  DisarmFailed  DisarmFailed -        DisarmFailed      -        LastTarget
LastDisarmed      Disarmed      Disarmed     -        Disarmed          -        LastAttacker
LastOpenFailed    OpenFailed    OpenFailed   -
              PickPocketFailed
```


## 8. Complete `.2DA` Tables Specifications

### `areapro.2da`

```text
Description: This table lists resource data for area projectiles. The original engine had these hardcoded in the .exe

Columns -
   RESOURCE1 - A BAM resref which is drawn in the entire area of effect.
   RESOURCE2 - A VVC (or BAM) resref which is drawn in the center of effect once.
   RESOURCE3 - An alternate animation (named recoil without better name)
   SOUND1    - Explosion sound (played on first explosion)
   SOUND2    - Area sound (played on subsequent explosions)
   FLAGS     - a bitfield which alters the way the resources are drawn

Values for the FLAGS bitfield -
   1       - RESOURCE1 is recoloured by the gradient set in the projectile
   2       - fills the entire area of effect randomly, otherwise it is a (spreading) circle
   4       - no spreading, the filler graphic is already at its destination, otherwise it starts from the center
   8       - RESOURCE2 is recoloured by the gradient set in the projectile
   0x10    - repopulate children that vanished
   0x20    - the child projectiles need gradient colouring
   0x40    - draw RESOURCE3 projectiles too (halves the number of children as well)
   0x80    - double the number of child projectiles
   0x100   - if none was affected by this projectile, apply a spell of same name on the caster
   0x200   - multiple directions
   0x400   - limit affected targets by total HD
   0x1000  - tiled animation
   0x2000  - play once

areapro.2da data could be completely incorporated into the projectile file, it is supplied
only for some BG2 spells that don't use the extended projectile format.

Use 255 for "Set off animation" in the projectile area extension in DLTCEP to avoid using
this table accidentally.

See projectile.txt for more information.
```

### `avatars.2da`

```text
Description: This table lists the avatar animations. PST has a slightly different animation scheme, this could be turned on by the OneByteAnimationID option (in gemrb.ini). When it is on, the high byte of the animation ID will control the palette flag thus eliminating the need of the PALETTE column.

[ Note: apparently, PST is more complicated than that:
Foundry gears:    0x2000
Iron Golem:       0x3000
Mortuary ghost:   0xD400
Pillar of Skulls: 0xF000
black abishai:    0xE000

The only normal one of them is black abishai, the others are all somewhat special. For example, Pillar of Skulls consists of two BAMs, POSMAIN and POSSHAD (the pillar and its shadow, both animated). See ANIMATE.IDS. ]


Columns: AT_1 - first armour level animation prefix
	 AT_2 - second armour level animation prefix
	 AT_3 - third armour level animation prefix
	 AT_4 - fourth armour level animation prefix
         TYPE - the animation scheme 

0 - Many files, this is the avatar animation of BG2.
1 - The whole animation is in one file. Scheme is: [NAME][G1]. There are 16 orientations.
2 - The whole animation is in four files. Scheme is: [NAME][G1-2][/E].
3 - The whole animation is in two files. Scheme is: [NAME][G1][/E].
4 - Many files (similar to 0), but all with G. Scheme is: [NAME][G][1-2][1-6].
5 - Six files contain the whole animation. Scheme is:[NAME][G1-3][/E] (example: MOGR)
6 - BG2 style animation. Scheme is:[NAME][ACTIONCODE][/E]. The G1 code contains many sequences. (5 orientations).
7 - Bird animations, one file, only movement with orientations.
8 - Six files contain the whole animation. Scheme is:[NAME][G1-3][/E]. The sequences are different from 5. (example: MCAR)
9 - IWD style animation. Scheme is:[NAME][ACTIONTYPE][/E]. The main difference from 6 is that instead of G1, it has separate bams for many actions. (9 orientations).
10 - The whole animation is in two files [NAME][G1][/E]. Used for some low res static BG1 animations like the horse and cow. It lacks the walking animations of type 3.
11 - large 2x2 animations (wyvern and balor)
12 - huge 3x3 dragon animations
13 - 15 reserved for non pst anims
16 - full PST style animation. Scheme is:[C/D][ACTIONTYPE][NAME][B]
17 - stand still animation (no orientations)
18 - stand still animation with orientations
19 - full PST animation without different stc/std sequences

PST ACTIONTYPE:
AT1, AT2
C2S
CF1, CF2
DFB
GUP         Get Up
HIT         Hit
MS1, MS2
RUN         Run
S2C
SF1, SF2
SP1 .. SP4
STC         Fight Stance?
STD
TK1 .. TK6  Talk
WLK         Walk

        SPACE - the personal space of the creature
      PALETTE - set it to 1 if the animation has its own palette (0 for fake colored avatars). 
Not needed if OneByteAnimation was set.
         SIZE - Used for selecting possible weapon animation BAMs.
Not needed if OneByteAnimation was set.

Rows: each row begins with a hexadecimal Animation ID. One or two bytes.

Example: the wyvern animation
           AT_1       AT_2       AT_3       AT_4       TYPE       SPACE      PALETTE
0x1000     MWYV       MWYV       MWYV       MWYV       2          5          1
```

### `item_use.2da`

```text
Description: This table lists special items that won't be dropped by certain actors.

Columns:
USER   - the scripting name of the playable character
STRREF - the displayed string
FLAGS - usability bitfield
  1 - named actor cannot remove it
  2 - anyone else cannot equip it
  4 - can only swap it for something else
  
Rows: Item resrefs
```

### `itemsnd.2da`

```text
Description: This table assigns sounds to item types. The itemtypes must be defined by itemtype.2da. The last four itemtypes are reserved for armourlevel based sounds of body armors.

Columns: Sound resource references for the TAKE and the DROP sound. The remaining ones are set in weapons for swing sounds.

Rows: Item types. They must follow the item types in itemtype.2da. There must be four extra item types at the end:
DEFAULT
LEATHER
CHAIN
PLATE
```

### `itemtype.2da`

```text
Description: This table assigns item types to inventory slot types. It tells which item may go into which inventory slot. The slot types are the bit values of slottypes.2da
   1 - helm (or earring in pst)
   2 - armour
   4 - shield
   8 - gauntlet
  16 - ring
  32 - amulet
  64 - belt
 128 - boot
 256 - weapon
 512 - quiver
1024 - cloak
2048 - quick item

Columns:  Slot types. They must follow in the same order in any engine, you may add additional columns if needed. (Probably only in PST).

Rows: Item types. They must follow the natural order of item types as of the original engine.
```

### `itemuse.2da`

```text
Description: This table lists the item usability flags.

Columns:
STAT   - the stat which affects the bits
FILE   - the file which contains the usability values assigned to the stat values
MCOL   - the stat values
VCOL   - the usability values
WHICH  - which bitfield group is affected (could be only 0 or 1)

Rows: Item resrefs
```

### `magesch.2da`

```text
Description: This table lists the mage schools pickable in the game.

Columns - 
NAME_REF  - the name of the mage school
CAP_REF   - the capitalized name of the mage school
DESC_REF  - the description of the mage school
KIT       - the mage school kit value (also used as usability flag)

Rows - mage schools
```

### `overlay.2da`

```text
Description: This table lists the hardcoded overlay animations.

Columns:
- lower: affects Z-ordering; 1 if it should be drawn as a shield (below the actor), 0 if it should be drawn as an overlay
- flags: bit 0 enables drawing of the overlay for invisible creatures

Rows - resrefs for each overlay type (the slots are mandatory)
```

### `pdolls.2da`

```text
Description: This table lists the paperdolls linked to each avatar animation ID.

Columns -
 LEVEL1-4 - the paperdoll for each armour level
 SIZE     - the size suffix (for equipment layers)

Rows - animation IDs
```

### `pictures.2da`

```text
Description: This table lists the pickable portraits and the default colours for the avatar, based on the portrait icon.

Columns -
 GENDER - male of female portrait (the gender stat)
 HAIR   - the default hair colour
 SKIN   - the default skin colour
 MAJOR  - the default major robe colour
 MINOR  - the default minor robe colour

Rows - 
 portraits
```

### `proftype.2da`

```text
Description: This table contains itemtype->weapon proficiency mapping.

Columns - 
PROFICIENCY - the weapon proficiency index (not a stat number).

Rows - item types, make sure it is continuous from zero.
```

### `qslots.2da`

```text
Description: This file contains the default action buttons based on class.
This file is inherited from IWD2, although IWD2 uses a slightly different version.
The columns of the table contain the nine modifiable actions for each class.
A value of 100 means an unavailable slot.
The values may be 0-31, and represent the first 32 rows of guibtact.2da

Columns: the quick slots

Rows: the classes

See also: guibtact.txt
```

### `races.2da`

```text
Description: This table lists the playable races in the game. 

Columns - 
NAME      - the name of the race
UPPERCASE - the capitalized name of the race
DESCSTR   - the description of the race
ID        - the race stat value
USABILITY - the item usability flag

Rows - races
```

### `randitem.2da`

```text
Description: The randitem.2da file serves as a compatibility switch between different engine versions. It contains the ResRef for the gold item and it is the root table for random item tables. Two major random item distributions are allowed: multiple tables or single table. To have a single table, the second row (RND) must contain two ResRefs.
More rows will follow with the table prefixes. The table prefixes must not exceed 6 characters in length. It may also contain two ResRefs for original game engine single treasure tables (no suffix).

Columns: RESREF         - the table names 
         FURY_MODE      - use these values in the highest difficulty level

Rows:    GOLD - it must be the first row, and contains the gold ResRef. When the system needs the gold item, it will use this ResRef.
         RND  - if numeric, it contains the number of treasure tables which employ a numerical suffix (like rndequ01). If text, it contains table ResRefs.
<additional>  - if RND was numeric, there follows x table suffixes

Example (BG2):
           RESREF     FURY_MODE
GOLD       MISC07     
RND        5          5
RNDEQU     RNDEQUIP   RNDEQUIP
RNDMAG     RNDMAGIC   RNDMAGIC
RNDSCR     RNDSCROL   RNDSCROL
RNDTRE     RNDTREAS   RNDTREAS
RNDWEP     RNDWEP     RNDWEP

Example (IWD2):
           RESREF    FURY_MODE
GOLD       MISC07
RND        RT_NORM   RT_FURY
```

### `restmov.2da`

```text
Description: This table lists the resting and day/night switching movies.
The resting movie index is determined by 3 bits of the areatype. (CITY/FOREST/DUNGEON).
Day/night switching occurs only for areas marked by the EXTENDED_NIGHT flag (also in areatype).
The original engine showed only a single switching movie (for a city environment), but
GemRB allows for 8 different movies (based on the areatype bit combinations).

Columns - 
 resting movies
 day switching movies
 night movies

Rows - The movie resource references for each areatype.
```

### `savegame.2da`

```text
Description: This table lists save game name prefixes used by the SaveGame() action.
```

### `script.2da`

```text
Description: This table describes how the script file objects and triggers look like.

Columns: <N/A>

Rows:
 OBJECT_IDS_COUNT   - the count and name of the IDS identifiers (ea, general, race...)
 MAX_OBJECT_NESTING - the maximum number of object filters

 ADDITIONAL_RECT    - 1 if the object has additional rectangle parameter

 EXTRA_PARAMETERS_COUNT  - the number of IDS after the string parameter

 TRIGGER_POINT      - 1 if the triggers contain an extra point parameter
```

### `skills.2da`

```text
Description: This table is used by the character generator (and when leveling up).
It lists the thieving skills.

Columns - rogue classes or kits

Rows - distributable points and skills

The clskills.2da table's THIEFSKILL column contains the reference to this table.
Theoretically it is possible to have different tables per class.
```

### `skillsta.2da`

```text
Description: This table is used by the CheckSkill gamescript trigger to translate skills to stats. The guiscript for character generation in IWD2 also uses it.
```

### `slottype.2da`

```text
Description: This table must have rows equal to the number of itemslots in a creature. 

Columns:
       SLOTTYPE - connects the itemslots to item types (see itemtype.2da). If a bit is set to 1, the slot may carry a specific item type. -1 means all (inventory slot). The core system uses this column to determine slot types.
       ID - usually the ControlID of the slot on the inventory screen, but your script may use it differently. (For example PST is a bit different).
       RESREF - usually a bam ResRef of the background image of the slot in the inventory screen. (Your script may use it differently).
       TOOLTIP - usually a tooltip StrRef, but your script may use it differently.
       EFFECT - whether the slot is an equipping slot (for equipping effects)
       FLAGS  - fine tuning of slot mechanics:
         - 0: normal
         - 1: this slot cannot be stolen from (used for eg. the fists slot)
         - 2: use SetPicture instead of SetBAM (supports more file formats)
       SAVEORDER - order in which slots and their indices are saved in the CRE file

Rows: each row represents a creature item slot, even unused or invisible slots must be represented.

Example (BG2):
           SLOTTYPE   ID         RESREF     TOOLTIP    EFFECT   FLAGS
10         0          0          *          0          2        0
6          1          13         STONHELM   11999      7        0
1          2          11         STONARM    11997      1        0
...
```

### `spells.2da`

```text
Description: This table lists the highest .spl learnable at the given level.

Columns - 
1-9 - the level to limit

Rows - the types of spells to limit (MAGE, PRIEST, INNATE)
```

### `splprot.2da`

```text
Description: This table implements spell resistances based on a simple condition of the target's stats.
One row defines a certain 'semi-hardcoded' condition. For iwd/iwd2 these conditions were hardcoded into the engine.

Columns - 
STAT      - the name or number of the stat
VALUE     - a value which has to match the stat
RELATION  - a symbol for the comparation to be performed
COMMENT   - unused by GemRB, it is just a reminder

Rows - spell immunity conditions used by some iwd effects.

Stat names are coming from stats.ids
Stats over 255 (0x100 and above) are not real stats, but either virtual stats, or
composite conditions.


0x100   - caster is source of the spell (spell effect won't affect self)
0x101   - caster isn't source of the spell (spell effect won't affect others)
0x102   - the personal space of the target, set in avatars.2da  (SPACE column)
0x103   - both rows are true (the two fields designate 2 other rows in this file)
0x104   - neither rows are true (similar to 0x103)
0x105   - only the lowest 2 bits of alignment are calculated
0x106   - area flags (outdoor, forest, etc)
0x107   - daytime flag
0x108   - caster and target EA relation (using the EA fields to calculate this)

See IESDP for further modes added in the EEs:
https://gibberlings3.github.io/iesdp/files/2da/2da_bgee/splprot.htm

The relation could be
0       - less or equal
1       - equal
2       - less
3       - greater
4       - greater or equal
5       - not equal
6       - binary less or equal (all bits of left side are in right side)
7       - binary more or equal (all bits of right side are in left side)
8       - binary intersect (left and right side has at least one common bit)
9       - binary not intersect (left and right side has no common bits)
10      - binary more (left side has bits that are not in right side)
11      - binary less (right side has bits that are not in left side)

See also: featreq
```

### `splspec.2da`

```text
Description: This table lists spells with special properties.

Columns
- the bit mask of the spell's properties:
  1 - spells with identification properties
  2 - spells that can be used while silenced
  4 - spells that can't be used during a wild surge
  8 - spells that are autocast on rest (targeting only injured party members)
 16 - spells that are autocast on rest (whole party; special case for healing estimation)
 32 - spells that require their ability header targets changed to area (knock)

- amount and bonus_limit are currently only used for healing on rest. The
  first holds the expected value of the healing die (eg. 2d8), the other
  the caster level bonus limit (iwd2 cure light wounds adds up to +5).

Rows - spell resrefs

See also: itmspec, HasSpecialSpell
```

### `stances.2da`

```text
Description: Using this table you can override the animations for certain stances for specific avatars.

Columns:
STANCE - the stance ID to override
OVERRIDE - the stance ID to use instead

Rows:
Each row can be used to override one stance for one animation. If you need to override multiple stances for the same animations, add one row for each override.

Example:
(Kobold from BG1 - don't use ATTACK_JAB because that animation is for SHOOT)
0x8200     13         12
```

### `start.2da`

```text
Description: This table is a layer of indirection to support various startpos.2da configurations. It simply describes the used row labels for startpos.2da 

Columns - 
XPOS  - x position labels
YPOS  - y position labels
AREA  - starting area labels
ROT   - optional facing direction labels

Rows - 
NORMAL    - data for a normal game starting positions
TUTORIAL  - data for the tutorial starting positions
EXPANSION - data for the expansion only game starting positions
```

### `states.2da`

```text
Description: strrefs for character state names. 

Columns: (keys)   - bitmask for particular state
         NAME_REF - strref for name of this state

Rows: each row maps one state bit (as a bitmask) to its strref

Example (PST):
			NAME_REF
0			67220
1			59824
2			59825
4			59826
8			59830
16			59831
...
```

### `strings.2da`

```text
Description: This table lists the hardcoded string constants used by the core engine.

Columns - (optional) flags: used by pst to handle per-pc constants (separate voice acting)

Rows - string references for each slot. (The order is mandatory).

Flags:
- 0: nothing special, same as other games, one string for everyone
- 1: use relative strref instead of main one for PCs (TNO is main, then: Morte, Annah, Dakkon, FFG, Nordom, Ignus, Vhailor)
- 2: use relative strref instead of main one for PCs and NPCs (index just after Vhailor)
- STRREF:STRREF: use strrefs only for TNO (main), Annah, NPCs (-1 for none)
```

### `terrain.2da`

```text
Description: This table describes how the pathfinder must handle the searchmap entries. Also it sets the cost of reaching a neighbouring point.

Columns: <N/A>

Rows: The first row contains 16 bitfields, one for each search map value. The bits make it possible to have an opaque, but passable area (but this isn't too meaningful).
1 - passable (can walk through)
2 - travel region
4 - opaque (can't see through)
8 - sidewall (blocks sight specially)
(As you can see 14 marks the travel region).
The second row contains the cost of walking straight, and the additional cost of walking diagonals.

Example (BG2):
         0 1 2 3 4 5 6 7 8 9 a b c d e f
PASSABLE 4 1 1 1 1 1 1 1 0 1 8 0 0 0 3 1
COST  10 4
```

### `textscrn.2da`

```text
Description: This table defines various attributes of text screens used in the games.

Columns:
WINDOW - window ID from the GUICHAP pack
MUSIC - music to play
STRING - string to display on the console

Rows:
Each row describes one textscreen 2da file.

Example (BG1):
CHPTXT1     1         CHAPTER   17556
```

### `wildmag.2da`

```text
Description: This table lists spells that are used when wild magic surges occur. The original engine had these hardcoded in the .exe.

The row name corresponds to the required roll. The 100th row will be ignored, since a roll of 100 or more signifies a normal cast.

Columns -
   SPELL   - A spell resref (to be cast instead) or one of the special codes below.
   STRREF  - The string to be displayed when the surge occurs (eg. "Oops, is that a Pit Fiend?")
   COMMENT - unused

The syntax of the SPELL column is as follows:
  - SPELLREF (use this spell instead)
  - +SPELLREF (cast this spell first, then the chosen one)
  - ID.parameter (use hardcoded feature number ID, passing a parameter)

Possible values for ID are -
   0 - cast spell //parameter// times
   1 - change projectile to parameter
   2 - also target (caster)
   3 - roll on this wild surge table //parameter// times
   4 - change target to parameter
   5 - use a random target
   6 - change the spell saving throws by //parameter//
   7 - cast a random known spell
   8 - set the projectile speed to //parameter// percent

2 and 4 can take any effect target type as the parameter.
```

