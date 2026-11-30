# Scripting & Engine API Reference {#scripting_reference}

Exhaustive reference extracted directly from GemRB's GameScript compiler (`GameScript.cpp`, `Actions.cpp`, `Triggers.cpp`, `Objects.cpp`) and Python GUIScript plugin (`GUIScript.cpp`).

- **BAF / BCS Actions:** 624
- **BAF / BCS Triggers:** 421
- **Object Specifiers:** 139
- **Effect Opcodes:** 354
- **GemRB Python GUIScript Functions & Widget Methods:** 280

---

## 1. BAF / BCS Syntax & Object Targeting

Infinity Engine area, creature, and trigger scripts follow an event-driven condition-response block model:
```baf
IF
    Global("VaultUnlocked", "GLOBAL", 0)
    See(Player1)
THEN
    RESPONSE #100
        DisplayStringHead(Myself, 42)
        StartDialogueNoSet(Player1)
END
```

- Conditions inside `IF ... THEN` are implicitly ANDed. Prefix `!` to negate any trigger, or use `OR(n)` to OR the next `n` triggers.
- `RESPONSE #<weight>` picks randomly by weight across multiple response blocks in a triggered rule.
- Object targeting accepts symbolic IDs (`Myself`, `Player1`, `NearestEnemyOf(Myself)`), script names (`"guard01"`), or 7-tuple IDS filters (`[EA.GENERAL.RACE.CLASS.SPECIFIC.GENDER.ALIGNMENT]`, e.g. `[ENEMY.HUMANOID]`).

### Registered Object IDS Resolvers
`align` (`ID_Alignment`), `alignmen` (`ID_Alignment`), `alignmnt` (`ID_Alignment`), `avclass` (`ID_AVClass`), `class` (`ID_Class`), `classmsk` (`ID_ClassMask`), `ea` (`ID_Allegiance`), `faction` (`ID_Faction`), `gender` (`ID_Gender`), `general` (`ID_General`), `race` (`ID_Race`), `specific` (`ID_Specific`), `subrace` (`ID_Subrace`), `team` (`ID_Team`)

---

## 2. Complete BAF / BCS Actions Reference (624 Actions)

| ID | Signature | Flags | Description |
|---:|---|---|---|
| `1` | `ActionOverride(O:Actor*,A:Action*)` | `AF_INVALID` | Executes GemRB `GameScript::NoAction`. |
| `3` | `Activate(O:Object*)` | `0` | Executes GemRB `GameScript::Activate`. |
| `4` | `ActivatePortalCursor(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ActivatePortalCursor`. pst action |
| `5` | `AddAreaFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::AddAreaFlag`. |
| `6` | `AddAreaType(I:Val1*)` | `0` | Executes GemRB `GameScript::AddAreaType`. |
| `7` | `AddExperienceParty(I:Val1*)` | `0` | Executes GemRB `GameScript::AddExperienceParty`. |
| `8` | `AddExperiencePartyCR(I:Val1*)` | `0` | Executes GemRB `GameScript::AddExperiencePartyCR`. this needs moncrate.2da, but otherwise independent from GFFlags::CHALLENGERATING |
| `9` | `AddExperiencePartyGlobal(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::AddExperiencePartyGlobal`. |
| `10` | `AddFamiliar()` | `0` | Executes GemRB `GameScript::AddFamiliar`. all familiars. Being in this list enables a majority of the engine's special casing regarding familiars. The actions exist because changing EA directly doesn't update the "familiar" list. The engine adds a creature with EA=3 to the familiar list on unmarshal, but not automatically during gameplay. We don't need such a list, since we can just check EA. |
| `11` | `AddFeat(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddFeat`. addfeat will be able to remove feats too (the second int parameter is a value to add to the feat) |
| `12` | `AddGlobals(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::AddGlobals`. |
| `13` | `AddHP(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::AddHP`. |
| `14` | `AddJournalEntry(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::AddJournalEntry`. the third parameter is a GemRB extension |
| `15` | `AddKit(I:Val1*)` | `0` | Executes GemRB `GameScript::AddKit`. removes previous kit, adds new |
| `16` | `AddMapnote(P:Target*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddMapnote`. ees support mapnotes.ids |
| `17` | `addmapnotecolor(P:Target*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddMapnote`. ees support mapnotes.ids |
| `18` | `addpartyexperience(I:Val1*)` | `0` | Executes GemRB `GameScript::AddExperienceParty`. |
| `19` | `AddSpecialAbility(I:Val1*)` | `0` | Executes GemRB `GameScript::AddSpecialAbility`. The integer parameter is a GemRB extension, if set to 1, the player gains experience for learning the spell |
| `21` | `AddStoreItem(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddStoreItem`. |
| `20` | `AddSuperKit(I:Val1*)` | `0` | Executes GemRB `GameScript::AddSuperKit`. doesn't remove old kit |
| `2` | `AddWayPoint(P:WayPoint*)` | `AF_BLOCKING` | Executes GemRB `GameScript::AddWayPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `22` | `AddWorldmapAreaFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::AddWorldmapAreaFlag`. |
| `24` | `AddXP2DA()` | `0` | Executes GemRB `GameScript::AddXP2DA`. |
| `25` | `AddXPObject(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddXPObject`. |
| `26` | `AddXPVar()` | `AF_INSTANT` | Executes GemRB `GameScript::AddXPVar`. Instant (`AF_INSTANT` — executes immediately without queuing). |
| `27` | `AddXPWorth(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::AddXPWorth`. |
| `28` | `addxpworthonce(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::AddXPWorth`. |
| `393` | `AdvanceTime(I:Seconds*)` | `0` | Executes GemRB `GameScript::AdvanceTime`. iwd2 advance time with a constant This is in seconds according to IESDP |
| `29` | `allowarearesting(I:Val1*)` | `0` | Executes GemRB `GameScript::SetAreaRestFlag`. |
| `31` | `Ally()` | `0` | Executes GemRB `GameScript::Ally`. |
| `301` | `AmbientActivate(O:Object*,I:State*Boolean)` | `0` | Executes GemRB `GameScript::AmbientActivate`. according to IESDP this action is about animations PST's SetCorpseEnabled also handles containers, but no one uses it |
| `32` | `AnkhegEmerge()` | `AF_ALIVE` | Executes GemRB `GameScript::AnkhegEmerge`. |
| `33` | `AnkhegHide()` | `AF_ALIVE` | Executes GemRB `GameScript::AnkhegHide`. |
| `34` | `ApplyDamage(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::ApplyDamage`. |
| `35` | `ApplyDamagePercent(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::ApplyDamagePercent`. |
| `36` | `ApplySpell(O:Object*,I:Val2*)` | `AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ApplySpell`. |
| `399` | `ApplySpellPoint(P:Target*,I:Spell*Spell)` | `0` | Executes GemRB `GameScript::ApplySpellPoint`. gemrb extension |
| `37` | `AttachTransitionToDoor(O:Object*)` | `0` | Executes GemRB `GameScript::AttachTransitionToDoor`. |
| `38` | `Attack()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::Attack`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `39` | `AttackNoSound()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::AttackNoSound`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `40` | `AttackOneRound()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::AttackOneRound`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `41` | `AttackReevaluate(I:Val1*,I:Val3*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::AttackReevaluate`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `42` | `backstab()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::Attack`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `43` | `BanterBlockFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::BanterBlockFlag`. |
| `44` | `BanterBlockTime(I:Val1*)` | `0` | Executes GemRB `GameScript::BanterBlockTime`. |
| `148` | `BashDoor(O:Object)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::BashDoor`. Blocking (`AF_BLOCKING` — holds action queue until finished). this will force bashing the door, if bend bars check is successful, it will unlock the door and sets the broken flag |
| `45` | `BattleSong()` | `AF_ALIVE` | Executes GemRB `GameScript::BattleSong`. |
| `46` | `Berserk()` | `AF_ALIVE` | Executes GemRB `GameScript::Berserk`. |
| `47` | `BitClear(S:Str1*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::BitClear`. |
| `48` | `BitGlobal(S:Name*,S:Area*,I:Val1*,I:Val2*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::BitGlobal`. |
| `51` | `bitset(S:Str1*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBOr`. |
| `178` | `BreakInstants()` | `AF_BLOCKING` | Executes GemRB `GameScript::BreakInstants`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `52` | `buystuff()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `53` | `calllightning(O:Object*)` | `0` | Executes GemRB `GameScript::Kill`. |
| `54` | `Calm()` | `0` | Executes GemRB `GameScript::Calm`. All Calm() does is apply op4 on the target as if it was applied by the script runner NB: if berserking was caused by panic, we don't also cure the panic or stop any attacks |
| `55` | `ChangeAIScript(I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeAIScript`. |
| `56` | `ChangeAIType(O:Object*)` | `0` | Executes GemRB `GameScript::ChangeAIType`. this action is weird in the original game, because it overwrites ALL IDS stats. in this version, if a stat is set to 0, it won't change it will alter only the main IDS stats (unused in the originals, but if that changes, make sure all ids files are handled; eg. see iwd2 script.2da) |
| `57` | `ChangeAlignment(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeAlignment`. |
| `58` | `changeallegiance(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeEnemyAlly`. |
| `59` | `ChangeAnimation()` | `0` | Executes GemRB `GameScript::ChangeAnimation`. |
| `60` | `ChangeAnimationNoEffect()` | `0` | Executes GemRB `GameScript::ChangeAnimationNoEffect`. |
| `61` | `ChangeClass(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeClass`. |
| `62` | `ChangeColor(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::ChangeColor`. |
| `64` | `changecurrentscript(I:Val1*)` | `AF_SCRIPTLEVEL` | Executes GemRB `GameScript::ChangeAIScript`. |
| `398` | `ChangeDestination(O:Object*,S:Destination*)` | `0` | Executes GemRB `GameScript::ChangeDestination`. gemrb extension: unhardcoded iwd action (for the forge entrance change) |
| `65` | `changedialog(O:Object*)` | `0` | Executes GemRB `GameScript::ChangeDialogue`. |
| `68` | `ChangeDialogue(O:Object*)` | `0` | Executes GemRB `GameScript::ChangeDialogue`. |
| `153` | `ChangeEnemyAlly(O:Object*,I:Value*Ea)` | `0` | Executes GemRB `GameScript::ChangeEnemyAlly`. |
| `77` | `changefaction(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetFaction`. |
| `69` | `ChangeGender(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeGender`. |
| `73` | `ChangeGeneral(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeGeneral`. |
| `79` | `ChangeRace(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeRace`. |
| `80` | `ChangeSpecifics(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeSpecifics`. |
| `81` | `ChangeStat(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::ChangeStat`. |
| `82` | `ChangeStatGlobal(O:Object*,S:Name*,S:Area*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::ChangeStatGlobal`. gemrb extension |
| `84` | `ChangeStoreMarkup(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::ChangeStoreMarkup`. |
| `87` | `changeteam(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetTeam`. this works on an object (pst) but can also work on actor itself (gemrb) |
| `88` | `ChangeTileState(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ChangeTileState`. |
| `89` | `ChunkCreature(O:Object*)` | `0` | Executes GemRB `GameScript::ChunkCreature`. like GameScript::Kill, but forces chunking damage (disabling resurrection) |
| `90` | `ClearActions(O:Object*)` | `0` | Executes GemRB `GameScript::ClearActions`. clear the queue, leaving the current action intact if it is non-interruptible |
| `92` | `ClearAllActions()` | `0` | Executes GemRB `GameScript::ClearAllActions`. |
| `94` | `ClearPartyEffects()` | `0` | Executes GemRB `GameScript::ClearPartyEffects`. iwd2 removes all delayed/duration/semi permanent effects (like a ctrl-r) |
| `95` | `ClearSpriteEffects(O:Object*)` | `0` | Executes GemRB `GameScript::ClearSpriteEffects`. iwd2 removes effects from a single sprite |
| `96` | `ClickLButtonObject(O:Object*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ClickLButtonObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `97` | `ClickLButtonPoint(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ClickLButtonPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `98` | `clickrbuttonobject(O:Object*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ClickLButtonObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `99` | `clickrbuttonpoint(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ClickLButtonPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `100` | `CloseDoor(O:Object*)` | `0` | Executes GemRB `GameScript::CloseDoor`. |
| `101` | `ContainerEnable(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ContainerEnable`. |
| `102` | `Continue()` | `AF_IMMEDIATE | AF_CONTINUE` | Executes GemRB `GameScript::Continue`. |
| `103` | `CopyGroundPilesTo(P:Target*)` | `0` | Executes GemRB `GameScript::CopyGroundPilesTo`. Pos could be [-1,-1] in which case it copies the ground piles to their original position in the second area |
| `104` | `CreateCreature()` | `0` | Executes GemRB `GameScript::CreateCreature`. don't use offset from Sender |
| `107` | `CreateCreatureAtFeet()` | `0` | Executes GemRB `GameScript::CreateCreatureAtFeet`. use offset from Sender |
| `108` | `CreateCreatureAtLocation(P:Target*,S:Str1*)` | `0` | Executes GemRB `GameScript::CreateCreatureAtLocation`. |
| `105` | `CreateCreatureCopyPoint()` | `0` | Executes GemRB `GameScript::CreateCreatureCopyPoint`. creates copy at absolute point |
| `106` | `CreateCreatureDoor()` | `0` | Executes GemRB `GameScript::CreateCreatureDoor`. another highly redundant action |
| `109` | `CreateCreatureImpassable()` | `0` | Executes GemRB `GameScript::CreateCreatureImpassable`. don't use offset from Sender |
| `110` | `CreateCreatureImpassableAllowOverlap()` | `0` | Executes GemRB `GameScript::CreateCreatureImpassableAllowOverlap`. |
| `111` | `createcreatureobject()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectOffset`. this is the same, object + offset using this for simple createcreatureobject, (0 offsets) createcreatureobjecteffect may have animation |
| `115` | `CreateCreatureObjectCopy()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectCopy`. creates copy at actor, plays animation |
| `116` | `createcreatureobjectcopyeffect()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectCopy`. creates copy at actor, plays animation |
| `117` | `CreateCreatureObjectDoor()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectDoor`. another highly redundant action |
| `118` | `CreateCreatureObjectOffScreen()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectOffScreen`. |
| `119` | `CreateCreatureObjectOffset()` | `0` | Executes GemRB `GameScript::CreateCreatureObjectOffset`. this is the same, object + offset using this for simple createcreatureobject, (0 offsets) createcreatureobjecteffect may have animation |
| `123` | `CreateCreatureOffScreen()` | `0` | Executes GemRB `GameScript::CreateCreatureOffScreen`. |
| `124` | `CreateItem(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::CreateItem`. this action creates an item in a container or a creature if there is an object it works as GiveItemCreate otherwise it creates the item on the Sender |
| `125` | `createitemglobal(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::CreateItemNumGlobal`. |
| `126` | `CreateItemNumGlobal(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::CreateItemNumGlobal`. |
| `128` | `CreatePartyGold(I:Val1*)` | `0` | Executes GemRB `GameScript::CreatePartyGold`. |
| `272` | `CreateVisualEffect(S:Object*,P:Location*)` | `0` | Executes GemRB `GameScript::CreateVisualEffect`. creates area effect at point |
| `129` | `CreateVisualEffectObject(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::CreateVisualEffectObject`. creates area vvc at position of object |
| `131` | `createvisualeffectobjectSticky(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::CreateVisualEffectObjectSticky`. gemrb extension: creates sticky vvc on actor or normal animation on object |
| `127` | `CutSceneId(O:Object*)` | `0` | Executes GemRB `GameScript::CutSceneID`. |
| `132` | `Damage(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::Damage`. |
| `66` | `DayNight(I:TimeOfDay*Time)` | `0` | Executes GemRB `GameScript::DayNight`. advance at the beginning of the specified hour (minus one tick? unsure) the parameter is HOURS (time.ids, 0 to 23) never advance a full day or more (in fact, duplicating this action does nothing) |
| `133` | `Deactivate(O:Object*)` | `0` | Executes GemRB `GameScript::Deactivate`. |
| `134` | `Debug(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::Debug`. |
| `135` | `debugoutput(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::Debug`. |
| `136` | `deletejournalentry(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveJournalEntry`. gemrb extension |
| `137` | `DemoEnd()` | `0` | Executes GemRB `GameScript::DemoEnd`. BG2 demo end, shows some pictures then goes to main screen |
| `138` | `DestroyAllDestructableEquipment(I:Val1*)` | `0` | Executes GemRB `GameScript::DestroyAllDestructableEquipment`. DestroyAllFragileEquipment just adds an item type filter parameter |
| `139` | `DestroyAllEquipment()` | `0` | Executes GemRB `GameScript::DestroyAllEquipment`. |
| `140` | `destroyallfragileequipment(I:Val1*)` | `0` | Executes GemRB `GameScript::DestroyAllDestructableEquipment`. DestroyAllFragileEquipment just adds an item type filter parameter |
| `141` | `DestroyGold(I:Val1*)` | `0` | Executes GemRB `GameScript::DestroyGold`. negative destroygold creates gold |
| `142` | `DestroyGroundPiles()` | `0` | Executes GemRB `GameScript::DestroyGroundPiles`. |
| `144` | `DestroyItem()` | `AF_DLG_INSTANT` | Executes GemRB `GameScript::DestroyItem`. |
| `145` | `DestroyPartyGold(I:Val1*)` | `0` | Executes GemRB `GameScript::DestroyPartyGold`. |
| `146` | `DestroyPartyItem(I:Val1*)` | `0` | Executes GemRB `GameScript::DestroyPartyItem`. |
| `147` | `DestroySelf()` | `0` | Executes GemRB `GameScript::DestroySelf`. |
| `149` | `DetectSecretDoor(O:Object*)` | `0` | Executes GemRB `GameScript::DetectSecretDoor`. this is an immediate action without checking Sender |
| `150` | `dialog()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::Dialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. no string, increase talkcount, no interrupt |
| `151` | `dialogforceinterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::DialogueForceInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `152` | `dialoginterrupt(I:Val1*)` | `AF_DIALOG` | Executes GemRB `GameScript::DialogueInterrupt`. Valid directly inside Dialogs. false means no talk |
| `154` | `Dialogue()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::Dialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. no string, increase talkcount, no interrupt |
| `155` | `DialogueForceInterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::DialogueForceInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `156` | `DialogueInterrupt(I:Val1*)` | `AF_DIALOG` | Executes GemRB `GameScript::DialogueInterrupt`. Valid directly inside Dialogs. false means no talk |
| `157` | `DisableFogDither()` | `0` | Executes GemRB `GameScript::DisableFogDither`. |
| `158` | `DisableSpriteDither()` | `0` | Executes GemRB `GameScript::DisableSpriteDither`. |
| `159` | `DisplayMessage(I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayMessage`. |
| `160` | `DisplayString(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayString`. apparently this should not display over head (for actors) |
| `162` | `DisplayStringHead(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringHead`. float message over target |
| `165` | `displaystringheaddead(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringHead`. float message over target |
| `163` | `DisplayStringHeadNoLog(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringHeadNoLog`. |
| `164` | `DisplayStringHeadOwner(I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringHeadOwner`. |
| `166` | `DisplayStringNoName(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringNoName`. |
| `167` | `displaystringnonamedlg(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringNoName`. |
| `169` | `DisplayStringNoNameHead(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringNoNameHead`. |
| `170` | `displaystringpoint(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::FloatMessageFixed`. only used three times by cranium rats |
| `171` | `displaystringpointlog(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::FloatMessageFixed`. only used three times by cranium rats |
| `172` | `DisplayStringWait(O:Object*,I:Val1*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DisplayStringWait`. Blocking (`AF_BLOCKING` — holds action queue until finished). DisplayStringHead, but wait until done |
| `173` | `DoubleClickLButtonObject(O:Object*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DoubleClickLButtonObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `174` | `DoubleClickLButtonPoint(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DoubleClickLButtonPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `175` | `doubleclickrbuttonobject(O:Object*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DoubleClickLButtonObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `176` | `doubleclickrbuttonpoint(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DoubleClickLButtonPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `179` | `DropInventory()` | `0` | Executes GemRB `GameScript::DropInventory`. |
| `180` | `DropInventoryEX(O:Object*)` | `0` | Executes GemRB `GameScript::DropInventoryEX`. this should work on containers! using the same code for DropInventoryEXExclude |
| `181` | `dropinventoryexexclude(O:Object*)` | `0` | Executes GemRB `GameScript::DropInventoryEX`. this should work on containers! using the same code for DropInventoryEXExclude |
| `182` | `DropItem(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::DropItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `183` | `EnableFogDither()` | `0` | Executes GemRB `GameScript::EnableFogDither`. |
| `184` | `EnablePortalTravel(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::EnablePortalTravel`. pst action |
| `185` | `EnableSpriteDither()` | `0` | Executes GemRB `GameScript::EnableSpriteDither`. |
| `186` | `EndCredits()` | `0` | Executes GemRB `GameScript::EndCredits`. easily hardcoded end sequence |
| `122` | `EndCutSceneMode()` | `0` | Executes GemRB `GameScript::EndCutSceneMode`. |
| `187` | `endgame(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::QuitGame`. always quits game, but based on game it can play end animation, or display death text, etc this covers: QuitGame (play two of 3 movies in PST, display death screen with strref; names also in movval.ids) EndGame (display death screen with strref) LoseGame() from tobex |
| `188` | `Enemy()` | `0` | Executes GemRB `GameScript::Enemy`. |
| `189` | `EquipItem(I:Val1*)` | `0` | Executes GemRB `GameScript::EquipItem`. iwd2 also has a flag for unequip (it collides with the original!) it's basically EquipItemEx(S:Object*,I:EquipUnEquip*) from the ees, with xequip.ids having 1 for equipping, 0 for unequipping luckily iwd2 always uses both params |
| `190` | `EquipMostDamagingMelee()` | `0` | Executes GemRB `GameScript::EquipMostDamagingMelee`. |
| `191` | `EquipRanged()` | `0` | Executes GemRB `GameScript::EquipRanged`. |
| `192` | `EquipWeapon()` | `0` | Executes GemRB `GameScript::EquipWeapon`. will equip best weapon regardless of range considerations |
| `193` | `erasejournalentry(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveJournalEntry`. gemrb extension |
| `194` | `EscapeArea(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeArea`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `195` | `EscapeAreaDestroy(I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeAreaDestroy`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `196` | `escapeareamove(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeArea`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `197` | `EscapeAreaNoSee(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeAreaNoSee`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `198` | `EscapeAreaObject(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeAreaObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `199` | `EscapeAreaObjectNoSee(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::EscapeAreaObjectNoSee`. Blocking (`AF_BLOCKING` — holds action queue until finished). gemrb extension This one doesn't require the object to be seen? We don't have that feature yet, so this is the same as EscapeAreaObject |
| `201` | `ExitPocketPlane()` | `0` | Executes GemRB `GameScript::ExitPocketPlane`. add some animation effects too? |
| `202` | `ExpansionEndCredits()` | `0` | Executes GemRB `GameScript::ExpansionEndCredits`. easily hardcoded end sequence |
| `203` | `Explore()` | `0` | Executes GemRB `GameScript::Explore`. |
| `204` | `ExploreMapChunk(P:Target*,I:Val2*)` | `0` | Executes GemRB `GameScript::ExploreMapChunk`. |
| `205` | `ExportParty(S:Str1*)` | `0` | Executes GemRB `GameScript::ExportParty`. |
| `206` | `Face(I:Val1*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::Face`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `207` | `FaceObject(O:Object*)` | `AF_BLOCKING` | Executes GemRB `GameScript::FaceObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `208` | `FaceSavedLocation(O:Object*,S:Str1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::FaceSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `209` | `fadefromblack(P:Target*)` | `0` | Executes GemRB `GameScript::FadeFromColor`. |
| `210` | `FadeFromColor(P:Target*)` | `0` | Executes GemRB `GameScript::FadeFromColor`. |
| `211` | `FadeToAndFromColor(P:Target*)` | `0` | Executes GemRB `GameScript::FadeToAndFromColor`. |
| `212` | `fadetoblack(P:Target*)` | `0` | Executes GemRB `GameScript::FadeToColor`. not blocking in the originals, just sent a message |
| `213` | `FadeToColor(P:Target*)` | `0` | Executes GemRB `GameScript::FadeToColor`. not blocking in the originals, just sent a message |
| `214` | `FakeEffectExpiryCheck(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::FakeEffectExpiryCheck`. |
| `215` | `FillSlot(I:Val1*)` | `0` | Executes GemRB `GameScript::FillSlot`. GemRB extension: if int1Parameter is nonzero, don't destroy existing items |
| `216` | `finalsave(I:Val1*)` | `0` | Executes GemRB `GameScript::SaveGame`. |
| `217` | `FindTraps()` | `0` | Executes GemRB `GameScript::FindTraps`. |
| `218` | `FixEngineRoom()` | `0` | Executes GemRB `GameScript::FixEngineRoom`. |
| `219` | `floatmessage(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayStringHead`. float message over target |
| `220` | `FloatMessageFixed(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::FloatMessageFixed`. only used three times by cranium rats |
| `221` | `FloatMessageFixedRnd(P:Target*)` | `0` | Executes GemRB `GameScript::FloatMessageFixedRnd`. unused in the original |
| `222` | `FloatMessageRnd(O:Object*)` | `0` | Executes GemRB `GameScript::FloatMessageRnd`. |
| `223` | `FloatRebus(O:Object*)` | `0` | Executes GemRB `GameScript::FloatRebus`. |
| `224` | `Follow(P:Target*)` | `AF_ALIVE` | Executes GemRB `GameScript::Follow`. same as MoveToPointNoRecticle, but not blocking |
| `225` | `FollowCreature()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::FollowCreature`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `226` | `FollowObjectFormation(I:Val1*,I:Val2*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::FollowObjectFormation`. Blocking (`AF_BLOCKING` — holds action queue until finished). keeps following the object in formation |
| `227` | `ForceAIScript(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ForceAIScript`. |
| `228` | `ForceAttack(O:Object*)` | `0` | Executes GemRB `GameScript::ForceAttack`. |
| `229` | `ForceFacing(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::ForceFacing`. |
| `230` | `ForceHide(O:Object*)` | `0` | Executes GemRB `GameScript::ForceHide`. i have absolutely no idea why this is needed when we have HideCreature |
| `231` | `ForceLeaveAreaLUA(O:Object*,P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::ForceLeaveAreaLUA`. |
| `232` | `ForceMarkedSpell(I:Val1*)` | `0` | Executes GemRB `GameScript::ForceMarkedSpell`. |
| `233` | `ForceRandomEncounter()` | `0` | Executes GemRB `GameScript::ForceRandomEncounter`. |
| `234` | `forcerandomencounterentry()` | `0` | Executes GemRB `GameScript::ForceRandomEncounter`. |
| `235` | `ForceSpell()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). this one has many signatures: ForceSpell(O:Target*,I:Spell*Spell) ForceSpellRES(S:RES*,O:Target*) ForceSpellRES(S:RES*,O:Target*,I:CastingLevel*) ForceSpellRESNoFeedback(S:RES*,O:Target*) - no logging or overhead text; add another SC_ flag once understood spell is not depleted (doesn't need to be memorised or known) casting time is calculated, not interruptible |
| `237` | `ForceSpellPoint()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ForceSpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is not depleted (doesn't need to be memorised or known) casting time is calculated, not interruptible |
| `238` | `ForceSpellPointRange()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ForceSpellPointRange`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `239` | `forcespellpointrangeres()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ForceSpellPointRange`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `114` | `ForceSpellPointRES(S:RES*,P:Target,I:CastingLevel)` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ForceSpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is not depleted (doesn't need to be memorised or known) casting time is calculated, not interruptible |
| `240` | `ForceSpellRange()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ForceSpellRange`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `241` | `forcespellrangeres()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ForceSpellRange`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `113` | `ForceSpellRES(S:RES*,O:Target,I:CastingLevel)` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). this one has many signatures: ForceSpell(O:Target*,I:Spell*Spell) ForceSpellRES(S:RES*,O:Target*) ForceSpellRES(S:RES*,O:Target*,I:CastingLevel*) ForceSpellRESNoFeedback(S:RES*,O:Target*) - no logging or overhead text; add another SC_ flag once understood spell is not depleted (doesn't need to be memorised or known) casting time is calculated, not interruptible |
| `236` | `forcespellresnofeedback()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). this one has many signatures: ForceSpell(O:Target*,I:Spell*Spell) ForceSpellRES(S:RES*,O:Target*) ForceSpellRES(S:RES*,O:Target*,I:CastingLevel*) ForceSpellRESNoFeedback(S:RES*,O:Target*) - no logging or overhead text; add another SC_ flag once understood spell is not depleted (doesn't need to be memorised or known) casting time is calculated, not interruptible |
| `242` | `ForceUseContainer(O:Object*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ForceUseContainer`. Blocking (`AF_BLOCKING` — holds action queue until finished). call the usecontainer action in target (not used) |
| `243` | `Formation(I:Val1*,I:Val2*)` | `AF_BLOCKING` | Executes GemRB `GameScript::Formation`. Blocking (`AF_BLOCKING` — holds action queue until finished). walks to a specific offset of target (quite like movetoobject) |
| `244` | `FullHeal(O:Object*)` | `0` | Executes GemRB `GameScript::FullHeal`. |
| `245` | `fullhealex(O:Object*)` | `0` | Executes GemRB `GameScript::FullHeal`. |
| `246` | `gameover(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::QuitGame`. always quits game, but based on game it can play end animation, or display death text, etc this covers: QuitGame (play two of 3 movies in PST, display death screen with strref; names also in movval.ids) EndGame (display death screen with strref) LoseGame() from tobex |
| `247` | `generatemodronmaze()` | `0` | Executes GemRB `GameScript::GenerateMaze`. |
| `248` | `GeneratePartyMember(P:Target*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::GeneratePartyMember`. pst spawning |
| `249` | `GetItem(O:Object*,S:Str1*)` | `0` | Executes GemRB `GameScript::GetItem`. transferring item from Sender to target, target must be an actor if target can't get it, it will be dropped at its feet a container or an actor can take an item from someone |
| `250` | `GetStat(O:Object*,S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::GetStat`. gemrb extension: sets a variable to the stat value |
| `251` | `giveexperience(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::AddXPObject`. |
| `252` | `givegoldforce(I:Val1*)` | `0` | Executes GemRB `GameScript::CreatePartyGold`. |
| `253` | `GiveItem(O:Object*,S:Str1*)` | `0` | Executes GemRB `GameScript::GiveItem`. an actor can 'give' an item to a container or another actor |
| `255` | `giveitemcreate(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::CreateItem`. this action creates an item in a container or a creature if there is an object it works as GiveItemCreate otherwise it creates the item on the Sender |
| `256` | `GiveObjectGoldGlobal(O:Object*,S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::GiveObjectGoldGlobal`. |
| `257` | `GiveOrder(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::GiveOrder`. |
| `258` | `GivePartyAllEquipment()` | `0` | Executes GemRB `GameScript::GivePartyAllEquipment`. |
| `259` | `GivePartyGold(I:Val1*)` | `0` | Executes GemRB `GameScript::GivePartyGold`. |
| `260` | `GivePartyGoldGlobal(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::GivePartyGoldGlobal`. this apparently doesn't check the gold, thus could be used from non actors |
| `261` | `GlobalAddGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalAddGlobal`. |
| `262` | `GlobalAndGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalAndGlobal`. |
| `263` | `GlobalBAnd(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBAnd`. |
| `264` | `GlobalBAndGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBAndGlobal`. |
| `265` | `GlobalBitGlobal(S:Name*,S:Area*,I:Val2*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBitGlobal`. |
| `266` | `GlobalBOr(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBOr`. |
| `267` | `GlobalBOrGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalBOrGlobal`. |
| `268` | `GlobalMax(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalMax`. |
| `269` | `GlobalMaxGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalMaxGlobal`. |
| `270` | `GlobalMin(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalMin`. |
| `271` | `GlobalMinGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalMinGlobal`. |
| `273` | `GlobalOrGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalOrGlobal`. |
| `274` | `globalset(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobal`. |
| `275` | `GlobalSetGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalSetGlobal`. |
| `276` | `GlobalShL(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalShL`. |
| `277` | `GlobalShLGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalShLGlobal`. |
| `278` | `GlobalShout(I:Val1*)` | `0` | Executes GemRB `GameScript::GlobalShout`. |
| `279` | `GlobalShR(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalShR`. |
| `280` | `GlobalShRGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalShRGlobal`. |
| `281` | `GlobalSubGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalSubGlobal`. |
| `282` | `GlobalXor(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalXor`. |
| `283` | `GlobalXorGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::GlobalXorGlobal`. |
| `284` | `gotostartscreen(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::QuitGame`. always quits game, but based on game it can play end animation, or display death text, etc this covers: QuitGame (play two of 3 movies in PST, display death screen with strref; names also in movval.ids) EndGame (display death screen with strref) LoseGame() from tobex |
| `285` | `GroupAttack(O:Object*)` | `0` | Executes GemRB `GameScript::GroupAttack`. attack creatures with the same specific value as the target creature |
| `286` | `Help()` | `0` | Executes GemRB `GameScript::Help`. |
| `287` | `Hide()` | `0` | Executes GemRB `GameScript::Hide`. |
| `288` | `HideAreaOnMap()` | `0` | Executes GemRB `GameScript::HideAreaOnMap`. |
| `289` | `HideCreature(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::HideCreature`. HideCreature hides only the visuals of a creature (feet circle and avatar) the scripts of the creature are still running iwd2 stores this flag in the MC field (MC_ENABLED) |
| `290` | `HideGUI()` | `0` | Executes GemRB `GameScript::HideGUI`. |
| `291` | `IncInternal(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::IncInternal`. |
| `293` | `IncMoraleAI(I:Val1*)` | `0` | Executes GemRB `GameScript::IncMoraleAI`. |
| `161` | `IncrementChapter(S:RESREF*)` | `0` | Executes GemRB `GameScript::IncrementChapter`. |
| `294` | `IncrementExtraProficiency(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::IncrementExtraProficiency`. |
| `295` | `IncrementGlobal(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::IncrementGlobal`. |
| `296` | `IncrementGlobalOnce(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::IncrementGlobalOnce`. adding the number to the global ONLY if the first global is zero only user: 0901tria.baf:    IncrementGlobalOnce("Evil_Trias_2","GLOBAL","Good","GLOBAL",-1) |
| `297` | `incrementglobalonceex(S:Name*,S:Area*,I:Val1*)` | `0` | Executes GemRB `GameScript::IncrementGlobalOnce`. adding the number to the global ONLY if the first global is zero only user: 0901tria.baf:    IncrementGlobalOnce("Evil_Trias_2","GLOBAL","Good","GLOBAL",-1) |
| `292` | `incrementinternal(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::IncInternal`. |
| `298` | `IncrementKillStat(I:Val1*)` | `0` | Executes GemRB `GameScript::IncrementKillStat`. |
| `299` | `IncrementProficiency(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::IncrementProficiency`. |
| `168` | `Interact(O:Object*)` | `0` | Executes GemRB `GameScript::Interact`. no talkcount, using banter dialogs probably banter dialogs are random, like rumours! no, they aren't, but they increase interactcount |
| `300` | `JoinParty()` | `0` | Executes GemRB `GameScript::JoinParty`. |
| `302` | `joinpartyoverride()` | `0` | Executes GemRB `GameScript::JoinParty`. |
| `303` | `journalentrydone(I:Val1*,I:Val3*)` | `0` | Executes GemRB `GameScript::SetQuestDone`. |
| `304` | `JumpToObject(O:Object*)` | `0` | Executes GemRB `GameScript::JumpToObject`. |
| `305` | `JumpToPoint(P:Target*)` | `0` | Executes GemRB `GameScript::JumpToPoint`. |
| `306` | `JumpToPointInstant(O:Object*,P:Target*)` | `0` | Executes GemRB `GameScript::JumpToPointInstant`. |
| `307` | `JumpToSavedLocation(O:Object*)` | `0` | Executes GemRB `GameScript::JumpToSavedLocation`. |
| `308` | `Kill(O:Object*)` | `0` | Executes GemRB `GameScript::Kill`. |
| `309` | `KillFloatMessage(O:Object*)` | `0` | Executes GemRB `GameScript::KillFloatMessage`. |
| `310` | `layhands()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `311` | `Leader(P:Target*)` | `AF_ALIVE` | Executes GemRB `GameScript::Leader`. same as MoveToPoint, but not blocking |
| `91` | `LeaveArea(S:Area*,P:Point*,I:Face*Dir)` | `0` | Executes GemRB `GameScript::LeaveAreaLUA`. |
| `312` | `LeaveAreaLUA(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::LeaveAreaLUA`. |
| `313` | `LeaveAreaLUAEntry(P:Target*,S:Str2*)` | `AF_BLOCKING` | Executes GemRB `GameScript::LeaveAreaLUAEntry`. Blocking (`AF_BLOCKING` — holds action queue until finished). this is a blocking action, because we have to move to the Entry |
| `314` | `LeaveAreaLUAPanic()` | `0` | Executes GemRB `GameScript::LeaveAreaLUAPanic`. at this time it is unclear what the LeaveAreaLUAPanic* commands are used for since they are always followed by the non-panic version of the command in all games that use them (bg1 + bg2) we simply make them de-facto no-ops for now Taimon: in ToB these are used in multiplayer and do something different for the host than the external players |
| `315` | `LeaveAreaLUAPanicEntry()` | `0` | Executes GemRB `GameScript::LeaveAreaLUAPanicEntry`. |
| `316` | `LeaveParty()` | `0` | Executes GemRB `GameScript::LeaveParty`. |
| `317` | `Lock(O:Object*)` | `0` | Executes GemRB `GameScript::Lock`. this is an immediate action without checking Sender |
| `318` | `LockScroll()` | `0` | Executes GemRB `GameScript::LockScroll`. |
| `319` | `log(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::Debug`. |
| `320` | `losegame(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::QuitGame`. always quits game, but based on game it can play end animation, or display death text, etc this covers: QuitGame (play two of 3 movies in PST, display death screen with strref; names also in movval.ids) EndGame (display death screen with strref) LoseGame() from tobex |
| `321` | `MakeGlobal()` | `0` | Executes GemRB `GameScript::MakeGlobal`. |
| `322` | `MakeGlobalOverride()` | `0` | Executes GemRB `GameScript::MakeGlobalOverride`. will replace a global creature that has the same scriptname as the sender |
| `323` | `MakeUnselectable(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::MakeUnselectable`. |
| `324` | `MarkObject(O:Object*)` | `0` | Executes GemRB `GameScript::MarkObject`. IWD2 special, can mark only actors, hope it is enough |
| `325` | `MarkSpellAndObject(O:Object*,S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::MarkSpellAndObject`. |
| `329` | `MatchHP(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::MatchHP`. |
| `326` | `MoraleDec(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::MoraleDec`. |
| `327` | `MoraleInc(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::MoraleInc`. |
| `328` | `MoraleSet(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::MoraleSet`. these three are present in all engines |
| `330` | `MoveBetweenAreas(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::MoveBetweenAreas`. |
| `331` | `movebetweenareaseffect(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::MoveBetweenAreas`. |
| `332` | `MoveContainerContents(S:Str1*,S:Str2*)` | `0` | Executes GemRB `GameScript::MoveContainerContents`. |
| `333` | `MoveCursorPoint()` | `0` | Executes GemRB `GameScript::MoveCursorPoint`. |
| `334` | `MoveGlobal(O:Object*,P:Target*)` | `0` | Executes GemRB `GameScript::MoveGlobal`. |
| `335` | `MoveGlobalObject()` | `0` | Executes GemRB `GameScript::MoveGlobalObject`. we also allow moving to door, container |
| `336` | `MoveGlobalObjectOffScreen()` | `0` | Executes GemRB `GameScript::MoveGlobalObjectOffScreen`. |
| `337` | `MoveGlobalsTo(P:Target*)` | `0` | Executes GemRB `GameScript::MoveGlobalsTo`. moves pcs and npcs from an area to another area |
| `340` | `MoveToCampaign()` | `AF_BLOCKING` | Executes GemRB `GameScript::MoveToCampaign`. Blocking (`AF_BLOCKING` — holds action queue until finished). references based on definitions from campaign.2da, such as world scripts, save folder name or starting area. Campaign refers to the name defined in the first column of that table. Used eg. to switch from BGEE to SOD. this approach complements our start.2da and should be unified also check MoveToExpansion, Game::CurrentCampaign |
| `339` | `MoveToCenterOfScreen()` | `AF_BLOCKING` | Executes GemRB `GameScript::MoveToCenterOfScreen`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `341` | `MoveToExpansion(I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::MoveToExpansion`. Blocking (`AF_BLOCKING` — holds action queue until finished). 5 is the ToB value, but it might be useful to have multiple expansions |
| `342` | `MoveToObject()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `343` | `MoveToObjectFollow()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToObjectFollow`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `344` | `MoveToObjectNoInterrupt()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToObjectNoInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `345` | `movetoobjectoffset()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `346` | `MoveToObjectUntilSee()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToObjectUntilSee`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `347` | `MoveToOffset(P:Target*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToOffset`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `23` | `MoveToPoint(P:Point*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `348` | `MoveToPointNoInterrupt(P:Target*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToPointNoInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `349` | `MoveToPointNoRecticle(P:Target*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::MoveToPointNoRecticle`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `350` | `MoveToSavedLocation(O:Object*,S:Str1*)` | `AF_MERGESTRINGS | AF_BLOCKING` | Executes GemRB `GameScript::MoveToSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). bg2, jumps to saved location in variable |
| `351` | `movetosavedlocationn(O:Object*,S:Str1*)` | `AF_MERGESTRINGS | AF_BLOCKING` | Executes GemRB `GameScript::MoveToSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). bg2, jumps to saved location in variable |
| `50` | `MoveViewObject(O:Target*,I:ScrollSpeed*Scroll)` | `0` | Executes GemRB `GameScript::MoveViewObject`. |
| `49` | `MoveViewPoint(P:Target*,I:ScrollSpeed*Scroll)` | `0` | Executes GemRB `GameScript::MoveViewPoint`. these two don't appear to be blocking at all - also marked as instant in all but iwd2 this test script for the bg1 start clearly doesn't wait for the move to finish IF HotKey(K) THEN RESPONSE #100 MoveViewPoint([1400.500],10) MoveToPoint([1400.500]) END |
| `352` | `MoveViewPointUntilDone(P:Target*,I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::MoveViewPointUntilDone`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `353` | `MultiPlayerSync()` | `0` | Executes GemRB `GameScript::MultiPlayerSync`. |
| `70` | `NIDSpecial1()` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::NIDSpecial1`. Blocking (`AF_BLOCKING` — holds action queue until finished). we hijack this action for the player initiated dialogue |
| `357` | `nidspecial10()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `358` | `nidspecial11()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `359` | `nidspecial12()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `71` | `NIDSpecial2()` | `AF_BLOCKING` | Executes GemRB `GameScript::NIDSpecial2`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `72` | `NIDSpecial3()` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::Attack`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `355` | `nidspecial4(I:Val1*)` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::ProtectObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `74` | `NIDSpecial5()` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::UseItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `75` | `NIDSpecial6()` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::Spell`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is depleted, casting time is calculated, interruptible |
| `76` | `NIDSpecial7()` | `AF_BLOCKING | AF_DIRECT | AF_ALIVE` | Executes GemRB `GameScript::SpellNoDec`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is not depleted (doesn't need to be memorised or known) casting time is calculated, interruptible |
| `356` | `nidspecial8()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::SpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is depleted, casting time is calculated, interruptible |
| `78` | `NIDSpecial9()` | `AF_BLOCKING` | Executes GemRB `GameScript::ToggleDoor`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `360` | `NoAction()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `143` | `OpenDoor(O:Object*)` | `0` | Executes GemRB `GameScript::OpenDoor`. |
| `361` | `OverrideAreaDifficulty(I:Val1*)` | `0` | Executes GemRB `GameScript::OverrideAreaDifficulty`. pretty ineffectual action, due to this being important in the importer only the CheckAreaDiffLevel trigger would pick this change up |
| `362` | `Panic()` | `AF_ALIVE` | Executes GemRB `GameScript::Panic`. |
| `364` | `PauseGame()` | `AF_BLOCKING` | Executes GemRB `GameScript::PauseGame`. Blocking (`AF_BLOCKING` — holds action queue until finished). an interesting improvement would be to pause game for a given duration |
| `363` | `PermanentStatChange(O:Object*,I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::PermanentStatChange`. |
| `365` | `PickLock(O:Object*)` | `AF_BLOCKING` | Executes GemRB `GameScript::PickLock`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `366` | `PickPockets()` | `AF_BLOCKING` | Executes GemRB `GameScript::PickPockets`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `367` | `PickUpItem()` | `0` | Executes GemRB `GameScript::PickUpItem`. takes first fitting item from container at feet, doesn't seem to be working in the original engines |
| `368` | `PlayBardSong(I:Val1*)` | `AF_ALIVE` | Executes GemRB `GameScript::PlayBardSong`. |
| `369` | `PlayDead(I:Val1*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::PlayDead`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `370` | `playdeadinterruptable(I:Val1*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::PlayDeadInterruptible`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `371` | `playerdialog()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::PlayerDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. start talking to oneself |
| `372` | `PlayerDialogue()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::PlayerDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. start talking to oneself |
| `373` | `PlaySequence(I:Val1*)` | `0` | Executes GemRB `GameScript::PlaySequence`. PlaySequence without object parameter defaults to Sender |
| `374` | `PlaySequenceGlobal(S:Name*,S:Area*)` | `0` | Executes GemRB `GameScript::PlaySequenceGlobal`. same as PlaySequence, but the value comes from a variable |
| `375` | `PlaySequenceTimed(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::PlaySequenceTimed`. this is a special case of PlaySequence (with wait time, not for area anims) |
| `376` | `playsong(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::StartSong`. pst and bg2 can play a song designated by index (songs.ids in pst) actually pst has some extra params not currently implemented (never used - always the same) switchplaylist implements fade by simply scheduling the next music after the currently running one FIXME: This code is similar to PlayAreaSong, consider refactoring |
| `377` | `PlaySound(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::PlaySound`. optional integer parameter (isSpeech) |
| `378` | `PlaySoundNotRanged(S:Str1*)` | `0` | Executes GemRB `GameScript::PlaySoundNotRanged`. |
| `379` | `PlaySoundPoint(P:Target*,S:Str1*)` | `0` | Executes GemRB `GameScript::PlaySoundPoint`. |
| `380` | `Plunder()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::Plunder`. Blocking (`AF_BLOCKING` — holds action queue until finished). This is unsure, Plunder could be just handling ground piles and not dead actors |
| `381` | `Polymorph(I:Val1*)` | `0` | Executes GemRB `GameScript::Polymorph`. NOTE: pst has PolymorphEx (aliased) with RangeModes int1 that we ignore scripts only used with 0, 1 or 4, but RE shows the field to be practically ignored |
| `382` | `PolymorphCopy(O:Object*)` | `0` | Executes GemRB `GameScript::PolymorphCopy`. |
| `383` | `PolymorphCopyBase(O:Object*)` | `0` | Executes GemRB `GameScript::PolymorphCopyBase`. |
| `384` | `polymorphex(I:Val1*)` | `0` | Executes GemRB `GameScript::Polymorph`. NOTE: pst has PolymorphEx (aliased) with RangeModes int1 that we ignore scripts only used with 0, 1 or 4, but RE shows the field to be practically ignored |
| `385` | `ProtectObject(I:Val1*)` | `0` | Executes GemRB `GameScript::ProtectObject`. |
| `386` | `ProtectPoint(P:Target*)` | `AF_BLOCKING` | Executes GemRB `GameScript::ProtectPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `387` | `QuitGame(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::QuitGame`. always quits game, but based on game it can play end animation, or display death text, etc this covers: QuitGame (play two of 3 movies in PST, display death screen with strref; names also in movval.ids) EndGame (display death screen with strref) LoseGame() from tobex |
| `388` | `RandomFly()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomFly`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `389` | `RandomRun()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomRun`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `130` | `RandomTurn()` | `AF_BLOCKING` | Executes GemRB `GameScript::RandomTurn`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `85` | `RandomWalk()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomWalk`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `200` | `RandomWalkContinuous()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomWalkContinuous`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `391` | `randomwalkcontinuoustime(P:Target*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomWalkContinuous`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `390` | `randomwalktime()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RandomWalk`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `401` | `ReallyForceSpell()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ReallyForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). ForceSpell with zero casting time zero casting time, no depletion, not interruptible |
| `403` | `ReallyForceSpellDead()` | `AF_BLOCKING` | Executes GemRB `GameScript::ReallyForceSpellDead`. Blocking (`AF_BLOCKING` — holds action queue until finished). this differs from ReallyForceSpell that this one allows dead Sender casting zero casting time, no depletion |
| `404` | `reallyforcespelldeadres()` | `AF_BLOCKING` | Executes GemRB `GameScript::ReallyForceSpellDead`. Blocking (`AF_BLOCKING` — holds action queue until finished). this differs from ReallyForceSpell that this one allows dead Sender casting zero casting time, no depletion |
| `405` | `reallyforcespelllevel()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReallyForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). ForceSpell with zero casting time zero casting time, no depletion, not interruptible |
| `406` | `ReallyForceSpellPoint()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReallyForceSpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). ForceSpellPoint with zero casting time zero casting time, no depletion (finish casting at point), not interruptible no CFB |
| `407` | `reallyforcespellpointres()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReallyForceSpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). ForceSpellPoint with zero casting time zero casting time, no depletion (finish casting at point), not interruptible no CFB |
| `402` | `reallyforcespellres()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::ReallyForceSpell`. Blocking (`AF_BLOCKING` — holds action queue until finished). ForceSpell with zero casting time zero casting time, no depletion, not interruptible |
| `400` | `RealSetGlobalTimer(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::RealSetGlobalTimer`. |
| `408` | `Recoil()` | `AF_ALIVE` | Executes GemRB `GameScript::Recoil`. |
| `409` | `RegainPaladinHood()` | `0` | Executes GemRB `GameScript::RegainPaladinHood`. |
| `410` | `RegainRangerHood()` | `0` | Executes GemRB `GameScript::RegainRangerHood`. |
| `411` | `RemoveAreaFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveAreaFlag`. |
| `412` | `RemoveAreaType(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveAreaType`. |
| `413` | `RemoveFamiliar()` | `0` | Executes GemRB `GameScript::RemoveFamiliar`. |
| `414` | `RemoveJournalEntry(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveJournalEntry`. gemrb extension |
| `415` | `RemoveMapnote(P:Target*)` | `0` | Executes GemRB `GameScript::RemoveMapnote`. |
| `416` | `RemovePaladinHood()` | `0` | Executes GemRB `GameScript::RemovePaladinHood`. |
| `417` | `RemoveRangerHood()` | `0` | Executes GemRB `GameScript::RemoveRangerHood`. |
| `418` | `RemoveSpell(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::RemoveSpell`. actually this just depletes a spell, doesn't remove it from the book GemRB extension: the first/second int parameter can also make it removed from the spell memorization schedule (also from the spellbook) |
| `419` | `RemoveStoreItem(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveStoreItem`. |
| `420` | `RemoveTraps(O:Object*)` | `AF_BLOCKING` | Executes GemRB `GameScript::RemoveTraps`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `421` | `RemoveWorldmapAreaFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::RemoveWorldmapAreaFlag`. |
| `422` | `ReputationInc(I:Val1*)` | `0` | Executes GemRB `GameScript::ReputationInc`. |
| `423` | `ReputationSet(I:Val1*)` | `0` | Executes GemRB `GameScript::ReputationSet`. |
| `424` | `resetfogofwar()` | `0` | Executes GemRB `GameScript::UndoExplore`. |
| `425` | `ResetMorale(I:Val1*)` | `0` | Executes GemRB `GameScript::ResetMorale`. ee oddity |
| `426` | `ResetPlayerAI(O:Object*)` | `0` | Executes GemRB `GameScript::ResetPlayerAI`. |
| `427` | `Rest()` | `AF_ALIVE` | Executes GemRB `GameScript::Rest`. |
| `428` | `RestNoSpells()` | `0` | Executes GemRB `GameScript::RestNoSpells`. doesn't advance game time, just removes fatigue |
| `429` | `restorepartylocations()` | `0` | Executes GemRB `GameScript::RestorePartyLocation`. |
| `430` | `RestoreZoomLevel()` | `0` | Executes GemRB `GameScript::RestoreZoomLevel`. 465 RestoreZoomLevel() Restores the zoom level stored by a previous call of StoreZoomLevel(). The action has no effect if Zoom Lock has been enabled in the game options. |
| `431` | `RestParty(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::RestParty`. most games take no parameters: RestParty() pst style parameters: RestParty(I:SuggestedDream*,I:HP*,I:Renting*) - suggested dream: unused and always -1 in the original data (compatibility: if suggested dream is 0, then area flags determine the 'movie') - hp: number of hps healed - renting: crashes pst, we simply ignore it |
| `432` | `RestPartyEx(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::RestPartyEx`. similar to the pst variant of RestParty RestPartyEx(I:Gold*,I:HpBonus*,I:DisableMovie*Boolean) |
| `433` | `RestUntilHealed()` | `0` | Executes GemRB `GameScript::RestUntilHealed`. this most likely advances time and heals whole party |
| `434` | `ReturnToSavedLocation(O:Object*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReturnToSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `435` | `ReturnToSavedLocationDelete(O:Object*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReturnToSavedLocationDelete`. Blocking (`AF_BLOCKING` — holds action queue until finished). iwd2 |
| `436` | `returntosavedplace(O:Object*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReturnToSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `437` | `returntostartloc(O:Object*,I:Val1*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::ReturnToStartLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `438` | `RevealAreaOnMap()` | `0` | Executes GemRB `GameScript::RevealAreaOnMap`. |
| `439` | `RunAwayFrom()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFrom`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `440` | `runawayfromex()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFrom`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `441` | `RunAwayFromNoInterrupt()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFromNoInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `354` | `RunAwayFromNoInterruptNoLeaveArea(O:Creature,I:Time)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFromNoInterruptNoLeaveArea`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `442` | `RunAwayFromNoLeaveArea()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFromNoLeaveArea`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `443` | `RunAwayFromPoint()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFromPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). gemrb extension |
| `444` | `runfollow()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunAwayFrom`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `445` | `RunningAttack()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunningAttack`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `446` | `RunningAttackNoSound()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunningAttackNoSound`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `447` | `RunToObject()` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunToObject`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `448` | `RunToPoint(P:Target*)` | `AF_BLOCKING` | Executes GemRB `GameScript::RunToPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `449` | `RunToPointNoRecticle(P:Target*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunToPointNoRecticle`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `450` | `RunToSavedLocation(O:Object*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::RunToSavedLocation`. Blocking (`AF_BLOCKING` — holds action queue until finished). PST |
| `451` | `SaveGame(I:Val1*)` | `0` | Executes GemRB `GameScript::SaveGame`. |
| `452` | `SaveLocation(P:Target*,S:Str1*)` | `0` | Executes GemRB `GameScript::SaveLocation`. bg2 - variable |
| `454` | `SaveObjectLocation(O:Object*,S:Str1*)` | `0` | Executes GemRB `GameScript::SaveObjectLocation`. |
| `453` | `saveplace(P:Target*,S:Str1*)` | `0` | Executes GemRB `GameScript::SaveLocation`. bg2 - variable |
| `254` | `ScreenShake(P:Point*,I:Duration*)` | `0` | Executes GemRB `GameScript::ScreenShake`. |
| `455` | `SelectWeaponAbility(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SelectWeaponAbility`. |
| `456` | `SendTrigger(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SendTrigger`. |
| `457` | `setanimstate(I:Val1*)` | `AF_ALIVE` | Executes GemRB `GameScript::PlaySequence`. PlaySequence without object parameter defaults to Sender |
| `458` | `setapparentnamestrref(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetApparentName`. |
| `459` | `SetAreaFlags(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetAreaFlags`. |
| `460` | `SetAreaRestFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::SetAreaRestFlag`. |
| `461` | `SetAreaScript(I:Val1*)` | `0` | Executes GemRB `GameScript::SetAreaScript`. basically ChangeAIScript, but anyone can run it and it affects the area instead |
| `462` | `SetBeenInPartyFlags()` | `0` | Executes GemRB `GameScript::SetBeenInPartyFlags`. |
| `463` | `SetBestWeapon(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetBestWeapon`. |
| `464` | `setcorpseenabled(I:Val1*)` | `0` | Executes GemRB `GameScript::AmbientActivate`. according to IESDP this action is about animations PST's SetCorpseEnabled also handles containers, but no one uses it |
| `467` | `SetCreatureAreaFlag(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetCreatureAreaFlag`. |
| `468` | `SetCriticalPathObject(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetCriticalPathObject`. |
| `466` | `SetCursorState(I:Val1*)` | `0` | Executes GemRB `GameScript::SetCursorState`. I think this simply removes the cursor and hides the gui without disabling scripts See Interface::SetCutSceneMode |
| `469` | `SetCutSceneBreakable(I:Val1*)` | `0` | Executes GemRB `GameScript::SetCutSceneBreakable`. can the cutscene be skipped by pressing ESC? use eg. SetAreaScript("cutskip2",OVERRIDE) to define a "failsafe" script to execute when the cutscene is interrupted |
| `465` | `setcutscenelite(I:Val1*)` | `0` | Executes GemRB `GameScript::SetCursorState`. I think this simply removes the cursor and hides the gui without disabling scripts See Interface::SetCutSceneMode |
| `470` | `setdialog()` | `0` | Executes GemRB `GameScript::SetDialogue`. |
| `471` | `setdialogrange(I:Val1*)` | `0` | Executes GemRB `GameScript::SetDialogueRange`. |
| `472` | `SetDialogue()` | `0` | Executes GemRB `GameScript::SetDialogue`. |
| `473` | `SetDialogueRange(I:Val1*)` | `0` | Executes GemRB `GameScript::SetDialogueRange`. |
| `474` | `SetDoorFlag(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetDoorFlag`. |
| `475` | `SetDoorLocked(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetDoorLocked`. |
| `476` | `SetEncounterProbability(I:Val1*)` | `0` | Executes GemRB `GameScript::SetEncounterProbability`. |
| `477` | `SetExtendedNight(I:Val1*)` | `0` | Executes GemRB `GameScript::SetExtendedNight`. ------------------------------------------------------------ Action Functions ------------------------------------------------------------- |
| `478` | `SetFaction(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetFaction`. |
| `479` | `setfavouritestokens(O:Object*)` | `0` | Executes GemRB `GameScript::SetPCStatsTokens`. gemrb extension |
| `480` | `SetGabber(O:Object*)` | `0` | Executes GemRB `GameScript::SetGabber`. |
| `30` | `SetGlobal(S:Name*,S:Area*,I:Value*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobal`. |
| `481` | `SetGlobalRandom(S:Name*,S:Area*,I:Val1*,I:Val2*,I:Val3*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobalRandom`. |
| `482` | `setglobalrandomplus(S:Name*,S:Area*,I:Val1*,I:Val2*,I:Val3*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobalRandom`. |
| `483` | `SetGlobalTimer(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobalTimer`. |
| `484` | `SetGlobalTimerOnce(S:Name*,S:Area*,I:Val1*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobalTimerOnce`. |
| `485` | `SetGlobalTimerRandom(S:Name*,S:Area*,I:Val1*,I:Val2*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetGlobalTimerRandom`. |
| `486` | `SetGlobalTint(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::SetGlobalTint`. |
| `487` | `SetHomeLocation(O:Object*,P:Target*)` | `0` | Executes GemRB `GameScript::SetHomeLocation`. |
| `488` | `SetHP(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetHP`. |
| `489` | `SetHPPercent(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetHPPercent`. |
| `490` | `SetInternal(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetInternal`. |
| `86` | `SetInterrupt(I:State*Boolean)` | `AF_INSTANT` | Executes GemRB `GameScript::SetInterrupt`. Instant (`AF_INSTANT` — executes immediately without queuing). |
| `491` | `SetItemFlags(O:Object*,S:Str1*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetItemFlags`. supports invitem.ids in ees |
| `492` | `SetLeavePartyDialogFile()` | `0` | Executes GemRB `GameScript::SetLeavePartyDialogFile`. |
| `493` | `setleavepartydialoguefile()` | `0` | Executes GemRB `GameScript::SetLeavePartyDialogFile`. |
| `494` | `SetMarkedSpell(I:Val1*)` | `0` | Executes GemRB `GameScript::SetMarkedSpell`. |
| `495` | `SetMasterArea()` | `0` | Executes GemRB `GameScript::SetMasterArea`. |
| `496` | `SetMazeEasier()` | `0` | Executes GemRB `GameScript::SetMazeEasier`. these actions directly manipulate a game variable (as the original engine) |
| `497` | `SetMazeHarder()` | `0` | Executes GemRB `GameScript::SetMazeHarder`. |
| `498` | `SetMoraleAI(I:Val1*)` | `0` | Executes GemRB `GameScript::SetMoraleAI`. these two didn't work in the original (bg2, ee) and were unused |
| `499` | `SetMusic(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetMusic`. |
| `500` | `SetMyTarget(O:Object*)` | `0` | Executes GemRB `GameScript::SetMyTarget`. the spell target and attack target are different only in iwd2 |
| `501` | `setname(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetApparentName`. |
| `502` | `SetNamelessClass(I:Val1*)` | `0` | Executes GemRB `GameScript::SetNamelessClass`. |
| `503` | `SetNamelessDeath(P:Target*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetNamelessDeath`. |
| `504` | `SetNamelessDeathParty(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetNamelessDeathParty`. |
| `505` | `SetNamelessDisguise(I:Val1*)` | `0` | Executes GemRB `GameScript::SetNamelessDisguise`. |
| `506` | `SetNoOneOnTrigger(O:Object*)` | `0` | Executes GemRB `GameScript::SetNoOneOnTrigger`. |
| `507` | `setnowaitx()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `508` | `SetNumTimesTalkedTo(I:Val1*)` | `0` | Executes GemRB `GameScript::SetNumTimesTalkedTo`. |
| `509` | `SetOriginalClass(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetOriginalClass`. gemrb extension |
| `510` | `SetPlayerSound(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetPlayerSound`. see sndslot.ids for strref1 meanings |
| `511` | `SetQuestDone(I:Val1*,I:Val3*)` | `0` | Executes GemRB `GameScript::SetQuestDone`. |
| `512` | `setregularnamestrref(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetRegularName`. |
| `513` | `SetRestEncounterChance(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetRestEncounterChance`. iwd |
| `514` | `SetRestEncounterProbabilityDay(I:Val1*)` | `0` | Executes GemRB `GameScript::SetRestEncounterProbabilityDay`. bg2 |
| `515` | `SetRestEncounterProbabilityNight(I:Val1*)` | `0` | Executes GemRB `GameScript::SetRestEncounterProbabilityNight`. |
| `516` | `SetSavedLocation(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetSavedLocation`. PST:has parameters, IWD2: no params |
| `517` | `SetSavedLocationPoint(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::SetSavedLocationPoint`. IWD2, sets the homepoint int0,int1,int2 |
| `518` | `SetScriptName(O:Object*)` | `0` | Executes GemRB `GameScript::SetScriptName`. |
| `519` | `SetSelection(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetSelection`. gemrb extension |
| `520` | `setsequence(I:Val1*)` | `0` | Executes GemRB `GameScript::PlaySequence`. PlaySequence without object parameter defaults to Sender |
| `521` | `SetStartPos(P:Target*)` | `0` | Executes GemRB `GameScript::SetStartPos`. IWD2, sets the *homepoint* P — the iwd version of SetHomeLocation handle [-1.-1] specially, if needed; ar6200.bcs has interesting use |
| `522` | `SetTeam(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetTeam`. this works on an object (pst) but can also work on actor itself (gemrb) |
| `523` | `SetTeamBit(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetTeamBit`. this works on an object (gemrb) or on Myself if object isn't given (iwd2) |
| `524` | `SetTextColor(I:Val1*)` | `0` | Executes GemRB `GameScript::SetTextColor`. unused and referencing a non-existing color.ids file this is a global change, since it takes no target, but it's not clear which color it affected, if it worked |
| `525` | `SetToken(I:Val1*)` | `0` | Executes GemRB `GameScript::SetToken`. |
| `396` | `SetToken2DA(S:ResRef*)` | `0` | Executes GemRB `GameScript::SetToken2DA`. gemrb extension Sets up multiple tokens randomly (one per 2da row) the row label column sets the token names |
| `526` | `SetTokenGlobal(S:Name*,S:Area*)` | `AF_MERGESTRINGS` | Executes GemRB `GameScript::SetTokenGlobal`. Assigns a numeric variable to the token |
| `527` | `SetTokenObject(O:Object*)` | `0` | Executes GemRB `GameScript::SetTokenObject`. Assigns the target object's name (not scriptname) to the token |
| `394` | `SetTrackString(I:StrRef, I:Flags, I:Difficulty)` | `0` | Executes GemRB `GameScript::SetTrackString`. gemrb extension for scriptable tracks |
| `528` | `SetupWish(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SetupWish`. Picks 5 lines from wish.2da Gets the 5 values (column is int0parameter) from the table. Sets the five wishpowerNN to 1, while resets the rest to 0. |
| `529` | `SetupWishObject(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetupWishObject`. The same as the previous action, except that the column parameter comes from the target object's wisdom directly (this action is not used in the original) |
| `530` | `SetVisualRange(I:Val1*)` | `0` | Executes GemRB `GameScript::SetVisualRange`. |
| `531` | `SetWorldmap()` | `0` | Executes GemRB `GameScript::SetWorldmap`. |
| `532` | `SetZoomViewport(P:Target*)` | `0` | Executes GemRB `GameScript::SetZoomViewport`. 463 SetZoomViewport(P:Point*) Changes the current zoom level to match the viewport size specified by the point parameter. The action has no effect if Zoom Lock has been enabled in the game options. |
| `533` | `SG(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::SG`. |
| `534` | `Shout(I:Val1*)` | `0` | Executes GemRB `GameScript::Shout`. |
| `535` | `sinisterpoof(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::CreateVisualEffect`. creates area effect at point |
| `83` | `SmallWait(I:Time*)` | `AF_BLOCKING` | Executes GemRB `GameScript::SmallWait`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `536` | `SmallWaitRandom(I:Val1*,I:Val2*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::SmallWaitRandom`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `537` | `SoundActivate(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SoundActivate`. not in IESDP but this one should affect ambients |
| `538` | `SpawnPtActivate(O:Object*)` | `0` | Executes GemRB `GameScript::SpawnPtActivate`. |
| `539` | `SpawnPtDeactivate(O:Object*)` | `0` | Executes GemRB `GameScript::SpawnPtDeactivate`. |
| `540` | `SpawnPtSpawn(O:Object*)` | `0` | Executes GemRB `GameScript::SpawnPtSpawn`. |
| `541` | `Spell()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::Spell`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is depleted, casting time is calculated, interruptible |
| `542` | `SpellCastEffect(O:Object*,S:Str1*,S:Str2*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SpellCastEffect`. |
| `543` | `SpellHitEffectPoint(O:Object*,P:Target*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SpellHitEffectPoint`. |
| `544` | `SpellHitEffectSprite(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::SpellHitEffectSprite`. |
| `545` | `SpellNoDec()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::SpellNoDec`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is not depleted (doesn't need to be memorised or known) casting time is calculated, interruptible |
| `546` | `SpellPoint()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::SpellPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is depleted, casting time is calculated, interruptible |
| `547` | `SpellPointNoDec()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::SpellPointNoDec`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is not depleted (doesn't need to be memorised or known) casting time is calculated, interruptible |
| `548` | `spellwait()` | `AF_BLOCKING | AF_ALIVE | AF_IWD2_OVERRIDE` | Executes GemRB `GameScript::Spell`. Blocking (`AF_BLOCKING` — holds action queue until finished). spell is depleted, casting time is calculated, interruptible |
| `549` | `StartCombatCounter()` | `0` | Executes GemRB `GameScript::StartCombatCounter`. |
| `120` | `StartCutScene(S:CutScene*)` | `0` | Executes GemRB `GameScript::StartCutScene`. StartCutScene("my_nifty_cut_scene") = StartCutSceneEx("my_nifty_cut_scene",FALSE) |
| `550` | `startcutsceneex(I:Val1*)` | `0` | Executes GemRB `GameScript::StartCutScene`. StartCutScene("my_nifty_cut_scene") = StartCutSceneEx("my_nifty_cut_scene",FALSE) |
| `121` | `StartCutSceneMode()` | `0` | Executes GemRB `GameScript::StartCutSceneMode`. |
| `551` | `startdialog()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased |
| `552` | `startdialoginterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `555` | `startdialognoname()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased |
| `556` | `startdialognoset()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueNoSet`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. No string, flags:0 |
| `557` | `startdialognosetinterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueNoSetInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `395` | `StartDialogOverride(S:DialogFile*,O:Target*,I:Unused,I:Unused,I:ConverseAsItem)` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueOverride`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased, don't set default optionally item name is used |
| `558` | `startdialogoverrideinterrupt(I:Val3*)` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueOverrideInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased, don't set default optionally item name is used |
| `553` | `StartDialogue()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased |
| `554` | `StartDialogueInterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `559` | `startdialoguenoname()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogue`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased |
| `560` | `StartDialogueNoSet()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueNoSet`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. No string, flags:0 |
| `561` | `StartDialogueNoSetInterrupt()` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueNoSetInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. |
| `562` | `StartDialogueOverride(I:Val3*)` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueOverride`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased, don't set default optionally item name is used |
| `563` | `StartDialogueOverrideInterrupt(I:Val3*)` | `AF_BLOCKING | AF_DIALOG` | Executes GemRB `GameScript::StartDialogueOverrideInterrupt`. Blocking (`AF_BLOCKING` — holds action queue until finished). Valid directly inside Dialogs. string0, no interrupt, talkcount increased, don't set default optionally item name is used |
| `564` | `StartMovie()` | `AF_BLOCKING` | Executes GemRB `GameScript::StartMovie`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `565` | `StartMusic(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::StartMusic`. starts the current area music (songtype is in int0Parameter) PlayAreaSong will set the CombatCounter to 150 if it is battlemusic (the Counter will tick back to 0) |
| `566` | `StartRainNow()` | `0` | Executes GemRB `GameScript::StartRainNow`. |
| `567` | `StartRandomTimer(I:Val1*,I:Val2*,I:Val3*)` | `0` | Executes GemRB `GameScript::StartRandomTimer`. |
| `568` | `StartSong(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::StartSong`. pst and bg2 can play a song designated by index (songs.ids in pst) actually pst has some extra params not currently implemented (never used - always the same) switchplaylist implements fade by simply scheduling the next music after the currently running one FIXME: This code is similar to PlayAreaSong, consider refactoring |
| `569` | `StartStore()` | `0` | Executes GemRB `GameScript::StartStore`. |
| `570` | `StartTimer(I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::StartTimer`. |
| `571` | `StateOverrideFlag(I:Val1*)` | `0` | Executes GemRB `GameScript::StateOverrideFlag`. |
| `572` | `StateOverrideTime(I:Val1*)` | `0` | Executes GemRB `GameScript::StateOverrideTime`. |
| `573` | `StaticPalette(O:Object*)` | `0` | Executes GemRB `GameScript::StaticPalette`. |
| `574` | `staticsequence(I:Val1*)` | `0` | Executes GemRB `GameScript::PlaySequence`. PlaySequence without object parameter defaults to Sender |
| `575` | `StaticStart(O:Object*)` | `0` | Executes GemRB `GameScript::StaticStart`. |
| `576` | `StaticStop(O:Object*)` | `0` | Executes GemRB `GameScript::StaticStop`. |
| `578` | `stickysinisterpoof(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::CreateVisualEffectObjectSticky`. gemrb extension: creates sticky vvc on actor or normal animation on object |
| `577` | `stopjoinrequests()` | `0` | Executes GemRB `GameScript::NoAction`. |
| `579` | `StopMoving()` | `0` | Executes GemRB `GameScript::StopMoving`. |
| `580` | `storepartylocations()` | `0` | Executes GemRB `GameScript::StorePartyLocation`. |
| `581` | `StoreZoomLevel()` | `0` | Executes GemRB `GameScript::StoreZoomLevel`. 464 StoreZoomLevel() Stores the current zoom level internally. It can be restored with RestoreZoomLevel(). The stored zoom level is not saved. |
| `582` | `Swing()` | `AF_ALIVE` | Executes GemRB `GameScript::Swing`. |
| `583` | `SwingOnce()` | `AF_ALIVE` | Executes GemRB `GameScript::SwingOnce`. |
| `584` | `TakeCreatureItems(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::TakeCreatureItems`. |
| `585` | `TakeItemList(O:Object*)` | `0` | Executes GemRB `GameScript::TakeItemList`. gemrb extension |
| `586` | `TakeItemListParty()` | `0` | Executes GemRB `GameScript::TakeItemListParty`. |
| `587` | `TakeItemListPartyNum(I:Val1*)` | `0` | Executes GemRB `GameScript::TakeItemListPartyNum`. |
| `588` | `TakeItemReplace(O:Object*,S:Str2*)` | `0` | Executes GemRB `GameScript::TakeItemReplace`. |
| `589` | `TakeObjectGoldGlobal(O:Object*)` | `0` | Executes GemRB `GameScript::TakeObjectGoldGlobal`. |
| `590` | `TakePartyGold(I:Val1*)` | `0` | Executes GemRB `GameScript::TakePartyGold`. |
| `591` | `TakePartyItem(S:Str1*)` | `0` | Executes GemRB `GameScript::TakePartyItem`. getting one single item |
| `592` | `TakePartyItemAll(S:Str1*)` | `0` | Executes GemRB `GameScript::TakePartyItemAll`. |
| `593` | `TakePartyItemNum(S:Str1*,I:Val1*)` | `0` | Executes GemRB `GameScript::TakePartyItemNum`. getting x single item |
| `594` | `TakePartyItemRange(S:Str1*)` | `0` | Executes GemRB `GameScript::TakePartyItemRange`. |
| `595` | `TeleportParty(P:Target*,I:Val1*)` | `0` | Executes GemRB `GameScript::TeleportParty`. |
| `596` | `TextScreen()` | `0` | Executes GemRB `GameScript::TextScreen`. |
| `597` | `TimedMoveToPoint(P:Target*,I:Val1*,I:Val2*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::TimedMoveToPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). movetopoint until timer is down or target reached |
| `598` | `tomsstringdisplayer(I:Val1*)` | `0` | Executes GemRB `GameScript::DisplayMessage`. |
| `338` | `transferinventory(O:Object*)` | `0` | Executes GemRB `GameScript::MoveInventory`. |
| `599` | `TransformItem(O:Object*)` | `0` | Executes GemRB `GameScript::TransformItem`. |
| `600` | `TransformItemAll(O:Object*)` | `0` | Executes GemRB `GameScript::TransformItemAll`. |
| `601` | `TransformPartyItem()` | `0` | Executes GemRB `GameScript::TransformPartyItem`. |
| `602` | `TransformPartyItemAll()` | `0` | Executes GemRB `GameScript::TransformPartyItemAll`. |
| `177` | `TriggerActivation(O:Object*,I:State*Boolean)` | `0` | Executes GemRB `GameScript::TriggerActivation`. |
| `392` | `TriggerWalkTo(O:Object*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::TriggerWalkTo`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `603` | `Turn()` | `0` | Executes GemRB `GameScript::Turn`. |
| `604` | `TurnAMT(I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::TurnAMT`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `605` | `UndoExplore()` | `0` | Executes GemRB `GameScript::UndoExplore`. |
| `606` | `Unhide()` | `0` | Executes GemRB `GameScript::Unhide`. |
| `607` | `UnhideGUI()` | `0` | Executes GemRB `GameScript::UnhideGUI`. |
| `608` | `UnloadArea(I:Val1*)` | `0` | Executes GemRB `GameScript::UnloadArea`. gemrb extension |
| `609` | `Unlock(O:Object*)` | `0` | Executes GemRB `GameScript::Unlock`. |
| `610` | `UnlockScroll()` | `0` | Executes GemRB `GameScript::UnlockScroll`. |
| `397` | `UnmakeGlobal(O:Object*)` | `0` | Executes GemRB `GameScript::UnMakeGlobal`. gemrb extension |
| `112` | `UseContainer()` | `AF_BLOCKING` | Executes GemRB `GameScript::UseContainer`. Blocking (`AF_BLOCKING` — holds action queue until finished). UseContainer uses the predefined target (like Nidspecial1 dialog hack) |
| `611` | `UseDoor()` | `AF_BLOCKING` | Executes GemRB `GameScript::UseDoor`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `612` | `UseItem(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `613` | `useitemability(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `614` | `UseItemPoint(P:Target*,I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItemPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `615` | `useitempointslot(P:Target*,I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItemPoint`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `616` | `useitemslot(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `617` | `useitemslotability(I:Val1*,I:Val2*,I:Val3*)` | `AF_BLOCKING` | Executes GemRB `GameScript::UseItem`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `618` | `vequip(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::SetArmourLevel`. |
| `619` | `VerbalConstant(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::VerbalConstant`. |
| `620` | `VerbalConstantHead(O:Object*,I:Val1*)` | `0` | Executes GemRB `GameScript::VerbalConstantHead`. this one works only on real actors, they got constants (soundoff.ids) |
| `63` | `Wait(I:Time*)` | `AF_BLOCKING` | Executes GemRB `GameScript::Wait`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `621` | `WaitAnimation(O:Object*,I:Val1*,I:Val2*)` | `AF_BLOCKING` | Executes GemRB `GameScript::WaitAnimation`. Blocking (`AF_BLOCKING` — holds action queue until finished). waitanimation: waiting while animation of target is of a certain type |
| `622` | `WaitRandom(I:Val1*,I:Val2*)` | `AF_BLOCKING | AF_ALIVE` | Executes GemRB `GameScript::WaitRandom`. Blocking (`AF_BLOCKING` — holds action queue until finished). |
| `623` | `WaitSync(I:Val1*)` | `AF_BLOCKING` | Executes GemRB `GameScript::WaitSync`. Blocking (`AF_BLOCKING` — holds action queue until finished). negates effect of faster AI speed |
| `67` | `Weather(I:Weather*Weather)` | `0` | Executes GemRB `GameScript::Weather`. |
| `624` | `XEquipItem(O:Object*,I:Val1*,I:Val2*)` | `0` | Executes GemRB `GameScript::XEquipItem`. same as equipitem, but with additional slots parameter, and object to perform action XEquipItem("00Troll1",Myself,SLOT_RING_LEFT,TRUE) |
| `625` | `ZoomLock(I:Val1*)` | `0` | Executes GemRB `GameScript::ZoomLock`. ... but they're already disabled; is this used more to enable them despite cutscene logic? 412 ZoomLock(I:Lock*Boolean) This action can be used to set zoom to 100%. When set to TRUE zoom factor is locked at 100% and can not be changed by user input. Setting it to FALSE restores the original zoom factor. |

---

## 3. Complete BAF / BCS Triggers Reference (421 Triggers)

| ID | Signature | Flags | Description |
|---:|---|---|---|
| `0x4002` | `Acquired()` | `0` | Evaluates GemRB condition `GameScript::Acquired`. |
| `0x4001` | `ActionListEmpty()` | `0` | Evaluates GemRB condition `GameScript::ActionListEmpty`. |
| `0x4120` | `ActuallyInCombat()` | `0` | Evaluates GemRB condition `GameScript::ActuallyInCombat`. gemrb extension |
| `0x4003` | `Alignment(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Alignment`. |
| `0x4004` | `Allegiance(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Allegiance`. |
| `0x4005` | `amiinwatcherskeeppleaseignorethelackofapostophe(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::AreaStartsWith`. lame bg2 uses a constant areaname prefix, this reduces its usability but in the spirit of flexibility, gemrb extension allows arbitrary prefixes |
| `0x4006` | `AnimState(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AnimState`. |
| `0x4007` | `AnyPCOnMap()` | `0` | Evaluates GemRB condition `GameScript::AnyPCOnMap`. |
| `0x4008` | `AnyPCSeesEnemy()` | `0` | Evaluates GemRB condition `GameScript::AnyPCSeesEnemy`. |
| `0x4009` | `AreaCheck()` | `0` | Evaluates GemRB condition `GameScript::AreaCheck`. |
| `0x400B` | `AreaCheckAllegiance(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AreaCheckAllegiance`. |
| `0x400A` | `AreaCheckObject(O:Object*,S:Str1*)` | `0` | Evaluates GemRB condition `GameScript::AreaCheckObject`. |
| `0x400C` | `AreaFlag(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AreaFlag`. gemrb extension |
| `0x400D` | `AreaRestDisabled()` | `0` | Evaluates GemRB condition `GameScript::AreaRestDisabled`. |
| `0x400E` | `AreaType(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AreaType`. |
| `0x4010` | `assaltedby(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AttackedBy`. |
| `0x411A` | `Assign(S:Statement*,I:Type*ArgType,I:Local*)` | `0` | Evaluates GemRB condition `GameScript::Assign`. |
| `0x4011` | `AtLocation(O:Object*,P:Point*)` | `0` | Evaluates GemRB condition `GameScript::AtLocation`. gemrb extension |
| `0x4012` | `AttackedBy(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AttackedBy`. |
| `0x4013` | `BecameVisible()` | `0` | Evaluates GemRB condition `GameScript::BecameVisible`. |
| `0x4014` | `BeenInParty()` | `0` | Evaluates GemRB condition `GameScript::BeenInParty`. |
| `0x4015` | `BitCheck(S:Str1*,I:Value1*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::BitCheck`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4016` | `BitCheckExact(S:Str1*,I:Value1*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::BitCheckExact`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4017` | `bitglobal(S:Name*,S:Area*,I:Value1*,I:Value2*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::BitGlobal_Trigger`. Merges Area + Name strings (`TF_MERGESTRINGS`). OR would make sense only if this trigger changes the value of the variable should I do that??? |
| `0x4107` | `BouncingSpellLevel(O:Object*,I:Level*)` | `0` | Evaluates GemRB condition `GameScript::BouncingSpellLevel`. |
| `0x4018` | `BreakingPoint()` | `0` | Evaluates GemRB condition `GameScript::BreakingPoint`. ------------------------------------------------------------- Trigger Functions ------------------------------------------------------------- bg1 and bg2 have some dead bcs code - perhaps the first implementation of morale, since the uses suggest being able to detect panic |
| `0x4019` | `ButtonDisabled(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ButtonDisabled`. is the specified button disabled? Values are from button.ids and match ACT_STEALTH ... except ACT_QSLOT4 is their BATTLE_SONG and ACT_DEFEND is SCREEN_INVENTORY, whatever that's supposed to mean |
| `0x401A` | `calanderday(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDay`. gemrb extension |
| `0x401D` | `calanderdaygt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDayGT`. gemrb extension |
| `0x401F` | `calanderdaylt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDayLT`. gemrb extension |
| `0x401B` | `CalendarDay(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDay`. gemrb extension |
| `0x401E` | `CalendarDayGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDayGT`. gemrb extension |
| `0x4020` | `CalendarDayLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CalendarDayLT`. gemrb extension |
| `0x4021` | `CalledByName(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::CalledByName`. this one checks scriptname (deathvar), i hope it is right IsScriptName depends on this too Name is another (similar function) |
| `0x4022` | `CanEquipRanged()` | `0` | Evaluates GemRB condition `GameScript::CanEquipRanged`. |
| `0x4024` | `CanTurn(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CanTurn`. |
| `0x4025` | `ChargeCount(O:Object*,I:Value1*,I:Value2*,I:Value3*)` | `0` | Evaluates GemRB condition `GameScript::ChargeCount`. 0 - ability, 1 - number, 2 - mode |
| `0x4026` | `CharName(O:Object*,S:Str1*)` | `0` | Evaluates GemRB condition `GameScript::CharName`. This is checking on the character's name as it was typed in |
| `0x4027` | `CheckAreaDiffLevel(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CheckAreaDiffLevel`. the original was more complicated, but we simplify by doing more work in AREImporter |
| `0x4028` | `CheckDoorFlags(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CheckDoorFlags`. |
| `0x4029` | `checkitemslot(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HasItemSlot`. |
| `0x402A` | `CheckPartyAverageLevel(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckPartyAverageLevel`. no idea if it checks only alive partymembers |
| `0x402B` | `CheckPartyLevel(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CheckPartyLevel`. no idea if it checks only alive partymembers or if it is average or not |
| `0x402C` | `CheckSkill(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckSkill`. |
| `0x402D` | `CheckSkillGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckSkillGT`. |
| `0x402E` | `CheckSkillLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckSkillLT`. |
| `0x402F` | `CheckSpellState(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CheckSpellState`. |
| `0x4030` | `CheckStat(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckStat`. |
| `0x4031` | `CheckStatGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckStatGT`. |
| `0x4032` | `CheckStatLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::CheckStatLT`. |
| `0x4033` | `Class(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Class`. should return *_ALL stuff |
| `0x4037` | `ClassEx(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ClassEx`. |
| `0x4038` | `ClassLevel(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::ClassLevel`. works intuitively only with single-classed characters — the way the originals use it ees support classcat.ids |
| `0x403A` | `ClassLevelGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::ClassLevelGT`. |
| `0x403B` | `ClassLevelLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::ClassLevelLT`. |
| `0x403C` | `Clicked()` | `0` | Evaluates GemRB condition `GameScript::Clicked`. |
| `0x403D` | `Closed()` | `0` | Evaluates GemRB condition `GameScript::Closed`. closed for doors |
| `0x403E` | `CombatCounter(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CombatCounter`. |
| `0x403F` | `CombatCounterGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CombatCounterGT`. |
| `0x4040` | `CombatCounterLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CombatCounterLT`. |
| `0x4041` | `Contains(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Contains`. the int0 parameter is an addition, normally it is 0 |
| `0x4045` | `CreatureHidden(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::CreatureHidden`. |
| `0x4046` | `creatureinarea()` | `0` | Evaluates GemRB condition `GameScript::AreaCheck`. |
| `0x4042` | `CurrentAmmo(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::CurrentAmmo`. |
| `0x4043` | `CurrentAreaIs(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::CurrentAreaIs`. lame iwd2 uses a numeric area identifier, this reduces its usability |
| `0x4044` | `CutSceneBroken()` | `0` | Evaluates GemRB condition `GameScript::CutSceneBroken`. TODO: ee, returns true if a breakable cutscene has been terminated by the user |
| `0x4047` | `DamageTaken(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::DamageTaken`. these triggers work on the current damage (not the last damage) actually, they use lastdamage |
| `0x4048` | `DamageTakenGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::DamageTakenGT`. |
| `0x4049` | `DamageTakenLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::DamageTakenLT`. |
| `0x404A` | `Dead(O:Object*,S:Str1*)` | `0` | Evaluates GemRB condition `GameScript::Dead`. this function is different in every engines, if you use a string0parameter then it will be considered as a variable check you can also use an object parameter (like in iwd) |
| `0x404B` | `Delay(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Delay`. |
| `0x404D` | `Detect()` | `0` | Evaluates GemRB condition `GameScript::Detect`. |
| `0x404E` | `Detected(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Detected`. |
| `0x404F` | `Die()` | `0` | Evaluates GemRB condition `GameScript::Die`. |
| `0x4050` | `Died()` | `0` | Evaluates GemRB condition `GameScript::Died`. |
| `0x4051` | `Difficulty(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::Difficulty`. |
| `0x4052` | `DifficultyGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::DifficultyGT`. |
| `0x4053` | `DifficultyLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::DifficultyLT`. |
| `0x4054` | `Disarmed()` | `0` | Evaluates GemRB condition `GameScript::Disarmed`. |
| `0x4055` | `DisarmFailed()` | `0` | Evaluates GemRB condition `GameScript::DisarmFailed`. |
| `0x411C` | `E(I:Num1*,I:Num2*)` | `0` | Evaluates GemRB condition `GameScript::E`. |
| `0x004C` | `Entered(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::Entered`. |
| `0x4056` | `EntirePartyOnMap()` | `0` | Evaluates GemRB condition `GameScript::EntirePartyOnMap`. |
| `0x411B` | `Eval(S:Expression*,I:Type*ArgType,I:Loc*)` | `0` | Evaluates GemRB condition `GameScript::Eval`. |
| `0x4057` | `Exists(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::Exists`. ignores range, but object matching like [PC] can still limit it |
| `0x4058` | `ExtendedStateCheck(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ExtendedStateCheck`. |
| `0x4059` | `ExtraProficiency(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ExtraProficiency`. this is a PST specific stat, shows how many free proficiency slots we got we use an unused stat for it |
| `0x405A` | `ExtraProficiencyGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ExtraProficiencyGT`. |
| `0x405B` | `ExtraProficiencyLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ExtraProficiencyLT`. |
| `0x405C` | `Faction(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Faction`. |
| `0x405D` | `failedtoopen()` | `0` | Evaluates GemRB condition `GameScript::OpenFailed`. |
| `0x405E` | `FallenPaladin()` | `0` | Evaluates GemRB condition `GameScript::FallenPaladin`. |
| `0x405F` | `FallenRanger()` | `0` | Evaluates GemRB condition `GameScript::FallenRanger`. |
| `0x4060` | `False()` | `0` | Evaluates GemRB condition `GameScript::False`. |
| `0x4061` | `forcemarkedspell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ForceMarkedSpell_Trigger`. |
| `0x4062` | `Frame(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::Frame`. works only on animations? Be careful when converting to GetScriptableFromObject, it won't return animations (those are not scriptable) |
| `0x4063` | `g(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::G_Trigger`. |
| `0x4064` | `Gender(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Gender`. |
| `0x4065` | `General(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::General`. |
| `0x4066` | `ggt(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::GGT_Trigger`. |
| `0x400F` | `Global(S:Name*,S:Area*,I:Value*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::Global`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4068` | `globalandglobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalAndGlobal_Trigger`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4069` | `globalband(S:Name*,S:Area*,I:Value1*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::BitCheck`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406A` | `globalbandglobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalBAndGlobal_Trigger`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406B` | `GlobalBAndGlobalExact(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalBAndGlobalExact`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406C` | `globalbitglobal(S:Name*,S:Area*,I:Value2*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalBitGlobal_Trigger`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406D` | `globalequalsglobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalsEqual`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4034` | `GlobalGT(S:Name*,S:Area*,I:Value*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalGT`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406E` | `GlobalGTGlobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalGTGlobal`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4035` | `GlobalLT(S:Name*,S:Area*,I:Value*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalLT`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x406F` | `GlobalLTGlobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalLTGlobal`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4070` | `globalorglobal(S:Name*,S:Area*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::GlobalOrGlobal_Trigger`. Merges Area + Name strings (`TF_MERGESTRINGS`). |
| `0x4071` | `GlobalsEqual(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalsEqual`. |
| `0x4072` | `GlobalsGT(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalsGT`. |
| `0x4073` | `GlobalsLT(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalsLT`. |
| `0x4074` | `GlobalTimerExact(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalTimerExact`. |
| `0x4075` | `GlobalTimerExpired(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalTimerExpired`. |
| `0x4076` | `GlobalTimerNotExpired(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalTimerNotExpired`. globaltimernotexpired returns false if the timer doesn't exist or is zero |
| `0x4077` | `GlobalTimerStarted(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::GlobalTimerStarted`. globaltimerstarted returns false if the timer doesn't exist |
| `0x4067` | `glt(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::GLT_Trigger`. |
| `0x411D` | `GT(I:Num1*,I:Num2*)` | `0` | Evaluates GemRB condition `GameScript::GT`. |
| `0x4078` | `Happiness(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Happiness`. |
| `0x4079` | `HappinessGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HappinessGT`. |
| `0x407A` | `HappinessLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HappinessLT`. |
| `0x407B` | `HarmlessClosed()` | `0` | Evaluates GemRB condition `GameScript::HarmlessClosed`. |
| `0x407C` | `HarmlessEntered()` | `0` | Evaluates GemRB condition `GameScript::HarmlessEntered`. |
| `0x407D` | `HarmlessOpened()` | `0` | Evaluates GemRB condition `GameScript::HarmlessOpened`. |
| `0x407E` | `HasBounceEffects(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasBounceEffects`. |
| `0x407F` | `HasDLC()` | `0` | Evaluates GemRB condition `GameScript::HasDLC`. always evaluates to true on Windows/OS X/Linux (there's no DLC); on other platforms it depends TODO: add the real check |
| `0x4080` | `HasImmunityEffects(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasImmunityEffects`. |
| `0x4081` | `hasinnateability(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HaveSpell`. |
| `0x4082` | `HasItem(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::HasItem`. the int0 parameter is an addition, normally it is 0 also as a variant: HasItemType(object, flags, ignoreDestructible) returns true if there's any matching item HasItemType can't look into bags due to flags type, while HasItem does |
| `0x4083` | `HasItemCategory(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::HasItemCategory`. does the object have an item of the specified type (itemcat.ids)? Is it equipped as well? |
| `0x4084` | `hasitemequiped(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasItemEquipped`. |
| `0x4085` | `hasitemequipedreal(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasItemEquippedReal`. this is only used for Lilarcor in the originals, where it matter that the weapon is actually being used same as HasItemEquipped, but only the currently equipped weapon slot is checked alongside the rest |
| `0x4086` | `HasItemEquipped(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasItemEquipped`. |
| `0x4087` | `HasItemEquippedReal(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasItemEquippedReal`. this is only used for Lilarcor in the originals, where it matter that the weapon is actually being used same as HasItemEquipped, but only the currently equipped weapon slot is checked alongside the rest |
| `0x4088` | `hasiteminslot(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HasItemSlot`. |
| `0x4089` | `HasItemSlot(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HasItemSlot`. |
| `0x408A` | `hasitemtype(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::HasItem`. the int0 parameter is an addition, normally it is 0 also as a variant: HasItemType(object, flags, ignoreDestructible) returns true if there's any matching item HasItemType can't look into bags due to flags type, while HasItem does |
| `0x408B` | `HasItemTypeSlot(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::HasItemTypeSlot`. gemrb extension HasItemTypeSlot(Object, SLOT, ItemType) returns true if the item in SLOT is of ItemType |
| `0x408C` | `hasweaponequiped(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasWeaponEquipped`. if the equipped slot is not a fist, this is true |
| `0x408D` | `HasWeaponEquipped(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::HasWeaponEquipped`. if the equipped slot is not a fist, this is true |
| `0x408E` | `HaveAnySpells()` | `0` | Evaluates GemRB condition `GameScript::HaveAnySpells`. |
| `0x408F` | `haveknownspell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::KnowSpell`. gemrb extension |
| `0x4090` | `haveknownspellres(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::KnowSpell`. gemrb extension |
| `0x4091` | `HaveSpell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HaveSpell`. |
| `0x4092` | `HaveSpellParty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HaveSpellParty`. |
| `0x4093` | `havespellres(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HaveSpell`. |
| `0x4094` | `haveusableweapon(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::OutOfAmmo`. it is impossible to equip a bow without projectile (it will be fist) So outofammo equals fist is equipped |
| `0x4095` | `HaveUsableWeaponEquipped()` | `0` | Evaluates GemRB condition `GameScript::HaveUsableWeaponEquipped`. gemrb extension returns true if a weapon is equipped and target is in range if a bow is equipped without projectile, it is useless (but it will be a fist)! |
| `0x4096` | `Heard(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Heard`. |
| `0x4097` | `help(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::Help_Trigger`. |
| `0x4098` | `HelpEX(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HelpEX`. |
| `0x4099` | `HitBy(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HitBy`. |
| `0x409A` | `HotKey(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HotKey`. |
| `0x409B` | `HP(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HP`. |
| `0x409C` | `HPGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HPGT`. |
| `0x4117` | `HPLost(O:Object*,I:Hit Points*)` | `0` | Evaluates GemRB condition `GameScript::HPLost`. |
| `0x4118` | `HPLostGT(O:Object*,I:Hit Points*)` | `0` | Evaluates GemRB condition `GameScript::HPLostGT`. |
| `0x4119` | `HPLostLT(O:Object*,I:Hit Points*)` | `0` | Evaluates GemRB condition `GameScript::HPLostLT`. |
| `0x409D` | `HPLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HPLT`. |
| `0x409E` | `HPPercent(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HPPercent`. |
| `0x409F` | `HPPercentGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HPPercentGT`. |
| `0x40A0` | `HPPercentLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::HPPercentLT`. |
| `0x40A1` | `ifvalidforpartydialog(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsValidForPartyDialog`. atm this checks for InParty and See, it is unsure what is required |
| `0x40A2` | `ifvalidforpartydialogue(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsValidForPartyDialog`. atm this checks for InParty and See, it is unsure what is required |
| `0x410B` | `ImmuneToSpellLevel(O:Object*,I:Level*)` | `0` | Evaluates GemRB condition `GameScript::ImmuneToSpellLevel`. was added to EEs |
| `0x40A3` | `InActiveArea(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InActiveArea`. |
| `0x40A4` | `InCutSceneMode()` | `0` | Evaluates GemRB condition `GameScript::InCutSceneMode`. |
| `0x40A5` | `INI(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::INI`. |
| `0x40A6` | `InLine(O:Object*,S:Str1*)` | `0` | Evaluates GemRB condition `GameScript::InLine`. |
| `0x40A7` | `InMyArea(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InMyArea`. |
| `0x40A8` | `InMyGroup(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InMyGroup`. |
| `0x40A9` | `InParty()` | `0` | Evaluates GemRB condition `GameScript::InParty`. |
| `0x40AA` | `InPartyAllowDead()` | `0` | Evaluates GemRB condition `GameScript::InPartyAllowDead`. |
| `0x40AB` | `InPartySlot(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::InPartySlot`. |
| `0x40AF` | `InteractingWith(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InteractingWith`. |
| `0x40AC` | `Internal(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::Internal`. |
| `0x40AD` | `InternalGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::InternalGT`. |
| `0x40AE` | `InternalLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::InternalLT`. |
| `0x40B0` | `InTrap(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::InTrap`. |
| `0x40B1` | `InventoryFull(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InventoryFull`. |
| `0x40B2` | `inview()` | `0` | Evaluates GemRB condition `GameScript::LOS`. |
| `0x40B3` | `inwatcherskeep(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::AreaStartsWith`. lame bg2 uses a constant areaname prefix, this reduces its usability but in the spirit of flexibility, gemrb extension allows arbitrary prefixes |
| `0x40B4` | `InWeaponRange(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::InWeaponRange`. this trigger always checks the right hand weapon? |
| `0x40B5` | `IsAClown(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsAClown`. |
| `0x40B6` | `IsActive(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsActive`. returns true if the trap or infopoint is active returns true if the actor is active returns true if the sound source is active returns true if container is active |
| `0x40B7` | `isanimationid(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::AnimationID`. |
| `0x40B8` | `IsCreatureAreaFlag(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::IsCreatureAreaFlag`. |
| `0x40B9` | `IsCreatureHiddenInShadows()` | `0` | Evaluates GemRB condition `GameScript::IsCreatureHiddenInShadows`. |
| `0x40C1` | `IsExtendedNight()` | `0` | Evaluates GemRB condition `GameScript::IsExtendedNight`. |
| `0x40BA` | `IsFacingObject(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsFacingObject`. |
| `0x40BB` | `IsFacingSavedRotation(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsFacingSavedRotation`. GemRB currently stores the saved location in a local variable, but it is actually stored in the .gam structure (only for PCs) |
| `0x40BC` | `IsForcedRandomEncounterActive()` | `0` | Evaluates GemRB condition `GameScript::IsForcedRandomEncounterActive`. true only if a random encounter to the specified area has been initialized by a preceding call of ForceRandomEncounter() or ForceRandomEncounterEntry() we cheat a bit, assuming it's always a new area |
| `0x40BD` | `IsGabber(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsGabber`. |
| `0x40BE` | `isheartoffurymodeon()` | `0` | Evaluates GemRB condition `GameScript::NightmareModeOn`. |
| `0x40BF` | `IsInGuardianMantle(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsInGuardianMantle`. returns true if the immunity flag is set (attacker has to make a successful spell save to hit the target) |
| `0x40C0` | `IsLocked(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsLocked`. |
| `0x40C2` | `IsMarkedSpell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::IsMarkedSpell`. |
| `0x40C3` | `IsOverMe()` | `0` | Evaluates GemRB condition `GameScript::IsOverMe`. |
| `0x40C4` | `IsPathCriticalObject(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsPathCriticalObject`. |
| `0x40C5` | `IsPlayerNumber(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::IsPlayerNumber`. |
| `0x40C6` | `IsRotation(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::IsRotation`. |
| `0x40C7` | `isscriptname(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::CalledByName`. this one checks scriptname (deathvar), i hope it is right IsScriptName depends on this too Name is another (similar function) |
| `0x40C8` | `IsSpellTargetValid(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::IsSpellTargetValid`. |
| `0x40C9` | `IsTeamBitOn(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::IsTeamBitOn`. if object parameter is given (gemrb) it is used otherwise it works on the current object (iwd2) |
| `0x40CA` | `IsTouchGUI()` | `0` | Evaluates GemRB condition `GameScript::IsTouchGUI`. |
| `0x40CB` | `IsValidForPartyDialog(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsValidForPartyDialog`. atm this checks for InParty and See, it is unsure what is required |
| `0x40CC` | `isvalidforpartydialogue(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsValidForPartyDialog`. atm this checks for InParty and See, it is unsure what is required |
| `0x40CD` | `IsWeaponRanged(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::IsWeaponRanged`. |
| `0x40CE` | `IsWeather(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::IsWeather`. gemrb extension |
| `0x40CF` | `ItemIsIdentified(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::ItemIsIdentified`. |
| `0x40D0` | `Joins()` | `0` | Evaluates GemRB condition `GameScript::Joins`. |
| `0x40D1` | `Killed()` | `0` | Evaluates GemRB condition `GameScript::Killed`. |
| `0x40D2` | `Kit(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Kit`. |
| `0x40D3` | `KnowSpell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::KnowSpell`. gemrb extension |
| `0x40D4` | `lastmarkedobject()` | `0` | Evaluates GemRB condition `GameScript::LastMarkedObject_Trigger`. |
| `0x40D5` | `LastPersonTalkedTo(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::LastPersonTalkedTo`. |
| `0x40D6` | `Leaves()` | `0` | Evaluates GemRB condition `GameScript::Leaves`. |
| `0x40D7` | `Level(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Level`. |
| `0x40D8` | `LevelGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::LevelGT`. |
| `0x40D9` | `LevelInClass(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::LevelInClass`. iwd2 and pst have different order of parameters: ClassLevelGT(Protagonist,MAGE,10) LevelInClass(Myself,10,CLERIC) |
| `0x40DA` | `LevelInClassGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::LevelInClassGT`. |
| `0x40DB` | `LevelInClassLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::LevelInClassLT`. |
| `0x40DC` | `LevelLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::LevelLT`. |
| `0x40DD` | `LevelParty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::LevelParty`. |
| `0x40DE` | `LevelPartyGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::LevelPartyGT`. |
| `0x40DF` | `LevelPartyLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::LevelPartyLT`. |
| `0x40E0` | `LocalsEqual(S:Str1*,S:Str2*)` | `0` | Evaluates GemRB condition `GameScript::LocalsEqual`. |
| `0x40E1` | `LocalsGT(S:Str1*,S:Str2*)` | `0` | Evaluates GemRB condition `GameScript::LocalsGT`. |
| `0x40E2` | `LocalsLT(S:Str1*,S:Str2*)` | `0` | Evaluates GemRB condition `GameScript::LocalsLT`. |
| `0x40E3` | `LOS()` | `0` | Evaluates GemRB condition `GameScript::LOS`. |
| `0x411E` | `LT(I:Num1*,I:Num2*)` | `0` | Evaluates GemRB condition `GameScript::LT`. |
| `0x40E4` | `ModalState(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ModalState`. Modalstate in IWD2 allows specifying an object |
| `0x40E5` | `modalstateobject(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ModalState`. Modalstate in IWD2 allows specifying an object |
| `0x40E6` | `Morale(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Morale`. |
| `0x40E7` | `MoraleGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::MoraleGT`. |
| `0x40E8` | `MoraleLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::MoraleLT`. |
| `0x4101` | `MovementRate(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::MovementRate`. |
| `0x4102` | `MovementRateGT(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::MovementRateGT`. |
| `0x4103` | `MovementRateLT(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::MovementRateLT`. |
| `0x40E9` | `name(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::CalledByName`. this one checks scriptname (deathvar), i hope it is right IsScriptName depends on this too Name is another (similar function) |
| `0x40EA` | `NamelessBitTheDust()` | `0` | Evaluates GemRB condition `GameScript::NamelessBitTheDust`. |
| `0x40EB` | `NearbyDialog()` | `0` | Evaluates GemRB condition `GameScript::NearbyDialog`. |
| `0x40EC` | `nearbydialogue()` | `0` | Evaluates GemRB condition `GameScript::NearbyDialog`. |
| `0x40ED` | `NearLocation(O:Object*,P:Point*,I:Value1*,I:Value2*,I:Value3*)` | `0` | Evaluates GemRB condition `GameScript::NearLocation`. in pst this is a point in iwd2 this is not a point and -2,-2 is treated specially in iwd2 (Jorun in Targos) |
| `0x40EE` | `NearSavedLocation(O:Object*,S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NearSavedLocation`. EEs extend this to NearSavedLocation(O:Object*,S:Global*,I:Range*) |
| `0x40EF` | `NightmareModeOn()` | `0` | Evaluates GemRB condition `GameScript::NightmareModeOn`. |
| `0x40F0` | `NotStateCheck(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NotStateCheck`. |
| `0x40F1` | `NullDialog(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::NullDialog`. we check if target is currently in dialog or not |
| `0x40F2` | `nulldialogue(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::NullDialog`. we check if target is currently in dialog or not |
| `0x40F3` | `numberoftimestalkedto(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesTalkedTo`. in fact this could be used only on Sender, but we want to enhance these triggers and actions to accept an object argument whenever possible. 0 defaults to Myself (Sender) |
| `0x4108` | `NumBouncingSpellLevel(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumBouncingSpellLevel`. |
| `0x4109` | `NumBouncingSpellLevelGT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumBouncingSpellLevelGT`. |
| `0x410A` | `NumBouncingSpellLevelLT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumBouncingSpellLevelLT`. |
| `0x40F4` | `numcreature(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatures`. |
| `0x40F5` | `numcreaturegt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreaturesGT`. |
| `0x40F6` | `numcreaturelt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreaturesLT`. |
| `0x40F7` | `NumCreaturesAtMyLevel(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreaturesAtMyLevel`. |
| `0x40F8` | `NumCreaturesGTMyLevel(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreaturesGTMyLevel`. |
| `0x40F9` | `NumCreaturesLTMyLevel(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreaturesLTMyLevel`. |
| `0x40FA` | `NumCreatureVsParty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsParty`. |
| `0x40FB` | `NumCreatureVsPartyGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsPartyGT`. |
| `0x40FC` | `NumCreatureVsPartyLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsPartyLT`. |
| `0x40FD` | `NumDead(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumDead`. |
| `0x40FE` | `NumDeadGT(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumDeadGT`. |
| `0x411F` | `NumDeadLT(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumDeadLT`. |
| `0x410C` | `NumImmuneToSpellLevel(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumImmuneToSpellLevel`. |
| `0x410D` | `NumImmuneToSpellLevelGT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumImmuneToSpellLevelGT`. |
| `0x410E` | `NumImmuneToSpellLevelLT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumImmuneToSpellLevelLT`. |
| `0x4121` | `numinparty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountEQ`. |
| `0x4122` | `numinpartyalive(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountAliveEQ`. |
| `0x4123` | `numinpartyalivegt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountAliveGT`. |
| `0x4124` | `numinpartyalivelt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountAliveLT`. |
| `0x4125` | `numinpartygt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountGT`. |
| `0x4126` | `numinpartylt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountLT`. |
| `0x4127` | `NumItems(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItems`. |
| `0x4128` | `NumItemsGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsGT`. |
| `0x4129` | `NumItemsLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsLT`. |
| `0x412A` | `NumItemsParty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsParty`. |
| `0x412B` | `NumItemsPartyGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsPartyGT`. |
| `0x412C` | `NumItemsPartyLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsPartyLT`. |
| `0x412D` | `NumKilledByParty(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumKilledByParty`. |
| `0x412E` | `NumKilledByPartyGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumKilledByPartyGT`. |
| `0x412F` | `NumKilledByPartyLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumKilledByPartyLT`. |
| `0x4104` | `NumMirrorImages(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::NumMirrorImages`. Compares the number of mirror images present on the target creature specified by Object to Value. |
| `0x4105` | `NumMirrorImagesGT(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::NumMirrorImagesGT`. |
| `0x4106` | `NumMirrorImagesLT(O:Object*,I:Value*)` | `0` | Evaluates GemRB condition `GameScript::NumMirrorImagesLT`. |
| `0x4130` | `NumTimesInteracted(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteracted`. |
| `0x4131` | `NumTimesInteractedGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteractedGT`. |
| `0x4132` | `NumTimesInteractedLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteractedLT`. |
| `0x4133` | `NumTimesInteractedObject(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteractedObject`. gemrb extension interacting npc counts were restricted to 24 gemrb will increase a local variable in the interacting npc, with the scriptname of the target npc |
| `0x4134` | `NumTimesInteractedObjectGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteractedObjectGT`. gemrb extension |
| `0x4135` | `NumTimesInteractedObjectLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesInteractedObjectLT`. gemrb extension |
| `0x4039` | `NumTimesTalkedTo(I:Num*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesTalkedTo`. in fact this could be used only on Sender, but we want to enhance these triggers and actions to accept an object argument whenever possible. 0 defaults to Myself (Sender) |
| `0x4136` | `NumTimesTalkedToGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesTalkedToGT`. |
| `0x4137` | `NumTimesTalkedToLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumTimesTalkedToLT`. |
| `0x4113` | `NumTrappingSpellLevel(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumTrappingSpellLevel`. |
| `0x4114` | `NumTrappingSpellLevelGT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumTrappingSpellLevelGT`. |
| `0x4115` | `NumTrappingSpellLevelLT(O:Object*,I:Level*,I:Amount*)` | `0` | Evaluates GemRB condition `GameScript::NumTrappingSpellLevelLT`. |
| `0x4138` | `ObjectActionListEmpty(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::ObjectActionListEmpty`. |
| `0x4139` | `objitemcounteq(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItems`. |
| `0x413A` | `objitemcountgt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsGT`. |
| `0x413B` | `objitemcountlt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsLT`. |
| `0x0036` | `OnCreation()` | `0` | Evaluates GemRB condition `GameScript::OnCreation`. |
| `0x413C` | `OnIsland(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::OnIsland`. |
| `0x413D` | `OnScreen()` | `0` | Evaluates GemRB condition `GameScript::OnScreen`. this checks if the launch point is onscreen, a more elaborate check would see if any piece of the Scriptable is onscreen, what is the original behaviour? |
| `0x413E` | `Opened()` | `0` | Evaluates GemRB condition `GameScript::Opened`. opened for doors/containers |
| `0x413F` | `OpenFailed()` | `0` | Evaluates GemRB condition `GameScript::OpenFailed`. |
| `0x4140` | `OpenState(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::OpenState`. |
| `0x4141` | `Or(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Or`. |
| `0x4116` | `OriginalClass(O:Object*,I:Class*Class)` | `0` | Evaluates GemRB condition `GameScript::OriginalClass`. Returns true if the target creature specified by Object is dual-classed and the original class matches Class. was added to EEs |
| `0x4142` | `OutOfAmmo(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::OutOfAmmo`. it is impossible to equip a bow without projectile (it will be fist) So outofammo equals fist is equipped |
| `0x4143` | `OwnsFloaterMessage(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::OwnsFloaterMessage`. |
| `0x4144` | `PartyCountEQ(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountEQ`. |
| `0x4145` | `PartyCountGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountGT`. |
| `0x4146` | `PartyCountLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyCountLT`. |
| `0x4147` | `PartyGold(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyGold`. |
| `0x4148` | `PartyGoldGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyGoldGT`. |
| `0x4149` | `PartyGoldLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyGoldLT`. |
| `0x414A` | `PartyHasItem(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PartyHasItem`. |
| `0x414B` | `PartyHasItemIdentified()` | `0` | Evaluates GemRB condition `GameScript::PartyHasItemIdentified`. |
| `0x414C` | `partyitemcounteq(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsParty`. |
| `0x414D` | `partyitemcountgt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsPartyGT`. |
| `0x414E` | `partyitemcountlt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumItemsPartyLT`. |
| `0x414F` | `partylevelvs(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsParty`. |
| `0x4150` | `partylevelvsgt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsPartyGT`. |
| `0x4151` | `partylevelvslt(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::NumCreatureVsPartyLT`. |
| `0x4152` | `PartyMemberDied()` | `0` | Evaluates GemRB condition `GameScript::PartyMemberDied`. |
| `0x4153` | `PartyRested()` | `0` | Evaluates GemRB condition `GameScript::PartyRested`. |
| `0x4154` | `PCCanSeePoint(P:Point*)` | `0` | Evaluates GemRB condition `GameScript::PCCanSeePoint`. |
| `0x4155` | `PCInStore()` | `0` | Evaluates GemRB condition `GameScript::PCInStore`. |
| `0x4156` | `PersonalSpaceDistance(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::PersonalSpaceDistance`. |
| `0x4157` | `PickLockFailed()` | `0` | Evaluates GemRB condition `GameScript::PickLockFailed`. |
| `0x4158` | `PickpocketFailed()` | `0` | Evaluates GemRB condition `GameScript::PickpocketFailed`. |
| `0x4159` | `Proficiency(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::Proficiency`. ees added bg2-style proficiency matching on top of what pst supported and limited it to lower bits matching probably to account for dualclassing we store all of them in the same range of stats |
| `0x415A` | `ProficiencyGT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::ProficiencyGT`. |
| `0x415B` | `ProficiencyLT(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::ProficiencyLT`. |
| `0x415C` | `Race(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Race`. |
| `0x415D` | `RandomNum(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::RandomNum`. |
| `0x415E` | `RandomNumGT(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::RandomNumGT`. |
| `0x415F` | `RandomNumLT(I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::RandomNumLT`. |
| `0x4160` | `RandomStatCheck(O:Object*,I:Value1*,I:Value2*,I:Value3*)` | `0` | Evaluates GemRB condition `GameScript::RandomStatCheck`. this is a PST action, it's using delta.ids, not diffmode.ids |
| `0x4161` | `Range(O:Object*,I:Value1*,I:Value2*)` | `0` | Evaluates GemRB condition `GameScript::Range`. |
| `0x4162` | `Reaction(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Reaction`. |
| `0x4163` | `ReactionGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ReactionGT`. |
| `0x4164` | `ReactionLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ReactionLT`. |
| `0x4165` | `RealGlobalTimerExact(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::RealGlobalTimerExact`. |
| `0x4166` | `RealGlobalTimerExpired(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::RealGlobalTimerExpired`. |
| `0x4167` | `RealGlobalTimerNotExpired(S:Name*,S:Area*)` | `0` | Evaluates GemRB condition `GameScript::RealGlobalTimerNotExpired`. |
| `0x4168` | `ReceivedOrder(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ReceivedOrder`. a few values are named in order.ids |
| `0x4169` | `Reputation(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Reputation`. these also take an object parameter, but reputation is global but we do need to use it to be precise for LastTrigger purposes |
| `0x416A` | `ReputationGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ReputationGT`. |
| `0x416B` | `ReputationLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::ReputationLT`. |
| `0x416C` | `Reset(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::Reset`. unused, but perhaps wrong; for us Sender and target will always match target could be the trap triggerer, but then we need to change what we emit |
| `0x416D` | `said()` | `0` | Evaluates GemRB condition `GameScript::False`. |
| `0x416E` | `School(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::School`. |
| `0x416F` | `SecretDoorDetected(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SecretDoorDetected`. |
| `0x401C` | `See(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::See`. eg. See(Protagonist, 0) and See(LastAttackerOf(Myself), 0) would ignore it, but See([PC], 0), See(NearestEnemyOf(Myself), 0) and probably See("you",0) wouldn't. As a practical example: Targos dock's Reig will See() the pc on approach even if the pc invisible or sanctuaried. He has MC_SEENPARTY, but can do it without that too; has no effects or special stats |
| `0x4170` | `Sequence(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Sequence`. HoW applies sequence on area animations |
| `0x4171` | `SetLastMarkedObject(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::SetLastMarkedObject`. |
| `0x4172` | `setmarkedspell(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SetMarkedSpell_Trigger`. This trigger seems to always return true for actors... Always manages to set spell to 0, otherwise it sets if there was nothing set earlier |
| `0x4173` | `SetSpellTarget(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::SetSpellTarget`. TODO: should there be any more failure modes? iwd2 only |
| `0x4174` | `Specifics(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Specifics`. |
| `0x4175` | `SpellCast(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SpellCast`. |
| `0x4176` | `SpellCastInnate(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SpellCastInnate`. |
| `0x4177` | `SpellCastOnMe(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SpellCastOnMe`. |
| `0x4178` | `SpellCastPriest(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SpellCastPriest`. |
| `0x4179` | `StateCheck(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::StateCheck`. |
| `0x417A` | `StealFailed()` | `0` | Evaluates GemRB condition `GameScript::StealFailed`. stealing from a store failed, owner triggered |
| `0x417B` | `StoreHasItem()` | `0` | Evaluates GemRB condition `GameScript::StoreHasItem`. gemrb extension |
| `0x417C` | `StoryModeOn()` | `0` | Evaluates GemRB condition `GameScript::StoryModeOn`. |
| `0x417D` | `StuffGlobalRandom(S:Name*,S:Area*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::StuffGlobalRandom`. I'm clueless about this trigger ... but it looks fine, pst dgaoha.d is the only user in the original this trigger always returns true |
| `0x417E` | `SubRace(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SubRace`. |
| `0x417F` | `Summoned(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::Summoned`. |
| `0x4180` | `SummoningLimit(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SummoningLimit`. |
| `0x4181` | `SummoningLimitGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SummoningLimitGT`. |
| `0x4182` | `SummoningLimitLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SummoningLimitLT`. |
| `0x4183` | `Switch(S:Str1*,S:Str2*)` | `0` | Evaluates GemRB condition `GameScript::Switch`. |
| `0x4184` | `systemvariable(S:Str1*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::SystemVariable_Trigger`. gemrb extension |
| `0x4185` | `TargetUnreachable()` | `0` | Evaluates GemRB condition `GameScript::TargetUnreachable`. |
| `0x4186` | `Team(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Team`. |
| `0x4187` | `Time(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::Time`. this trigger uses hours |
| `0x4188` | `TimeGT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TimeGT`. this trigger uses hours |
| `0x4189` | `TimeLT(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TimeLT`. this trigger uses hours |
| `0x418A` | `TimeOfDay(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TimeOfDay`. |
| `0x418B` | `TimerActive(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TimerActive`. |
| `0x418C` | `TimerExpired(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TimerExpired`. |
| `0x410F` | `TimeStopCounter(I:Number*)` | `0` | Evaluates GemRB condition `GameScript::TimeStopCounter`. Compares the number of ticks left of time stop to Number. |
| `0x4110` | `TimeStopCounterGT(I:Number*)` | `0` | Evaluates GemRB condition `GameScript::TimeStopCounterGT`. |
| `0x4111` | `TimeStopCounterLT(I:Number*)` | `0` | Evaluates GemRB condition `GameScript::TimeStopCounterLT`. |
| `0x4112` | `TimeStopObject(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::TimeStopObject`. Returns true if the the target sprite specified by Object is the caster of time stop |
| `0x418D` | `TookDamage()` | `0` | Evaluates GemRB condition `GameScript::TookDamage`. |
| `0x418E` | `TotalItemCnt(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCnt`. |
| `0x418F` | `TotalItemCntExclude(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCntExclude`. |
| `0x4190` | `TotalItemCntExcludeGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCntExcludeGT`. |
| `0x4191` | `TotalItemCntExcludeLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCntExcludeLT`. |
| `0x4192` | `TotalItemCntGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCntGT`. |
| `0x4193` | `TotalItemCntLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TotalItemCntLT`. |
| `0x4194` | `TrapTriggered()` | `0` | Evaluates GemRB condition `GameScript::TrapTriggered`. |
| `0x4195` | `trigger(I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TriggerTrigger`. |
| `0x4196` | `triggerclick()` | `0` | Evaluates GemRB condition `GameScript::Clicked`. |
| `0x4197` | `TriggerSetGlobal(S:Name*,S:Area*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::TriggerSetGlobal`. no what exactly this trigger would do, defined in iwd2, but never used i just assume it sets a global in the trigger block |
| `0x4023` | `True()` | `0` | Evaluates GemRB condition `GameScript::True`. |
| `0x4198` | `TurnedBy()` | `0` | Evaluates GemRB condition `GameScript::TurnedBy`. NT Returns true only if the active CRE was turned by the specified priest or paladin. |
| `0x4199` | `Unlocked()` | `0` | Evaluates GemRB condition `GameScript::Unlocked`. unlocked for doors/containers (using lastUnlocked) |
| `0x419A` | `UnselectableVariable(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::UnselectableVariable`. |
| `0x419B` | `UnselectableVariableGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::UnselectableVariableGT`. |
| `0x419C` | `UnselectableVariableLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::UnselectableVariableLT`. |
| `0x419D` | `Unusable()` | `0` | Evaluates GemRB condition `GameScript::Unusable`. |
| `0x40FF` | `UsedExit(S:ResRef*,O:Actor*)` | `0` | Evaluates GemRB condition `GameScript::UsedExit`. gemrb extension This is used for pst portals usage: UsedExit(Protagonist, "sigil") where sigil.2da contains all the exits that should trigger the teleport |
| `0x419E` | `Vacant()` | `0` | Evaluates GemRB condition `GameScript::Vacant`. supposedly returns true only if the area is about to be unloaded because no player characters were present in the last script round |
| `0x419F` | `WalkedToTrigger()` | `0` | Evaluates GemRB condition `GameScript::WalkedToTrigger`. |
| `0x41A0` | `WasInDialog()` | `0` | Evaluates GemRB condition `GameScript::WasInDialog`. |
| `0x41A1` | `WeaponCanDamage(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::WeaponCanDamage`. 0x40F2 WeaponCanDamage(O:Object*,I:Hand*HAND) Can the weapon equipped in the hand defined by the 2nd parameter (hand.ids) cause non-zero damage to the target? TODO: ee, see WeaponEffectiveVs and figure out what matches what |
| `0x41A2` | `WeaponEffectiveVs(O:Object*)` | `0` | Evaluates GemRB condition `GameScript::WeaponEffectiveVs`. 0x40EC WeaponEffectiveVs(O:Object*,I:Hand*HAND) Can the weapon equipped in the hand defined by the 2nd parameter (from hand.ids) hit the target object? TODO: ee, test the details. Is it about just hitting, does stoneskin/pfmw/mirror image... matter? look at where we return HCStrings::WeaponIneffective and refactor, so we can inspect it at will |
| `0x41A3` | `Xor(S:Str1*,I:Value1*)` | `TF_MERGESTRINGS` | Evaluates GemRB condition `GameScript::Xor`. Merges Area + Name strings (`TF_MERGESTRINGS`). would this function also alter the variable? |
| `0x41A4` | `XP(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::XP`. |
| `0x41A5` | `XPGT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::XPGT`. |
| `0x41A6` | `XPLT(O:Object*,I:Value1*)` | `0` | Evaluates GemRB condition `GameScript::XPLT`. |

---

## 4. Object Specifiers (139 Entries)

| ID | Object Specifier | Target Behavior |
|---:|---|---|
| `2` | `BestAC` | Targets matching `BestAC` object specifier. |
| `3` | `EighthFarthestEnemyOf` | Targets matching `EighthFarthestEnemyOf` object specifier. |
| `4` | `EighthNearest` | Targets matching `EighthNearest` object specifier. |
| `5` | `EighthNearestAllyOf` | Targets matching `EighthNearestAllyOf` object specifier. |
| `6` | `EighthNearestDoor` | Targets matching `EighthNearestDoor` object specifier. |
| `7` | `EighthNearestEnemyOf` | Targets matching `EighthNearestEnemyOf` object specifier. |
| `10` | `EighthNearestEnemyOf` | Targets matching `EighthNearestEnemyOf` object specifier. |
| `8` | `EighthNearestEnemyOfType` | Targets matching `EighthNearestEnemyOfType` object specifier. |
| `9` | `EighthNearestEnemyOfType` | Targets matching `EighthNearestEnemyOfType` object specifier. |
| `11` | `EighthNearestEnemyOfType` | Targets matching `EighthNearestEnemyOfType` object specifier. |
| `12` | `EighthNearestEnemyOfType` | Targets matching `EighthNearestEnemyOfType` object specifier. |
| `13` | `Familiar` | Targets matching `Familiar` object specifier. |
| `14` | `FamiliarSummoner` | Targets matching `FamiliarSummoner` object specifier. |
| `15` | `Farthest` | Targets matching `Farthest` object specifier. |
| `16` | `FarthestEnemyOf` | Targets matching `FarthestEnemyOf` object specifier. |
| `17` | `FifthFarthestEnemyOf` | Targets matching `FifthFarthestEnemyOf` object specifier. |
| `18` | `FifthNearest` | Targets matching `FifthNearest` object specifier. |
| `19` | `FifthNearestAllyOf` | Targets matching `FifthNearestAllyOf` object specifier. |
| `20` | `FifthNearestDoor` | Targets matching `FifthNearestDoor` object specifier. |
| `22` | `FifthNearestEnemyOf` | Targets matching `FifthNearestEnemyOf` object specifier. |
| `23` | `FifthNearestEnemyOfType` | Targets matching `FifthNearestEnemyOfType` object specifier. |
| `24` | `FifthNearestEnemyOfType` | Targets matching `FifthNearestEnemyOfType` object specifier. |
| `25` | `FourthFarthestEnemyOf` | Targets matching `FourthFarthestEnemyOf` object specifier. |
| `26` | `FourthNearest` | Targets matching `FourthNearest` object specifier. |
| `27` | `FourthNearestAllyOf` | Targets matching `FourthNearestAllyOf` object specifier. |
| `28` | `FourthNearestDoor` | Targets matching `FourthNearestDoor` object specifier. |
| `29` | `FourthNearestEnemyOf` | Targets matching `FourthNearestEnemyOf` object specifier. |
| `30` | `FourthNearestEnemyOfType` | Targets matching `FourthNearestEnemyOfType` object specifier. |
| `31` | `FourthNearestEnemyOfType` | Targets matching `FourthNearestEnemyOfType` object specifier. |
| `32` | `Gabber` | Targets matching `Gabber` object specifier. |
| `33` | `GroupOf` | Targets matching `GroupOf` object specifier. |
| `34` | `LastAttackerOf` | Targets matching `LastAttackerOf` object specifier. |
| `35` | `LastCommandedBy` | Targets matching `LastCommandedBy` object specifier. |
| `36` | `LastHeardBy` | Targets matching `LastHeardBy` object specifier. |
| `37` | `LastHelp` | Targets matching `LastHelp` object specifier. |
| `38` | `LastHitter` | Targets matching `LastHitter` object specifier. |
| `39` | `LastKilled` | Targets matching `LastKilled` object specifier. |
| `40` | `LastMarkedObject` | Targets matching `LastMarkedObject` object specifier. |
| `48` | `LastMarkedObject` | Targets matching `LastMarkedObject` object specifier. |
| `41` | `LastSeenBy` | Targets matching `LastSeenBy` object specifier. |
| `42` | `LastSummonerOf` | Targets matching `LastSummonerOf` object specifier. |
| `43` | `LastTalkedToBy` | Targets matching `LastTalkedToBy` object specifier. |
| `44` | `LastTargetedBy` | Targets matching `LastTargetedBy` object specifier. |
| `45` | `LastTrigger` | Targets matching `LastTrigger` object specifier. |
| `46` | `LeaderOf` | Targets matching `LeaderOf` object specifier. |
| `47` | `LeastDamagedOf` | Targets matching `LeastDamagedOf` object specifier. |
| `49` | `MostDamagedOf` | Targets matching `MostDamagedOf` object specifier. |
| `1` | `Myself` | Targets matching `Myself` object specifier. |
| `50` | `MyTarget` | Targets matching `MyTarget` object specifier. |
| `51` | `Nearest` | Targets matching `Nearest` object specifier. |
| `52` | `NearestAllyOf` | Targets matching `NearestAllyOf` object specifier. |
| `53` | `NearestDoor` | Targets matching `NearestDoor` object specifier. |
| `54` | `NearestEnemyOf` | Targets matching `NearestEnemyOf` object specifier. |
| `55` | `NearestEnemyOfType` | Targets matching `NearestEnemyOfType` object specifier. |
| `56` | `NearestEnemySummoned` | Targets matching `NearestEnemySummoned` object specifier. |
| `57` | `NearestMyGroupOfType` | Targets matching `NearestMyGroupOfType` object specifier. |
| `58` | `NearestPC` | Targets matching `NearestPC` object specifier. |
| `59` | `NinthFarthestEnemyOf` | Targets matching `NinthFarthestEnemyOf` object specifier. |
| `60` | `NinthNearest` | Targets matching `NinthNearest` object specifier. |
| `61` | `NinthNearestAllyOf` | Targets matching `NinthNearestAllyOf` object specifier. |
| `62` | `NinthNearestDoor` | Targets matching `NinthNearestDoor` object specifier. |
| `63` | `NinthNearestEnemyOf` | Targets matching `NinthNearestEnemyOf` object specifier. |
| `64` | `NinthNearestEnemyOfType` | Targets matching `NinthNearestEnemyOfType` object specifier. |
| `65` | `NinthNearestMyGroupOfType` | Targets matching `NinthNearestMyGroupOfType` object specifier. |
| `66` | `Nothing` | Targets matching `Nothing` object specifier. |
| `67` | `PartySlot1` | Targets matching `PartySlot1` object specifier. |
| `76` | `PartySlot10` | Targets matching `PartySlot10` object specifier. |
| `68` | `PartySlot2` | Targets matching `PartySlot2` object specifier. |
| `69` | `PartySlot3` | Targets matching `PartySlot3` object specifier. |
| `70` | `PartySlot4` | Targets matching `PartySlot4` object specifier. |
| `71` | `PartySlot5` | Targets matching `PartySlot5` object specifier. |
| `72` | `PartySlot6` | Targets matching `PartySlot6` object specifier. |
| `73` | `PartySlot7` | Targets matching `PartySlot7` object specifier. |
| `74` | `PartySlot8` | Targets matching `PartySlot8` object specifier. |
| `75` | `PartySlot9` | Targets matching `PartySlot9` object specifier. |
| `21` | `Player1` | Targets matching `Player1` object specifier. |
| `94` | `Player10` | Targets matching `Player10` object specifier. |
| `95` | `Player10Fill` | Targets matching `Player10Fill` object specifier. |
| `77` | `Player1Fill` | Targets matching `Player1Fill` object specifier. |
| `78` | `Player2` | Targets matching `Player2` object specifier. |
| `79` | `Player2Fill` | Targets matching `Player2Fill` object specifier. |
| `80` | `Player3` | Targets matching `Player3` object specifier. |
| `81` | `Player3Fill` | Targets matching `Player3Fill` object specifier. |
| `82` | `Player4` | Targets matching `Player4` object specifier. |
| `83` | `Player4Fill` | Targets matching `Player4Fill` object specifier. |
| `84` | `Player5` | Targets matching `Player5` object specifier. |
| `85` | `Player5Fill` | Targets matching `Player5Fill` object specifier. |
| `86` | `Player6` | Targets matching `Player6` object specifier. |
| `87` | `Player6Fill` | Targets matching `Player6Fill` object specifier. |
| `88` | `Player7` | Targets matching `Player7` object specifier. |
| `89` | `Player7Fill` | Targets matching `Player7Fill` object specifier. |
| `90` | `Player8` | Targets matching `Player8` object specifier. |
| `91` | `Player8Fill` | Targets matching `Player8Fill` object specifier. |
| `92` | `Player9` | Targets matching `Player9` object specifier. |
| `93` | `Player9Fill` | Targets matching `Player9Fill` object specifier. |
| `98` | `Protagonist` | Targets matching `Protagonist` object specifier. |
| `96` | `ProtectedBy` | Targets matching `ProtectedBy` object specifier. |
| `97` | `ProtectorOf` | Targets matching `ProtectorOf` object specifier. |
| `99` | `SecondFarthestEnemyOf` | Targets matching `SecondFarthestEnemyOf` object specifier. |
| `100` | `SecondNearest` | Targets matching `SecondNearest` object specifier. |
| `101` | `SecondNearestAllyOf` | Targets matching `SecondNearestAllyOf` object specifier. |
| `102` | `SecondNearestDoor` | Targets matching `SecondNearestDoor` object specifier. |
| `103` | `SecondNearestEnemyOf` | Targets matching `SecondNearestEnemyOf` object specifier. |
| `104` | `SecondNearestEnemyOfType` | Targets matching `SecondNearestEnemyOfType` object specifier. |
| `105` | `SecondNearestMyGroupOfType` | Targets matching `SecondNearestMyGroupOfType` object specifier. |
| `106` | `SelectedCharacter` | Targets matching `SelectedCharacter` object specifier. |
| `107` | `SeventhFarthestEnemyOf` | Targets matching `SeventhFarthestEnemyOf` object specifier. |
| `108` | `SeventhNearest` | Targets matching `SeventhNearest` object specifier. |
| `109` | `SeventhNearestAllyOf` | Targets matching `SeventhNearestAllyOf` object specifier. |
| `110` | `SeventhNearestDoor` | Targets matching `SeventhNearestDoor` object specifier. |
| `111` | `SeventhNearestEnemyOf` | Targets matching `SeventhNearestEnemyOf` object specifier. |
| `112` | `SeventhNearestEnemyOfType` | Targets matching `SeventhNearestEnemyOfType` object specifier. |
| `113` | `SeventhNearestMyGroupOfType` | Targets matching `SeventhNearestMyGroupOfType` object specifier. |
| `114` | `SixthFarthestEnemyOf` | Targets matching `SixthFarthestEnemyOf` object specifier. |
| `115` | `SixthNearest` | Targets matching `SixthNearest` object specifier. |
| `116` | `SixthNearestAllyOf` | Targets matching `SixthNearestAllyOf` object specifier. |
| `117` | `SixthNearestDoor` | Targets matching `SixthNearestDoor` object specifier. |
| `118` | `SixthNearestEnemyOf` | Targets matching `SixthNearestEnemyOf` object specifier. |
| `119` | `SixthNearestEnemyOfType` | Targets matching `SixthNearestEnemyOfType` object specifier. |
| `120` | `SixthNearestMyGroupOfType` | Targets matching `SixthNearestMyGroupOfType` object specifier. |
| `121` | `SpellTarget` | Targets matching `SpellTarget` object specifier. |
| `122` | `StrongestOf` | Targets matching `StrongestOf` object specifier. |
| `123` | `StrongestOfMale` | Targets matching `StrongestOfMale` object specifier. |
| `124` | `TenthFarthestEnemyOf` | Targets matching `TenthFarthestEnemyOf` object specifier. |
| `125` | `TenthNearest` | Targets matching `TenthNearest` object specifier. |
| `126` | `TenthNearestAllyOf` | Targets matching `TenthNearestAllyOf` object specifier. |
| `127` | `TenthNearestDoor` | Targets matching `TenthNearestDoor` object specifier. |
| `128` | `TenthNearestEnemyOf` | Targets matching `TenthNearestEnemyOf` object specifier. |
| `129` | `TenthNearestEnemyOfType` | Targets matching `TenthNearestEnemyOfType` object specifier. |
| `130` | `TenthNearestMyGroupOfType` | Targets matching `TenthNearestMyGroupOfType` object specifier. |
| `131` | `ThirdFarthestEnemyOf` | Targets matching `ThirdFarthestEnemyOf` object specifier. |
| `132` | `ThirdNearest` | Targets matching `ThirdNearest` object specifier. |
| `133` | `ThirdNearestAllyOf` | Targets matching `ThirdNearestAllyOf` object specifier. |
| `134` | `ThirdNearestDoor` | Targets matching `ThirdNearestDoor` object specifier. |
| `135` | `ThirdNearestEnemyOf` | Targets matching `ThirdNearestEnemyOf` object specifier. |
| `136` | `ThirdNearestEnemyOfType` | Targets matching `ThirdNearestEnemyOfType` object specifier. |
| `137` | `ThirdNearestMyGroupOfType` | Targets matching `ThirdNearestMyGroupOfType` object specifier. |
| `138` | `WeakestOf` | Targets matching `WeakestOf` object specifier. |
| `139` | `WorstAC` | Targets matching `WorstAC` object specifier. |

---

## 5. Effect Opcodes (`effects.ids`, 354 Opcodes)

| Opcode | Symbolic Name |
|---:|---|
| `0x0` | `ACVsDamageTypeModifier` |
| `0x1` | `AttacksPerRoundModifier` |
| `0x2` | `Cure:Sleep` |
| `0x3` | `State:Berserk` |
| `0x4` | `Cure:Berserk` |
| `0x5` | `State:Charmed` |
| `0x6` | `CharismaModifier` |
| `0x7` | `Color:SetPalette` |
| `0x8` | `Color:SetRGB` |
| `0x9` | `Color:PulseRGB` |
| `0xa` | `ConstitutionModifier` |
| `0xb` | `Cure:Poison` |
| `0xc` | `Damage` |
| `0xd` | `Death` |
| `0xe` | `Cure:Defrost` |
| `0xf` | `DexterityModifier` |
| `0x10` | `State:Hasted` |
| `0x11` | `CurrentHPModifier` |
| `0x12` | `MaximumHPModifier` |
| `0x13` | `IntelligenceModifier` |
| `0x14` | `State:Invisible` |
| `0x15` | `LoreModifier` |
| `0x16` | `LuckModifier` |
| `0x17` | `MoraleModifier` |
| `0x18` | `State:Panic` |
| `0x19` | `State:Poisoned` |
| `0x1a` | `RemoveCurse` |
| `0x1b` | `AcidResistanceModifier` |
| `0x1c` | `ColdResistanceModifier` |
| `0x1d` | `ElectricityResistanceModifier` |
| `0x1e` | `FireResistanceModifier` |
| `0x1f` | `MagicDamageResistanceModifier` |
| `0x20` | `Cure:Death` |
| `0x21` | `SaveVsDeathModifier` |
| `0x22` | `SaveVsWandsModifier` |
| `0x23` | `SaveVsPolyModifier` |
| `0x24` | `SaveVsBreathModifier` |
| `0x25` | `SaveVsSpellsModifier` |
| `0x26` | `State:Silenced` |
| `0x27` | `State:Helpless` |
| `0x28` | `State:Slowed` |
| `0x29` | `Sparkle` |
| `0x2a` | `WizardSpellSlotsModifier` |
| `0x2b` | `Cure:Petrification` |
| `0x2c` | `StrengthModifier` |
| `0x2d` | `State:Stun` |
| `0x2e` | `Cure:Stun` |
| `0x2f` | `Cure:Invisible` |
| `0x30` | `Cure:Silence` |
| `0x31` | `WisdomModifier` |
| `0x32` | `Color:BriefRGB` |
| `0x33` | `Color:DarkenRGB` |
| `0x34` | `Color:GlowRGB` |
| `0x35` | `AnimationIDModifier` |
| `0x36` | `ToHitModifier` |
| `0x37` | `KillCreatureType` |
| `0x38` | `Alignment:Invert` |
| `0x39` | `Alignment:Change` |
| `0x3a` | `DispelEffects` |
| `0x3b` | `StealthModifier` |
| `0x3c` | `MiscastMagicModifier` |
| `0x3d` | `AlchemyModifier` |
| `0x3e` | `PriestSpellSlotsModifier` |
| `0x3f` | `State:Infravision` |
| `0x40` | `Cure:Infravision` |
| `0x41` | `State:Blur` |
| `0x42` | `TransparencyModifier` |
| `0x43` | `SummonCreature` |
| `0x44` | `UnsummonCreature` |
| `0x45` | `State:NonDetection` |
| `0x46` | `Cure:NonDetection` |
| `0x47` | `SexModifier` |
| `0x48` | `AIIdentifierModifier` |
| `0x49` | `DamageBonusModifier` |
| `0x4a` | `State:Blind` |
| `0x4b` | `Cure:Blind` |
| `0x4c` | `State:Feeblemind` |
| `0x4d` | `Cure:Feeblemind` |
| `0x4e` | `State:Diseased` |
| `0x4f` | `Cure:Disease` |
| `0x50` | `State:Deafness` |
| `0x51` | `Cure:Deafness` |
| `0x52` | `SetAIScript` |
| `0x53` | `Protection:Projectile` |
| `0x54` | `MagicalFireResistanceModifier` |
| `0x55` | `MagicalColdResistanceModifier` |
| `0x56` | `SlashingResistanceModifier` |
| `0x57` | `CrushingResistanceModifier` |
| `0x58` | `PiercingResistanceModifier` |
| `0x59` | `MissilesResistanceModifier` |
| `0x5a` | `OpenLocksModifier` |
| `0x5b` | `FindTrapsModifier` |
| `0x5c` | `PickPocketsModifier` |
| `0x5d` | `FatigueModifier` |
| `0x5e` | `IntoxicationModifier` |
| `0x5f` | `TrackingModifier` |
| `0x60` | `LevelModifier` |
| `0x61` | `StrengthBonusModifier` |
| `0x62` | `State:Regenerating` |
| `0x63` | `SpellDurationModifier` |
| `0x64` | `Protection:Creature` |
| `0x65` | `Protection:Opcode` |
| `0x66` | `Protection:SpellLevel` |
| `0x67` | `ChangeName` |
| `0x68` | `ExperienceModifier` |
| `0x69` | `GoldModifier` |
| `0x6a` | `MoraleBreakModifier` |
| `0x6b` | `PortraitChange` |
| `0x6c` | `ReputationModifier` |
| `0x6d` | `State:HoldNoIcon` |
| `0x6e` | `RetreatFrom2` |
| `0x6f` | `Item:CreateMagic` |
| `0x70` | `Item:Remove` |
| `0x71` | `Item:Equip` |
| `0x72` | `Dither` |
| `0x73` | `DetectAlignment` |
| `0x74` | `Cure:Invisible2` |
| `0x75` | `Reveal:Area` |
| `0x76` | `Reveal:Creatures` |
| `0x77` | `MirrorImage` |
| `0x78` | `Protection:Weapons` |
| `0x79` | `VisualAnimationEffect` |
| `0x7a` | `Item:CreateInventory` |
| `0x7b` | `Item:RemoveInventory` |
| `0x7c` | `DimensionDoor` |
| `0x7d` | `Unlock` |
| `0x7e` | `MovementRateModifier` |
| `0x7f` | `MonsterSummoning` |
| `0x80` | `State:Confused` |
| `0x81` | `AidNonCumulative` |
| `0x82` | `BlessNonCumulative` |
| `0x83` | `ChantNonCumulative` |
| `0x84` | `HolyNonCumulative` |
| `0x85` | `LuckNonCumulative` |
| `0x86` | `State:Petrification` |
| `0x87` | `Polymorph` |
| `0x88` | `ForceVisible` |
| `0x89` | `ChantBadNonCumulative` |
| `0x8a` | `AnimationStateChange` |
| `0x8b` | `DisplayString` |
| `0x8c` | `CastingGlow` |
| `0x8d` | `VisualSpellHit` |
| `0x8e` | `Icon:Display` |
| `0x8f` | `Item:CreateInSlot` |
| `0x90` | `DisableButton` |
| `0x91` | `DisableCasting` |
| `0x92` | `Spell:Cast` |
| `0x93` | `Spell:Learn` |
| `0x94` | `Spell:CastPoint` |
| `0x95` | `Identify` |
| `0x96` | `FindTraps` |
| `0x97` | `ReplaceCreature` |
| `0x98` | `PlayMovie` |
| `0x99` | `Overlay:Sanctuary` |
| `0x9a` | `Overlay:Entangle` |
| `0x9b` | `Overlay:MinorGlobe` |
| `0x9c` | `Overlay:ShieldGlobe` |
| `0x9d` | `Overlay:Web` |
| `0x9e` | `Overlay:Grease` |
| `0x9f` | `MirrorImageModifier` |
| `0xa0` | `Cure:Sanctuary` |
| `0xa1` | `Cure:Panic` |
| `0xa2` | `Cure:Hold` |
| `0xa3` | `FreeAction` |
| `0xa4` | `Cure:Intoxication` |
| `0xa5` | `PauseTarget` |
| `0xa6` | `MagicResistanceModifier` |
| `0xa7` | `MissileHitModifier` |
| `0xa8` | `RemoveCreature` |
| `0xa9` | `Icon:Disable` |
| `0xaa` | `DamageAnimation` |
| `0xab` | `Spell:Add` |
| `0xac` | `Spell:Remove` |
| `0xad` | `PoisonResistanceModifier` |
| `0xae` | `PlaySound` |
| `0xaf` | `State:Hold` |
| `0xb0` | `MovementRateModifier2` |
| `0xb1` | `ApplyEffect` |
| `0xb2` | `ToHitVsCreature` |
| `0xb3` | `DamageVsCreature` |
| `0xb4` | `CantUseItem` |
| `0xb5` | `CantUseItemType` |
| `0xb6` | `ApplyEffectItem` |
| `0xb7` | `ApplyEffectItemType` |
| `0xb8` | `DontJumpModifier` |
| `0xb9` | `State:Hold2` |
| `0xba` | `MoveToArea` |
| `0xbb` | `Variable:StoreLocalVariable` |
| `0xbc` | `AuraCleansingModifier` |
| `0xbd` | `CastingSpeedModifier` |
| `0xbe` | `AttackSpeedModifier` |
| `0xbf` | `CastingLevelModifier` |
| `0xc0` | `FindFamiliar` |
| `0xc1` | `InvisibleDetection` |
| `0xc2` | `IgnoreDialogPause` |
| `0xc3` | `FamiliarBond` |
| `0xc4` | `FamiliarMarker` |
| `0xc5` | `Bounce:Projectile` |
| `0xc6` | `Bounce:Opcode` |
| `0xc7` | `Bounce:SpellLevel` |
| `0xc8` | `Bounce:SpellLevelDec` |
| `0xc9` | `Protection:SpellLevelDec` |
| `0xca` | `Bounce:School` |
| `0xcb` | `Bounce:SecondaryType` |
| `0xcc` | `Protection:School` |
| `0xcd` | `Protection:SecondaryType` |
| `0xce` | `Protection:Spell` |
| `0xcf` | `Bounce:Spell` |
| `0xd0` | `MinimumHPModifier` |
| `0xd1` | `PowerWordKill` |
| `0xd2` | `PowerWordStun` |
| `0xd3` | `State:Imprisonment` |
| `0xd4` | `Cure:Imprisonment` |
| `0xd5` | `Maze` |
| `0xd6` | `CastFromList` |
| `0xd7` | `PlayVisualEffect` |
| `0xd8` | `LevelDrainModifier` |
| `0xd9` | `PowerWordSleep` |
| `0xda` | `StoneskinModifier` |
| `0xdb` | `ACVsCreatureType` |
| `0xdc` | `DispelSchool` |
| `0xdd` | `DispelSecondaryType` |
| `0xde` | `RandomTeleport` |
| `0xdf` | `Protection:SchoolDec` |
| `0xe0` | `Cure:LevelDrain` |
| `0xe1` | `Reveal:Magic` |
| `0xe2` | `Protection:SecondaryTypeDec` |
| `0xe3` | `Bounce:SchoolDec` |
| `0xe4` | `Bounce:SecondaryTypeDec` |
| `0xe5` | `DispelSchoolOne` |
| `0xe6` | `DispelSecondaryTypeOne` |
| `0xe7` | `TimeStop` |
| `0xe8` | `CastSpellOnCondition` |
| `0xe9` | `Proficiency` |
| `0xea` | `CreateContingency` |
| `0xeb` | `WingBuffet` |
| `0xec` | `ProjectImage` |
| `0xed` | `PuppetMarker` |
| `0xee` | `Disintegrate` |
| `0xef` | `Farsee` |
| `0xf0` | `Icon:Remove` |
| `0xf1` | `ControlCreature` |
| `0xf2` | `Cure:Confusion` |
| `0xf3` | `DrainItems` |
| `0xf4` | `DrainSpells` |
| `0xf5` | `CheckForBerserkModifier` |
| `0xf6` | `BerserkStage1Modifier` |
| `0xf7` | `BerserkStage2Modifier` |
| `0xf8` | `SetMeleeEffect` |
| `0xf9` | `SetRangedEffect` |
| `0xfa` | `DamageLuckModifier` |
| `0xfb` | `ChangeBardSong` |
| `0xfc` | `SetTrap` |
| `0xfd` | `SetMapNote` |
| `0xfe` | `RemoveMapNote` |
| `0xff` | `Item:CreateDays` |
| `0x100` | `Sequencer:Store` |
| `0x101` | `Sequencer:Create` |
| `0x102` | `Sequencer:Activate` |
| `0x103` | `SpellTrap` |
| `0x104` | `*Crash*` |
| `0x105` | `RestoreSpells` |
| `0x106` | `VisualRangeModifier` |
| `0x107` | `BackstabModifier` |
| `0x108` | `DropWeapon` |
| `0x109` | `ModifyGlobalVariable` |
| `0x10a` | `RemoveImmunity` |
| `0x10b` | `Protection:String` |
| `0x10c` | `ExploreModifier` |
| `0x10d` | `ScreenShake` |
| `0x10e` | `Cure:CasterHold` |
| `0x10f` | `SummonDisable` |
| `0x110` | `ApplyEffectRepeat` |
| `0x111` | `RemoveProjectile` |
| `0x112` | `TeleportToTarget` |
| `0x113` | `HideInShadowsModifier` |
| `0x114` | `DetectIllusionsModifier` |
| `0x115` | `SetTrapsModifier` |
| `0x116` | `ToHitBonusModifier` |
| `0x117` | `RenableButton` |
| `0x118` | `ForceSurgeModifier` |
| `0x119` | `WildSurgeModifier` |
| `0x11a` | `ScriptingState` |
| `0x11b` | `ApplyEffectCurse` |
| `0x11c` | `MeleeHitModifier` |
| `0x11d` | `MeleeDamageModifier` |
| `0x11e` | `MissileDamageModifier` |
| `0x11f` | `NoCircleState` |
| `0x120` | `FistHitModifier` |
| `0x121` | `FistDamageModifier` |
| `0x122` | `TitleModifier` |
| `0x123` | `DisableOverlay` |
| `0x124` | `Protection:Backstab` |
| `0x125` | `OffscreenAIModifier` |
| `0x126` | `ExistanceDelayModifier` |
| `0x127` | `DisableChunk` |
| `0x128` | `Protection:Animation` |
| `0x129` | `Protection:Turn` |
| `0x12a` | `CutScene2` |
| `0x12b` | `ChaosShieldModifier` |
| `0x12c` | `NPCBump` |
| `0x12d` | `CriticalHitModifier` |
| `0x12e` | `CanUseAnyItem` |
| `0x12f` | `AlwaysBackstab` |
| `0x130` | `MassRaiseDead` |
| `0x131` | `OffhandHitModifier` |
| `0x132` | `RightHitModifier` |
| `0x133` | `Reveal:Tracks` |
| `0x134` | `Protection:Tracking` |
| `0x135` | `ModifyLocalVariable` |
| `0x136` | `TimelessState` |
| `0x137` | `GenerateWish` |
| `0x138` | `*Crash*` |
| `0x139` | `HLA` |
| `0x13a` | `StoneSkin2Modifier` |
| `0x13b` | `AvatarRemovalModifier` |
| `0x13c` | `MagicalRest` |
| `0x13d` | `State:Haste2` |
| `0x13e` | `Stat:SetStat` |
| `0x13f` | `Usability:ItemUsability` |
| `0x140` | `ChangeWeather` |
| `0x141` | `RemoveEffectsByResource` |
| `0x143` | `TurnLevelModifier` |
| `0x144` | `Protection:Spell3` |
| `0x145` | `SaveBonus` |
| `0x146` | `ApplyEffectsList` |
| `0x147` | `IWDVisualSpellHit` |
| `0x148` | `State:Set` |
| `0x149` | `SlowPoison` |
| `0x14a` | `FloatText` |
| `0x14b` | `IWDEEMonsterSummoning` |
| `0x14C` | `DamageBonusModifier2` |
| `0x14d` | `StaticCharge` |
| `0x14e` | `TurnUndead` |
| `0x14f` | `SevenEyes` |
| `0x150` | `DisplayEyesOverlay` |
| `0x151` | `RemoveEffect` |
| `0x152` | `DisableRest` |
| `0x153` | `AlterAnimation` |
| `0x154` | `ChangeBackstab` |
| `0x155` | `ChangeCritical` |
| `0x156` | `AnimationOverrideData` |
| `0x157` | `SwapHP` |
| `0x158` | `EnchantmentVsCreatureType` |
| `0x159` | `EnchantmentBonus` |
| `0x15A` | `SaveVsSchoolModifier` |
| `0x15B` | `Protection:Spell2` |
| `0x168` | `IgnoreReputationBreakingPoint` |
| `0x169` | `CastSpellOnCriticalMiss` |
| `0x16A` | `CriticalMissModifier` |
| `0x16b` | `ModalStateCheck` |
| `0x16D` | `MakeUnselectable` |
| `0x16E` | `Spell:ApplySpellOnMove` |
| `0x16F` | `MinimumBaseStats` |

---

## 6. Complete GemRB Python GUIScript API Reference (280 Functions & Methods)

### `GemRB.GetGameString`

===== GetGameString =====

**Prototype:** GemRB.GetGameString (Index)

**Description:** Returns a system variable of string type referenced by Index.

**Parameters:** Index
  * 0 - returns the loading picture's name (MOS resref)
  * 1 - returns the current area's name (ARE resref)
  * 2 - returns the table name for the text screen (2DA resref)

**Return value:** string - the referenced system variable

**See also:** [GetSystemVariable](GetSystemVariable.md), [GetToken](GetToken.md)

### `GemRB.LoadGame`

===== LoadGame =====

**Prototype:** GemRB.LoadGame (index[, version])

**Description:**
Loads a saved game. This must be done before party creation. 
You must set the variable called PlayMode before loading a game (see SetVar). 
The game won't be loaded before the current GUIScript function returns!

**Parameters:**
  * index - the saved game's index, -1 means new game.
  * version - optional version to override some buggy default savegame versions
  * PlayMode (variable) - 0 (single player), 1 (tutorial), 2 (multi player)

**Return value:** N/A

**Examples:**

    GemRB.SetVar ('PlayMode', 0)
    GemRB.LoadGame (-1, 22)

**See also:** [EnterGame](EnterGame.md), [CreatePlayer](CreatePlayer.md), [SetVar](SetVar.md), [SaveGame](SaveGame.md)

### `GemRB.EnterGame`

===== EnterGame =====

**Prototype:** GemRB.EnterGame ()

**Description:** Starts new game and enters it. 
It destroys all existing windows, and creates a GameControl window as the 0th 
window (the GameControl object will be the games 0th control). 
You should already have loaded a game using LoadGame(), otherwise the engine 
may terminate. The game won't be entered until the execution of the current 
script ends, but a LoadGame() may precede EnterGame() in the same function
(SetNextScript too).

**Parameters:** N/A

**Return value:** N/A

**See also:** [QuitGame](QuitGame.md), [LoadGame](LoadGame.md), [SetNextScript](SetNextScript.md)

### `GemRB.QuitGame`

===== QuitGame =====

**Prototype:** GemRB.QuitGame ()

**Description:** Ends the current game session. 
To go back to the main screen, you must call SetNextScript. 
Automatically unloads all existing windows and resets the window variables
used by HideGUI().

**Parameters:** N/A

**Return value:** N/A

**See also:** [EnterGame](EnterGame.md), [Quit](Quit.md), [SetNextScript](SetNextScript.md), [HideGUI](HideGUI.md)

### `TextArea.SetChapterText`

===== TextArea_SetChapterText =====

**Prototype:** GemRB.SetChapterText (Win, Ctrl, Text)

**Metaclass Prototype:** SetChapterText (Text)

**Description:**
Sets up a TextArea for scrolling the chapter text from below the TextArea 
to beyond the top.

**Parameters:** 
  * Win - window id
  * Ctrl - textarea id
  * Text - The text to set in the TA

**Examples:**

    TextArea = ChapterWindow.GetControl (5)
    TextArea.SetChapterText (text)

**Return value:** N/A

**See also:**

### `GemRB.GetString`

===== GetString =====

**Prototype:** GemRB.GetString (Strref[, Flags])

**Description:** Returns string for given strref. Usually, you don't need to 
resolve a string before use, as you can use SetText with a strref parameter. 
This command lets you alter the string. For example, if you want to add a 
level value without a token, you'll need this.

**Parameters:** 
  * Strref - a string reference from the dialog.tlk table
  * Flags - a bitfield:
    * 1   - display strrefs on
    * 2   - play attached sound
    * 4   - speech (stop previous sound)
    * 256 - strref off (overrides cfg)

**Return value:** A string with resolved tokens.
**Examples:**

     Level = GemRB.GetPlayerStat (pc, IE_LEVEL) # 1 at character generation
     Label.SetText (GemRB.GetString(12137) + str(Level)) 

The above example will display 'Level: 1' in the addressed label.

**See also:** [Control_SetText](Control_SetText.md)

### `GemRB.EndCutSceneMode`

===== EndCutSceneMode =====

**Prototype:** GemRB.EndCutSceneMode ()

**Description:** Exits the CutScene Mode. It is similar to the gamescript 
command of the same name. It gives back the cursor and shows the game GUI 
windows hidden by the CutSceneMode() gamescript action. 
This is mainly a debugging command.

**Parameters:** N/A

**Return value:** N/A

### `GemRB.LoadWindow`

===== LoadWindow =====

**Prototype:** GemRB.LoadWindow (WindowID, windowPack[, position])

**Description:** Returns a Window. You must call LoadWindowPack before using 
this command. The window won't be displayed. If LoadWindowPack() set nonzero 
natural screen size with Width and Height parameters, the loaded window is 
then moved by (screen size - winpack size) / 2

**Parameters:**
  * a window ID, see the .chu file specification
  * windowPack: which window pack (.chu) to take the window from
  * position: where to place it on screen (defaults to WINDOW_CENTER, see GUIDefines.py)

**Return value:** GWindow

**See also:** [LoadWindowPack](LoadWindowPack.md), [Window_GetControl](Window_GetControl.md), [Window_ShowModal](Window_ShowModal.md)

### `GemRB.EnableCheatKeys`

===== EnableCheatKeys =====

**Prototype:** GemRB.EnableCheatKeys (flag)

**Description:** Turns the debug keys on or off. 
They are currently turned on by default.

**Parameters:** flag - boolean

**Return value:** N/A

**See also:** GameControl.cpp for actual cheat key functions

### `GemRB.LoadTable`

===== LoadTable =====

**Prototype:** GemRB.LoadTable (2DAResRef[, ignore_error=0, silent=0])

**Description:** Loads a 2DA Table. In case it was already loaded, it 
will return the table's existing reference (won't load it again).

**Parameters:** 
  * 2DAResRef    - the table's name (.2da resref)
  * ignore_error - boolean, if set, handle missing files gracefully
  * silent - boolean, if set, don't print lookup messages

**Return value:** GTable

**See also:** [UnloadTable](UnloadTable.md), [LoadSymbol](LoadSymbol.md)

### `Table.GetValue`

===== Table_GetValue =====

**Prototype:** GemRB.GetTableValue (TableIndex, RowIndex/RowString, ColIndex/ColString, Type)

**Metaclass Prototype:** GetValue (RowIndex/RowString, ColIndex/ColString[, Type])

**Description:** Returns a field of a 2DA Table. The row and column indices 
must be of same type (either string or numeric), the return value will be 
of the same type, unless Type is specified and different.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * RowIndex, ColIndex - numeric row/column indices
  * RowString, ColString - the row/column names as written in the 2da file
  * Type - forces a specific return type (GUIDefines.py)
    * -1 - default
    * GTV_STR 0 - string
    * GTV_INT 1 - int
    * GTV_STAT 2 - stat symbol (translated to numeric - value of stat)
    * GTV_REF 3 - string reference (expanded to string)

**Return value:** numeric or string, based on the indices or Type. If
both the row and column parameters are None, the default table value.

**Examples:**

RumourTable = GemRB.LoadTable ('donarumr')
RumourFactor = RumourTable.GetValue ('RUMORRATE', 'VALUE', GTV_INT)
RumourDefault = RumourTable.GetValue (None, None)

**See also:** [GetSymbolValue](GetSymbolValue.md), [Table_FindValue](Table_FindValue.md), [LoadTable](LoadTable.md)

### `Table.FindValue`

===== Table_FindValue =====

**Prototype:** GemRB.FindTableValue (TableIndex, ColumnIndex, Value[, StartRow])

**Metaclass Prototype:** FindValue (ColumnIndex, Value[, StartRow])

**Description:** Returns the first row index of a field value in a 2DA 
Table. If StartRow is omitted, the search starts from the beginning.

**Parameters:**
  * TableIndex - integer, returned by a previous LoadTable command.
  * Column - index or name of the column in which to look for value.
  * Value - value to find in the table
  * StartRow - integer, starting row (offset)

**Return value:** numeric, None if the value isn't to be found

**See also:** [LoadTable](LoadTable.md), [Table_GetValue](Table_GetValue.md)

### `Table.GetRowIndex`

===== Table_GetRowIndex =====

**Prototype:** GemRB.GetTableRowIndex (TableIndex, RowName)

**Metaclass Prototype:** GetRowIndex (RowName)

**Description:** Returns the index of a row in a 2DA Table.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * RowName - a row label

**Return value:** numeric, None if row doesn't exist

**See also:** [LoadTable](LoadTable.md)

### `Table.GetRowName`

===== Table_GetRowName =====

**Prototype:** GemRB.GetTableRowName (TableIndex, RowIndex)

**Metaclass Prototype:** GetRowName (RowIndex)

**Description:** Returns the name of a Row in a 2DA Table.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * RowIndex - the numeric index of the row.

**Return value:** string

**See also:** [LoadTable](LoadTable.md), [Table_GetColumnName](Table_GetColumnName.md)

### `Table.GetColumnIndex`

===== Table_GetColumnIndex =====

**Prototype:** GemRB.GetTableColumnIndex (TableIndex, ColumnName)

**Metaclass Prototype:** GetColumnIndex (ColumnName)

**Description:** Returns the index of a column in a 2DA Table.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * ColumnName - a column label

**Return value:** numeric, None if column doesn't exist

**See also:** [LoadTable](LoadTable.md), [Table_GetRowIndex](Table_GetRowIndex.md)

### `Table.GetColumnName`

===== Table_GetColumnName =====

**Prototype:** GemRB.GetTableColumnName (TableIndex, ColumnIndex)

**Metaclass Prototype:** GetColumnName (ColumnIndex)

**Description:** Returns the name of a Column in a 2DA Table.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * ColumnIndex - the numeric index of the column.

**Return value:** string

**See also:** [LoadTable](LoadTable.md), [Table_GetRowName](Table_GetRowName.md)

### `Table.GetRowCount`

===== Table_GetRowCount =====

**Prototype:** GemRB.GetTableRowCount (TableIndex)

**Metaclass Prototype:** GetRowCount ()

**Description:** Returns the number of rows in a 2DA Table.

**Parameters:** TableIndex - returned by a previous LoadTable command.

**Return value:** numeric

**See also:** [LoadTable](LoadTable.md), [Table_GetColumnCount](Table_GetColumnCount.md)

### `Table.GetColumnCount`

===== Table_GetColumnCount =====

**Prototype:** GemRB.GetTableColumnCount (TableIndex[, Row])

**Metaclass Prototype:** GetColumnCount ([Row])

**Description:** Returns the column count of the specified row in a 2DA Table.

**Parameters:**
  * TableIndex - returned by a previous LoadTable command.
  * Row        - the row of the table, if omitted, defaults to 0

**Return value:** numeric

**See also:** [LoadTable](LoadTable.md), [Table_GetRowCount](Table_GetRowCount.md)

### `GemRB.LoadSymbol`

===== LoadSymbol =====

**Prototype:** GemRB.LoadSymbol (IDSResRef)

**Description:** Loads a IDS Symbol List. In case it was already loaded, 
it will return the list's existing reference (won't load it again).

**Parameters:**
  * IDSResRef - the symbol list's name (.ids resref)

**Return value:** GSymbol object, None if loading failed

**See also:** [UnloadSymbol](UnloadSymbol.md)

### `Symbol.GetValue`

===== GetSymbolValue =====

**Prototype:** GemRB.GetSymbolValue (GSymbol, StringVal|IntVal)

**Metaclass Prototype:** GetValue (StringVal|IntVal)

**Description:** Returns a field of a IDS Symbol Table.

**Parameters:**
  * GSymbol - returned by a previous LoadSymbol command
  * StringVal - name of the symbol to resolve (first column of .ids file)
  * IntVal - value of the symbol to find (second column of .ids file)

**Return value:**
  * numeric, if the symbol's name was given (the value of the symbol)
  * string, if the value of the symbol was given (the symbol's name)

**Examples:**

    align = GemRB.GetPlayerStat (pc, IE_ALIGNMENT)
    ss = GemRB.LoadSymbol ('ALIGN')
    sym = GemRB.GetSymbolValue (ss, align)

The above example will find the symbolic name of the player's alignment.

**See also:** [LoadSymbol](LoadSymbol.md), [Table_GetValue](Table_GetValue.md)

### `View.AddSubview`

===== View_AddSubview =====

**Prototype:** View_AddSubview (GView, subview [,siblingView=None, id=-1])

**Metaclass Prototype:** AddSubview (subview[, siblingView=None, id=-1])

**Description:** Adds a view to a new superview in front of siblingView (or the back if None), removing it from its previous superview (if any).

**Parameters:**
  * GView - the control's (superview's) reference
  * subview - View to add
  * siblingView - View to add
  * id - assign this numeric ID to the new view (useful if it's already taken)

**Examples:**

    RaceWindow.AddSubview (ScrollBarControl)

**Return value:** the new View

### `View.AddAlias`

===== View_AddAlias =====

**Prototype:** View_AddAlias (GView, AliasGroup[, AliasID, Overwrite])

**Metaclass Prototype:** AddAlias (AliasGroup[, AliasID, Overwrite])

**Description:** Adds an additional entry to the Scripting engine under
AliasGroup with AliasID and binds it to the view, optionally
overwriting an existing entry.

**Parameters:**
  * GView - the control's reference
  * AliasGroup - View group
  * AliasID - force to this alias numeric ID
  * Overwrite - overwrite any existing alias

**Examples:**

    PortraitWindow.AddAlias ('HIDE_CUT', 3)

**Return value:** N/A

### `GemRB.GetView`

===== GetView =====

**Prototype:** GetView (GView[, ID])

**Metaclass Prototype:** /

**Description:** Lookup view from either a window or from an alias.
**Parameters:**
  * GView - the window's reference or a string with the alias
  * ID - look for a view with a specific numeric ID

**Examples:**

    GemRB.GetView ('ACTWIN')

**Return value:** View

### `Scrollable.Scroll`

===== Scrollable_Scroll =====

**Prototype:** Scrollable_Scroll (GView, x, y[, relative])

**Metaclass Prototype:** Scroll (x, y[, relative])

**Description:** Scrolls a scrollable View.

**Parameters:**
  * GView - the control's reference
  * x - x coordinate of point to scroll to
  * y - y coordinate of point to scroll to
  * relative - optional, set if you don't want an absolute scroll

**Examples:**

    WorldMapControl.Scroll (0, 0, False)

**Return value:** N/A

### `Control.SetColor`

===== Control_SetColor =====

**Metaclass Prototype:** SetColor (Color[, Index])

**Description:** Set the control's desired text color as a rgb dict.
Specifics depend on control type:
  * text area: set the text color corresponding to the index, which is from GUIDefines:
    * TA_COLOR_NORMAL: text color
    * TA_COLOR_INITIALS: color of the artful initial
    * TA_COLOR_BACKGROUND: text background color
    * TA_COLOR_OPTIONS: color of pick-one selection options
    * TA_COLOR_HOVER: color of options on hover
    * TA_COLOR_SELECTED: color of the selected option
  * button: set the text color (same as passing TA_COLOR_NORMAL)
    * TA_COLOR_BACKGROUND: text background color (only for fonts that have background enabled in fonts.2da)
  * label: set the text color and enable color mode (black background by default)

**Parameters:**
  * Color - Python dictionary of r,g,b,a color values
  * Index - the COLOR_TYPE

**Return value:** N/A

### `Control.QueryText`

===== Control_QueryText =====
 
**Metaclass Prototype:** QueryText ()
 
 **Description:** Returns the Text of a TextEdit/TextArea/Label control. 
 In case of a TextArea, it will return the selected row, not the entire 
 textarea.
 
 **Parameters:** N/A
 
 **Return value:** string, may be empty
 
**Examples:**

    Name = NameField.QueryText ()
    GemRB.SetToken ('CHARNAME', Name)

The above example retrieves the character's name typed into the TextEdit control and stores it in a Token (a string variable accessible to gamescripts, the engine core and to the guiscripts too).

    GemRB.SetToken ('VoiceSet', TextAreaControl.QueryText ())

The above example sets the VoiceSet token to the value of the selected string in a TextArea control. Later this voiceset could be stored in the character sheet.

 **See also:** [Control_SetText](Control_SetText.md), [SetToken](SetToken.md)

### `TextEdit.SetBufferLength`

===== TextEdit_SetBufferLength =====

**Metaclass Prototype:** SetBufferLength (Length)

**Description:**  Sets the maximum text length of a TextEdit control. It 
cannot be more than 65535.

**Parameters:**
  * Length - the maximum text length

**Return value:** N/A

### `Control.SetText`

===== Control_SetText =====

**Metaclass Prototype:** SetText (String|Strref)

**Description:** Sets the Text of a control in a Window. In case of 
strrefs, any tokens contained by the string will be resolved. (For 
example the substring '<CHARNAME>' will be replaced by the 'CHARNAME' 
token.) -1 is a special Strref, it will be resolved to the name/version 
of the running engine.

**Parameters:**
  * String - an arbitrary string
  * Strref - a string index from the dialog.tlk table.

**Return value:** N/A

**See also:** [Control_QueryText](Control_QueryText.md), [DisplayString](DisplayString.md), [Window_GetControl](Window_GetControl.md)

### `TextArea.Append`

===== TextArea_Append =====

**Metaclass Prototype:** Append (String|Strref [, Row[, Flag]])

**Description:** Appends the Text to the TextArea Control in the Window. 
If row is specified, it can also append text to existing rows.

**Parameters:**
  * String - literal text, it could have embedded colour codes
  * Strref - a string index from the dialog.tlk table.
  * Row - the row of text to add the text to, if omitted, the text will be added (in a new row) after the last row.
  * Flag - the flags for QueryText (if strref resolution is used)
    * 1 - strrefs displayed (even if not enabled by default)
    * 2 - sound (plays the associated sound)
    * 4 - speech (works only with if sound was set)
    * 256 - strrefs not displayed (even if allowed by default)

**Return value:** N/A

**See also:** [Control_SetText](Control_SetText.md), [Control_QueryText](Control_QueryText.md)

### `View.SetTooltip`

===== Control_SetTooltip =====

**Prototype:** GemRB.SetTooltip (GView, String|Strref[, Function])

**Metaclass Prototype:** SetTooltip (String|Strref[, Function])

**Description:** Sets view's tooltip. Any view may have a tooltip.

The tooltip's visual properties must be set in the gemrb.ini file:
  * TooltipFont - Font used to display tooltips
  * TooltipBack - Sprite displayed behind the tooltip text, if any
  * TooltipMargin - Space between tooltip text and sides of TooltipBack (x2)

**Parameters:**
  * GView - the view's reference
  * String - an arbitrary string
  * Strref - a string index from the dialog.tlk table.
  * Function - (optional) function key to prepend

**Return value:** N/A

**See also:** [Control_SetText](Control_SetText.md)

### `Window.Focus`

===== Window_Focus =====

**Metaclass Prototype:** Focus ([GView])

**Description:** Brings window to front and makes it visible if it is not already.
Optionally pass a subview to also make that the focused view of the window..

**Parameters:**
  * GView - the view to focus

**Return value:** N/A

### `GemRB.SetMasterScript`

===== SetMasterScript =====

**Prototype:** GemRB.SetMasterScript (ScriptResRef, WMPResRef[, WMPResRef2])

**Description:** Sets the worldmap and master script names. This function 
 is required if you want to alter the worldmap or the master script 
 (simulating the ToB or HoW expansions).

**Parameters:** 
  * ScriptResRef - the name of the master script (.bcs resref). 
  * WMPResRef    - the name of the worldmap (.wmp resref).
  * WMPResRef2   - the name of the extra worldmap (optional).

**Return value:** N/A

**See also:** [LoadGame](LoadGame.md)

### `Window.ShowModal`

===== Window_ShowModal =====

**Metaclass Prototype:** ShowModal ([Shadow=MODAL_SHADOW_NONE])

**Description:** Show a Window on Screen setting the Modal Status. If 
Shadow is MODAL_SHADOW_GRAY, other windows are grayed. If Shadow is 
MODAL_SHADOW_BLACK, they are blacked out.

**Parameters:**
  * Shadow:
    * MODAL_SHADOW_NONE = 0
    * MODAL_SHADOW_GRAY = 1 (translucent)
    * MODAL_SHADOW_BLACK = 2

**Return value:** N/A

### `GemRB.SetTimedEvent`

===== SetTimedEvent =====

**Prototype:** GemRB.SetTimedEvent (FunctionName, rounds)

**Description:** Sets a timed event to be called by the Game object. If 
there is no game loaded, this command is ignored. If the game is unloaded, 
the event won't be called.

**Parameters:** 
  * FunctionName - a python function object
  * rounds       - the delay with which the function should be called

**Return value:** N/A

**See also:** [Control_SetEvent](Control_SetEvent.md)

### `Window.SetAction`

===== Window_SetAction =====

**Metaclass Prototype:** SetAction (PythonFunction, EventType)

**Description:** Ties an event of a control to a python function
**Parameters:** 
  * PythonFunction - a callback for when the event occurs.
  * EventType - the event type to bind to.

**Return value:** N/A

**Examples:**

    Bar.SetAction (OnWindowClose, ACTION_WINDOW_CLOSED)
    ...
    def OnWindowClose (Window):
      ...

**See also:** [Control_SetAction](Control_SetAction.md)

### `Control.SetAction`

===== Control_SetAction =====

**Metaclass Prototype:** SetAction (PythonFunction, EventType[, Button, Mod, Count])

**Description:** Ties an event of a control to a python function
**Parameters:** 
  * PythonFunction - a callback for when the event occurs.
  * EventType - the event type to bind to.
  * Button - the button of the EventType.
  * Mod - the modifier keys (flags).
  * Count - the repeat count of the event.

**Return value:** N/A

**Examples:**

    Bar.OnEndReached (EndLoadScreen)
    ...
    def EndLoadScreen ():
      Skull = LoadScreen.GetControl (1)
      Skull.SetPicture ('GSKULON')

The above example changes the image on the loadscreen when the progressbar reaches the end.

  Button.SetAction (Buttons.YesButton, IE_GUI_MOUSE_PRESS, 1, 0, 1)
The above example sets up the 'YesButton' function from the Buttons module to be called when the button is pressed with the left mouse button one time.

**See also:** [Window_GetControl](Window_GetControl.md), [Control_SetVarAssoc](Control_SetVarAssoc.md), [SetTimedEvent](SetTimedEvent.md)

### `Control.SetActionInterval`

===== Control_SetActionInterval =====

**Metaclass Prototype:** SetActionInterval ([interval])

**Description:** Sets the tick interval between repeating actions such as a held down mouse button
**Parameters:** 
* interval - the number of ticks between firing actions, default is Control::ActionRepeatDelay

**Return value:** N/A

**See also:** [Control_SetEvent](Control_SetEvent.md)

### `GemRB.SetNextScript`

===== SetNextScript =====

**Prototype:** GemRB.SetNextScript (scriptname)

**Description:** Instructs the GUIScript engine to load the script when 
this script has terminated.

**Parameters:**
  * scriptname - name of the python script to be executed. May not exceed 60 characters.

**Return value:** N/A

**Examples:**

    GemRB.SetNextScript ('CharGen')
    return

**See also:** [QuitGame](QuitGame.md)

### `Control.SetStatus`

===== SetControlStatus =====

**Metaclass Prototype:** SetStatus (State)

**Description:** Sets the state of a Control. For buttons, this is the 
same as Button_SetState.
For other controls, this command will set the common value of the 
control, which has various uses.

**Parameters:**
  * Button States:**
    * IE_GUI_BUTTON_ENABLED    = 0x00000000, default state
    * IE_GUI_BUTTON_UNPRESSED  = 0x00000000, same as above
    * IE_GUI_BUTTON_PRESSED    = 0x00000001, the button is pressed
    * IE_GUI_BUTTON_SELECTED   = 0x00000002, the button stuck in pressed state
    * IE_GUI_BUTTON_DISABLED   = 0x00000003, the button is disabled 
    * IE_GUI_BUTTON_LOCKED     = 0x00000004, the button is inactive (like DISABLED, but processes MouseOver events and draws UNPRESSED bitmap)
    * IE_GUI_BUTTON_FAKEDISABLED = 0x00000005, draws DISABLED bitmap, but it isn't disabled
    * IE_GUI_BUTTON_FAKEPRESSED = 0x00000006, draws PRESSED bitmap, but it isn't shifted
  * Map Control States (add 0x09000000 to these):
    * IE_GUI_MAP_NO_NOTES   =  0, no mapnotes visible
    * IE_GUI_MAP_VIEW_NOTES =  1, view notes (no setting)
    * IE_GUI_MAP_SET_NOTE   =  2, allow setting notes

**Return value:** N/A

**See also:** [Button_SetState](Button_SetState.md)

### `Control.SetValue`

===== Control_SetValue =====

**Metaclass Prototype:** SetValue (LongValue)

**Description:** Set the value of a control. 

**Parameters:**
  * LongValue - numeric, a value associated with the control

**Return value:** N/A

**See also:** [Control_SetVarAssoc](Control_SetVarAssoc.md)

### `Control.SetVarAssoc`

===== Control_SetVarAssoc =====

**Metaclass Prototype:** SetVarAssoc (VariableName, LongValue)

**Description:** It associates a variable name and an optionally bounded 
value with a control. 
The control uses this associated value differently, depending on the 
control. See more about this in 'data_exchange'.

**Parameters:**
  * Variablename - string, a Global Dictionary Name associated with the control
  * LongValue - numeric, a value associated with the control
  * min - numeric, minimum range value (optional)
  * max - numeric, maximum range value (optional)

**Return value:** N/A

**Special:** If the 'DialogChoose' variable was set to -1 or 0 during a dialog session, it will terminate (-1) or pick the first available option (0) from the dialog automatically. (0 is used for 'continue', -1 is used for 'end dialogue').

**See also:** [View_SetFlags](View_SetFlags.md), [SetVar](SetVar.md), [GetVar](GetVar.md)

### `GemRB.RemoveScriptingRef`

===== View_RemoveScriptingRef =====

**Prototype:** View_RemoveScriptingRef (GView)

**Metaclass Prototype:** RemoveScriptingRef ()

**Description:** Remove the decoded view reference from the scripting engine. You can use this to remove an alias or any other reference.

**Parameters:**
  * GView - the control's reference

**Return value:** N/A

### `GemRB.RemoveView`

===== View_RemoveView =====

**Prototype:** View_RemoveView (GView[, delete])

**Metaclass Prototype:** RemoveView ([delete])

**Description:** Remove a View from its superview and optionally delete it.

**Parameters:**
  * GView - the control's reference
  * delete - set to non-zero to also delete the View

**Return value:** None or a new reference to the View

### `GemRB.CreateView`

===== CreateView =====

**Prototype:** GemRB.CreateView (ControlID, Type, FrameRect[, OtherArgs])

**Description:** Creates a new empty view and returns it.

**Parameters:** 
  * ControlID - the desired control ID
  * Type - the View's type
  * FrameRect - a dict with the View's frame (origin and size)
  * OtherArgs - further arguments depending on the View type

**Examples:**

    view = CreateView (control, IE_GUI_SCROLLBAR, frame, CreateScrollbarARGs(bam))

**See also:** [RemoveView](RemoveView.md), [AddSubview](AddSubview.md), [GetFrame](GetFrame.md)

**Return value:** GView

### `View.SetEventProxy`

===== View_SetEventProxy =====

**Prototype:** View_SetEventProxy (GView, ProxyView)

**Metaclass Prototype:** SetEventProxy (ProxyView)

**Description:** Set a proxy View that will receive events on behalf of the target View.

**Parameters:**
  * GView - the control's reference
  * ProxyView - another View

**Examples:**

    RaceWindow.SetEventProxy (ScrollBarControl)

**Return value:** N/A

### `View.GetFrame`

===== View_GetFrame =====

**Prototype:** View_GetFrame (GView)

**Metaclass Prototype:** GetFrame ()

**Description:** Return the View's frame rect.

**Parameters:** 
  * GView - the control's reference

**Examples:**

    StartWindow.GetFrame ()

**See also:** [SetFrame](SetFrame.md)

**Return value:** a dictionary with members 'x', 'y', 'w', and 'h' representing the View's frame rect

### `View.SetFrame`

===== View_SetFrame =====

**Prototype:** View_SetFrame (GView, frameRect)

**Metaclass Prototype:** SetFrame (frameRect)

**Description:** Set the View's frame to the specified region.

**Parameters:**
  * GView - the control's reference
  * frameRect - a dict with x, y, w, h keys denoting the frame origin and size

**Examples:**

    StartWindow.SetFrame ({ 'x': 0, 'y': 0, 'h': 300, 'w': 300 })

**See also:** [GetFrame](GetFrame.md)

**Return value:** N/A

### `View.SetBackground`

===== View_SetBackground =====

**Prototype:** View_SetBackground (GView, ResRef|Color|None)

**Metaclass Prototype:** SetBackground (ResRef|Color|None)

**Description:** Set the background image or color for the View.

**Parameters:**
  * GView - the control's reference
  * ResRef - name of the image to use
  * Color - a dict with colors to use for a plain fill
  * None - if the None object is passed, the background is cleared

**Examples:**

    StartWindow.SetBackground ('STARTOLD')
    consoleOut.SetBackground ({'r' : 0, 'g' : 0, 'b' : 0, 'a' : 128})
    NoteLabel.SetBackground (None)

**Return value:** N/A

### `View.SetFlags`

===== View_SetFlags =====

**Prototype:** View_SetFlags (GView, Flags[, Operation])

**Metaclass Prototype:** SetFlags (Flags[, Operation])

**Description:** Sets the general flags of a View.

**Parameters:**
  * GView - the control's reference
  * Flags - the bits to enable
  * Operation - the bit operation to use, defaults to SET

**Examples:**

    Button.SetFlags (IE_GUI_BUTTON_ALIGN_RIGHT | IE_GUI_BUTTON_ALIGN_BOTTOM, OP_OR)
    Window.SetFlags (WF_ALPHA_CHANNEL, OP_NAND)

**Return value:** boolean marking success or failure

### `View.SetResizeFlags`

===== View_SetResizeFlags =====

**Prototype:** View_SetResizeFlags (GView, Flags[, Operation])

**Metaclass Prototype:** SetResizeFlags (Flags[, Operation])

**Description:** Sets the resize flags of a View.

**Parameters:**
  * GView - the control's reference
  * Flags - the bits to enable
  * Operation - the bit operation to use, defaults to SET

**Examples:**

    TextArea.SetResizeFlags (IE_GUI_VIEW_RESIZE_ALL, OR)

**Return value:** boolean marking success or failure

### `View.Focus`

===== View_Focus =====

**Metaclass Prototype:** Focus ()

**Description:** Focuses the view in its window to direct keyboard and certain other events to the view.

**Parameters:** N/A

**Return value:** N/A

### `Button.SetSprites`

===== Button_SetSprites =====

**Metaclass Prototype:** SetSprites (ResRef, Cycle, UnpressedFrame, PressedFrame, SelectedFrame, DisabledFrame)

**Description:** Sets the Button's images. You can disable the images by 
setting the IE_GUI_BUTTON_NO_IMAGE flag on the control.

**Parameters:**
  * ResRef - a .bam animation resource (.bam resref)
  * Cycle - the cycle of the .bam from which all frames of this button will come
  * UnpressedFrame - the frame which will be displayed by default
  * PressedFrame - the frame which will be displayed when the button is pressed 
  * SelectedFrame - this is for selected checkboxes
  * DisabledFrame - this is for inactivated buttons

**Return value:** N/A

**See also:** [View_SetFlags](View_SetFlags.md), [Button_SetPicture](Button_SetPicture.md), [Button_SetPicture](Button_SetPicture.md)

### `Button.SetOverlay`

===== Button_SetOverlay =====

**Metaclass Prototype:** SetOverlay (ratio, r1,g1,b1,a1, r2,g2,b2,a2)

**Description:** Sets ratio (0-1.0) of height to which button picture will 
be overlaid in a different colour. The colour will fade from the first rgba 
values to the second.

**Parameters:** 
  * ClippingRatio  - a floating point value from the 0-1 interval
  * rgba1          - source colour
  * rgba2          - target colour

**Return value:** N/A

**See also:** [Button_SetPictureClipping](Button_SetPictureClipping.md)

### `Button.SetBorder`

===== Button_SetBorder =====

**Prototype:** GemRB.SetButtonBorder (GButton, BorderIndex, Color, [enabled=0, filled=0, Rect=None])

**Metaclass Prototype:** SetBorder (BorderIndex, Color, [enabled=0, filled=0, Rect=None])

**Description:** Sets border/frame/overlay parameters for a button. This 
command can be used for drawing a border around a button, or to overlay 
it with a tint (like with unusable or unidentified item's icons).

**Parameters:** 
  * GButton - the control's reference
  * BorderIndex - 0, 1 or 2
  * RGBA - red,green,blue,opacity components of the border colour
  * enabled - 1 means enable it immediately
  * filled - 1 means draw it filled (overlays)
  * Rect - the border rectangle (the button frame if None)

**Return value:** N/A

**Examples:**

    color = {'r' : 200, 'g' : 0, 'b' : 0, 'a' : 64}
    IconButton.SetBorder (0, color, 0, 1)

Not known spells are drawn darkened (the whole button will be overlaid).

**See also:** [Button_EnableBorder](Button_EnableBorder.md)

### `Button.EnableBorder`

===== Button_EnableBorder =====

**Metaclass Prototype:** EnableBorder (BorderIndex, enabled)

**Description:** Enable or disable specified button border/frame/overlay.

**Parameters:** 
  * BorderIndex - 0, 1 or 2
  * enabled - boolean, true enables the border

**Return value:** N/A

**See also:** [Button_SetPicture](Button_SetPicture.md), [View_SetFlags](View_SetFlags.md), [Button_SetBorder](Button_SetBorder.md)

### `Control.SetFont`

===== Control_SetFont =====

**Metaclass Prototype:** SetFont (FontResRef[, which = 0])

**Description:** Sets font used for drawing button, label or textarea text.

**Parameters:**
  * FontResref - a .bam resref which must be listed in fonts.2da
  * which - for textareas set to 1 if you want to set the initials font

**Return value:** N/A

**See also:** [Window_CreateLabel](Window_CreateLabel.md)

### `Button.SetAnchor`

===== Button_SetAnchor =====

**Metaclass Prototype:** SetAnchor (x, y)

**Description:** Sets explicit anchor point used for drawing button label.

**Parameters:** 
  * x, y - anchor position 

**Return value:** N/A

**See also:** [Button_SetPushOffset](Button_SetPushOffset.md)

### `Button.SetPushOffset`

===== Button_SetPushOffset =====

**Metaclass Prototype:** SetPushOffset (x, y)

**Description:** Sets the amount pictures and label move on button press.

**Parameters:** 
  * x, y - anchor position 

**Return value:** N/A

**See also:** [Button_SetAnchor](Button_SetAnchor.md)

### `GemRB.AddNewArea`

===== AddNewArea =====

**Prototype:** GemRB.AddNewArea (2daresref)

**Description:**  Adds the extension areas to the game. 
Used in bg2 with xnewarea.2da for ToB.

**Parameters:** 
  * 2daresref - 2da table with new area mappings

**Return value:** N/A

### `GemRB.CreateMovement`

===== CreateMovement =====

**Prototype:** GemRB.CreateMovement (Area, Entrance[, Direction])

**Description:** Moves some or all actors of the current area to the destination area.

**Parameters:**
  * Area - The area resource reference where the player(s) should arrive.
  * Entrance - The area entrance in the destination area.
  * Direction - The direction flag (from WMP) to use if the entrance doesn't exist.

**Return value:** N/A

**See also:** [WorldMap_GetDestinationArea](WorldMap_GetDestinationArea.md)

### `GemRB.UpdateWorldMap`

===== UpdateWorldMap =====

**Prototype:** GemRB.UpdateWorldMap (ResRef, [AreaResRef])

**Description:** Reloads the world map from ResRef. 
If AreaResRef is given only updates if that area is missing.

**Parameters:**
  * ResRef - worldmap resref to reload from
  * AreaResRef - missing area resref (optional)

**Return value:** N/A

**See also:** [GetWorldMap](GetWorldMap.md)

### `WorldMap.GetDestinationArea`

===== WorldMap_GetDestinationArea =====

**Metaclass Prototype:** GetDestinationArea ([RndEncounter])

**Description:** Returns a dictionary of the selected area by the worldmap 
control. If the route is blocked, then Distance will return a negative 
value and Destination/Entrance won't be set. Random encounters could be 
optionally evaluated. If the random encounter flag is set, the random 
encounters will be evaluated too.

**Parameters:**
  * RndEncounter - check for random encounters?

**Return value:** Dictionary
  * Target      - The target area selected by the player
  * Distance    - The traveling distance, if it is negative, the way is blocked
  * Destination - The area resource reference where the player arrives (if there was a random encounter, it differs from Target)
  * Entrance    - The area entrance in the Destination area, it could be empty, in this casethe player should appear in middle of the area

**See also:** [Window_CreateWorldMapControl](Window_CreateWorldMapControl.md), [CreateMovement](CreateMovement.md)

### `Button.SetHotKey`

===== Button_SetHotKey =====

**Metaclass Prototype:** SetHotKey(char or keymaping[, modifiers=0, global=False])

**Description:** Binds a keyboard key to trigger the control event when its window is focused.
If global is set, the hot key works even if the window does not have focus.
If None is passed as the key, any existing hotkey binding is cleared.

**Parameters:**
 * char - key to bind
 * modifiers - bitfield denoting if modifier keys need to be pressed
   * GEM_MOD_SHIFT (1) - shift
   * GEM_MOD_CTRL (2) - control
   * GEM_MOD_ALT (4) - alt
 * global - boolean toggling focus requirement

**Return value:** N/A

### `GemRB.GameSetPartySize`

===== GameSetPartySize =====

**Prototype:** GemRB.GameSetPartySize (Size)

**Description:** Sets the maximum number of PCs. This command works only 
after a LoadGame(). If the party size was set to 0, then it means unlimited size.

**Parameters:**
 * Size - must be 0-10; 7 or more requires the 10pp mod for existing games

**Return value:** N/A

**See also:** [GetPartySize](GetPartySize.md)

### `GemRB.GameSetProtagonistMode`

===== GameSetProtagonistMode =====

**Prototype:** GemRB.GameSetProtagonistMode (Mode)

**Description:** Sets how the game handles the game over event. This action 
works only after a LoadGame().

**Parameters:**
  *  Mode:
    * 0 no check
    * 1 game over when protagonist dies
    * 2 game over when whole party is dead

**Return value:** N/A

**See also:** [LoadGame](LoadGame.md), [GameSetPartySize](GameSetPartySize.md)

### `GemRB.GameGetExpansion`

===== GameGetExpansion =====

**Prototype:** GemRB.GameGetExpansion ()

**Description:** Gets the expansion mode.

**Parameters:** N/A

**Return value:** integer version of the current expansion

**See also:** [GameSetExpansion](GameSetExpansion.md)

### `GemRB.GameSetExpansion`

===== GameSetExpansion =====

**Prototype:** GemRB.GameSetExpansion (mode)

**Description:** Sets the expansion mode. Most games were created in a two 
in one and could start the game as expansion only (or transfer to the expansion). 
This command selects between these two modes.

**Parameters:**
  * mode - 0 or 1

**Return value:** false if already set, true otherwise

**See also:** [LoadGame](LoadGame.md), [GameGetExpansion](GameGetExpansion.md), GameType(variable)

### `GemRB.GameSetScreenFlags`

===== GameSetScreenFlags =====

**Prototype:** GemRB.GameSetScreenFlags (Bits, Operation)

**Description:** Sets the Display Flags of the main game screen (pane 
status, dialog textarea size).

**Parameters:**
  * Bits (partly game dependent due to different GUI layouts)
    * 0 - default, small message window size
    * 1 - enable party AI
    * 2 - medium message window size
    * 4 - large message window size (use with 2, as 6, GS_LARGEDIALOG)
    * 8 - in dialog mode
    * 16 - hide the whole GUI
    * 32 - hide left menu (options) window
    * 64 - hide portrait window
  * Operation - The usual bit operations

**Return value:** boolean denoting success

### `GemRB.GameControlSetScreenFlags`

===== GameControlSetScreenFlags =====

**Prototype:** GemRB.GameControlSetScreenFlags (Mode, Operation)

**Description:** Sets screen flags, like cutscene mode, disable mouse, etc. 
Don't confuse it with the saved screen flags set by GameSetScreenFlags.

**Parameters:**
  * Mode:
    * 0 - center on actor (one time)
    * 1 - center on actor (always)
    * 2 - cutscene mode (rather use ai scripts for this)
  * Operation - bit operation to use

**Return value:** boolean denoting success

**See also:** [GameSetScreenFlags](GameSetScreenFlags.md)

### `GemRB.GameControlSetTargetMode`

===== GameControlSetTargetMode =====

**Prototype:** GemRB.GameControlSetTargetMode (Mode[, Types])

**Description:** Sets the targeting mode of the main game screen control 
(attack, cast spell, ...) and type of target (ally, enemy and/or neutral; 
all by default). Changes the cursor.

**Parameters:**
  *  Mode
    * 0 TARGET_MODE_NONE
    * 1 TARGET_MODE_TALK
    * 2 TARGET_MODE_ATTACK (also for bashing)
    * 3 TARGET_MODE_CAST
    * 4 TARGET_MODE_DEFEND
    * 5 TARGET_MODE_PICK
  * (target) Types - bitfield:
    * GA_SELECT (selectable actor)
    * GA_NO_DEAD
    * GA_POINT - any point could be selected (area effect)
    * GA_NO_HIDDEN
    * GA_NO_ALLY
    * GA_NO_ENEMY
    * GA_NO_NEUTRAL

**Return value:** N/A

**See also:** [GameControlSetScreenFlags](GameControlSetScreenFlags.md), [GameControlGetTargetMode](GameControlGetTargetMode.md)

### `GemRB.GameControlGetTargetMode`

===== GameControlGetTargetMode =====

**Prototype:** GemRB.GameControlGetTargetMode ()

**Description:** Returns the current target mode.

**Return value:** numeric (see GameControlSetTargetMode)

**See also:** [GameControlSetTargetMode](GameControlSetTargetMode.md), [GameControlSetScreenFlags](GameControlSetScreenFlags.md)

### `GemRB.GameControlLocateActor`

===== GameControlLocateActor =====

**Prototype:** GemRB.GameControlLocateActor ()

**Description:** Activates location indicators such as arrow markers or pulsating draw circles for the actor.
Only one actor can be located at a time.

**Return value:** N/A

### `GemRB.GameControlToggleAlwaysRun`

===== GameControlToggleAlwaysRun =====

**Prototype:** GemRB.GameControlToggleAlwaysRun ()

**Description:** Toggles using running instead of walking by default.

**Return value:** N/A

### `Button.SetState`

===== Button_SetState =====

**Metaclass Prototype:** SetState (State)

**Description:** Sets the state of a Button Control. Doesn't work if the button 
is a checkbox or a radio button though, their states are handled internally.

**Parameters:**
  * State - the new state of the button:
    * IE_GUI_BUTTON_ENABLED    = 0x00000000, default state
    * IE_GUI_BUTTON_UNPRESSED  = 0x00000000, same as above
    * IE_GUI_BUTTON_PRESSED    = 0x00000001, the button is pressed
    * IE_GUI_BUTTON_SELECTED   = 0x00000002, the button stuck in pressed state
    * IE_GUI_BUTTON_DISABLED   = 0x00000003, the button is disabled 
    * IE_GUI_BUTTON_LOCKED     = 0x00000004, the button is inactive (like DISABLED, but processes MouseOver events and draws UNPRESSED bitmap)
    * IE_GUI_BUTTON_FAKEDISABLED      = 0x00000005, draws DISABLED bitmap, but it isn't disabled
    * IE_GUI_BUTTON_FAKEPRESSED     = 0x00000006, draws PRESSED bitmap, but it isn't shifted

**Return value:** N/A

**See also:** [View_SetFlags](View_SetFlags.md)

### `Button.SetPictureClipping`

===== Button_SetPictureClipping =====

**Metaclass Prototype:** SetPictureClipping (ClippingRatio)

**Description:** Sets percent (0-1.0) of width to which button picture 
will be clipped. This clipping cannot be used simultaneously with 
SetButtonOverlay().

**Parameters:** 
  * ClippingRatio  - a floating point value from the 0-1 interval

**Return value:** N/A

**See also:** [Button_SetPicture](Button_SetPicture.md), [Button_SetOverlay](Button_SetOverlay.md)

### `Button.SetPicture`

===== Button_SetPicture =====

**Metaclass Prototype:** SetPicture (PictureResRef[, DefaultResRef])

**Description:** Sets the Picture of a Button Control from a BMP file or a Sprite2D.

**Parameters:**
  * PictureResRef - the name of the picture (a .bmp resref) or a Sprite2D object
  * DefaultResRef - an alternate bmp should the picture be nonexistent

**Return value:** N/A

**See also:** [Button_SetPicture](Button_SetPicture.md), [Button_SetPLT](Button_SetPLT.md), [Button_SetSprites](Button_SetSprites.md), [Button_SetPictureClipping](Button_SetPictureClipping.md), [Window_SetPicture](Window_SetPicture.md)

### `Button.SetPLT`

===== Button_SetPLT =====

**Metaclass Prototype:** SetPLT (PLTResRef, ColorDict[, type])

**Description:** Sets the Picture of a Button Control from a PLT file. 
Sets up the palette based on the colors contained in ColorDict, where 
the key is the stat coresponding to the color.

**Parameters:**
  * PLTResRef - the name of the picture (a .plt resref)
  * ColorDict - dictionary of up to 8 color stats mapped to indices in the global palette
  * type - the byte to use from the gradients:
    * 0 Body (robe or armour)
    * 1 Weapon    * 2 Shield
    * 3 Helmet

**Example:**

    import PaperDoll
    pc = GemRB.GameGetSelectedPCSingle ()
    stats = PaperDoll.ColorStatsFromPC (pc)
    Button.SetPLT (PaperDoll.GetActorPaperDoll (pc), stats)

**Return value:** N/A

**See also:** [Button_SetPicture](Button_SetPicture.md)

### `GemRB.GetSprite`

===== GetSprite =====

**Prototype:** GemRB.GetSprite (resref[, grad, cycle, frame, size])

**Description:** Return a Sprite2D for a given resref. If 
the supplied color gradient value is the default -1, then no palette change, 
if it is >=0, then it changes the 4-16 palette entries of the Sprite palette. Since it 
uses 12 colors palette, it has issues in PST.

**Parameters:**
  * resref - the name of the BAM animation (a .bam resref)
  * grad - the gradient number, (-1 is no gradient)
  * cycle, frame - the cycle and frame index of the picture in the bam
  * size - get the sprite dimensions instead

**Return value:** N/A

### `Button.SetAnimation`

===== Button_SetAnimation =====

**Metaclass Prototype:** SetAnimation (Animation[, Cycle, Flags, Cols])

**Description:**  Sets the animation of a Button from
a BAM file with optional cycle or a list of Sprite2D objects and a duration.
Optionally Flags can be used to specify the animation flags.

**Parameters:** 
  * GButton - the button
  * Animation - resref of the animation, or a list of Sprite2D  * Cycle - (optional) number of the cycle to use if using a BAM, otherwise the duration (in ms) required for the animation.
  * Flags - (optional) set the animation flags 
  * Cols - (optional) a list of Colors to apply as the palette

**Return value:** N/A

### `GemRB.ValidTarget`

===== ValidTarget =====

**Prototype:** GemRB.ValidTarget (PartyID, flags)

**Description:** Checks if an actor is valid for various purposes, like 
being visible, selectable, dead, etc.

**Parameters:** 
  * PartyID - party ID or global ID of the actor to check
  * flags   - bits to check against (see GameControlSetTargetMode)

**See also:** [GameControlSetTargetMode](GameControlSetTargetMode.md)

**Return value:** boolean

### `GemRB.VerbalConstant`

===== VerbalConstant =====

**Prototype:** GemRB.VerbalConstant (globalID, str)

**Description:**  Plays a Character's SoundSet entry.

**Parameters:** 
  * globalID - party ID or global ID of the actor to use
  * str - verbal constant index (0-100)

**Return value:** N/A

### `GemRB.PlaySound`

===== PlaySound =====

**Prototype:** GemRB.PlaySound (SoundResource[, channel, xpos, ypos, type])
**Prototype:** GemRB.PlaySound (DefSoundIndex[, channel])
**Prototype:** GemRB.PlaySound (None)

**Description:** Plays a sound identified by resource reference or 
defsound.2da index. If there is a single PC selected, then it will play the 
sound as if it was said by that PC (EAX).

**Parameters:**
  * SoundResource - a sound resref (the format could be raw pcm, wavc or  ogg; 8/16 bit; mono/stereo). Use the None python object to simply stop the previous sound.
  * DefSoundIndex - the sound index into defsound.2da
  * channel - the name of the channel the sound should be played on (optional, defaults to 'GUI'
  * xpos - x coordinate of the position where the sound should be played (optional)
  * ypos - y coordinate of the position where the sound should be played (optional)
  * type - defaults to 1, use 4 for speeches or other sounds that should stop the previous sounds (optional)

**Return value:** N/A

**See also:** [LoadMusicPL](LoadMusicPL.md)

### `GemRB.Quit`

===== Quit =====

**Prototype:** GemRB.Quit ()

**Description:** Quits GemRB immediately.

**Parameters:** N/A

**Return value:** N/A

**See also:** [QuitGame](QuitGame.md)

### `GemRB.LoadMusicPL`

===== LoadMusicPL =====

**Prototype:** GemRB.LoadMusicPL (MusicPlayListResource[, HardEnd])

**Description:** Loads and starts a Music PlayList.

**Parameters:**
  * MusicPlayListResource - a .mus resref
  * HardEnd - off by default, set to 1 to disable the fading at the end

**Return value:** N/A

**See also:** [SoftEndPL](SoftEndPL.md), [HardEndPL](HardEndPL.md)

### `GemRB.SoftEndPL`

===== SoftEndPL =====

**Prototype:** GemRB.SoftEndPL ()

**Description:** Ends the currently playing Music Playlist softly.

**Parameters:** N/A

**Return value:** N/A

**See also:** [HardEndPL](HardEndPL.md)

### `GemRB.HardEndPL`

===== HardEndPL =====

**Prototype:** GemRB.HardEndPL ()

**Description:** Ends a Music Playlist immediately.

**Parameters:** N/A

**Return value:** N/A

**See also:** [SoftEndPL](SoftEndPL.md)

### `GemRB.SetToken`

===== SetToken =====

**Prototype:** GemRB.SetToken(VariableName, Value)

**Description:** Set/Create a token to be replaced in StrRefs. QueryText() 
will use the actual value of the token when it encounters '<token>' 
substrings in a retrieved dialog.tlk entry. Some tokens are hardcoded and 
you can't affect QueryText() by setting them. Usage of those tokens should 
be avoided. The hardcoded token list:
  * FIGHTERTYPE  - always resolves to strref #10174
  * RACE         - always resolves to the race of the last speaker
  * GABBER       - always resolves to the longname of the last speaker
  * SIRMAAM      - strref #27473/#27475 depending on last speaker's gender
  * GIRLBOY      - strref #27477/#27476 depending on last speaker's gender
  * BROTHERSISTER- strref #27478/#27479 ...
  * LADYLORD     - strref #27481/#27480 ...
  * MALEFEMALE   - strref #27483/#27482 ...
  * HESHE        - strref #27485/#27484 ...
  * HISHER       - strref #27487/#27486 ...
  * HIMHER       - strref #27487/#27488 ...
  * MANWOMAN     - strref #27490/#27489 ...
  * PRO_*        - same as above with protagonist

**Parameters:**
  *  VariableName - the name of the variable (shorter than 32!)
  *  Value        - string or None, the value of the token

**Examples:**

    ClassTitle = CommonTables.ClassText.GetValue (Class, 'MIXED', GTV_REF)
    GemRB.SetToken ('CLASS', ClassTitle)
    # force an update of the string by refetching it
    TextArea.SetText (GemRB.GetString (16480))

**Return value:** N/A

**See also:** [GetToken](GetToken.md), [Control_QueryText](Control_QueryText.md), [Control_SetText](Control_SetText.md)

### `GemRB.SetVar`

===== SetVar =====

**Prototype:** GemRB.SetVar (VariableName, Value)

**Description:** Set a Variable of the Global Dictionary. This is an 
independent dictionary from the gamescript. It contains configuration 
variables, and provides a flexible interface between guiscript and the 
engine core. There are some reserved names that are referenced from the 
core, these are described in different places:
  * variable  : described in
  * PlayMode  - LoadGame
  * *Window   - HideGUI
  * *Position - HideGUI
  * Progress  - data_exchange

**Parameters:**
  * VariableName - the name of the variable (shorter than 32!)
  * Value        - numeric, the new value

**Return value:** N/A

**Examples:**

    GemRB.SetVar ('ActWinID', ActionsWindow.ID)
    GemRB.SetVar ('ActionsPosition', 4)

**See also:** [Control_SetVarAssoc](Control_SetVarAssoc.md), [SetToken](SetToken.md), [LoadGame](LoadGame.md), [HideGUI](HideGUI.md)

### `GemRB.GetGUIFlags`

===== GetGUIFlags =====

**Prototype:** GemRB.GetGUIFlags ()

**Description:** Returns current GUI flags. Works only when a game is loaded.

**Parameters:** N/A

**Return value:** integer (GS_ flag bits)

### `GemRB.GetToken`

===== GetToken =====

**Prototype:** GemRB.GetToken (VariableName)

**Description:** Get a Variable value from the Token Dictionary. Tokens are 
string values, used both by the game scripts and the GUI scripts.

**Parameters:**
  * VariableName - name of the variable (shorter than 32!)

**Return value:** string value of the token or None if it doesn't exist

**Examples:**

    TextArea.Append (GemRB.GetToken ('CHARNAME'))

The above example will add the protagonist's name to the TextArea (if the token was set correctly).

**See also:** [SetToken](SetToken.md), [Control_QueryText](Control_QueryText.md)

### `GemRB.GetVar`

===== GetVar =====

**Prototype:** GemRB.GetVar (VariableName)

**Description:** Get a Variable value from the Global Dictionary. Controls 
could be set up to be associated with such a variable. Even multiple 
controls could affect the same variable.

**Parameters:**
  * VariableName - name of the variable (shorter than 32!)

**Return value:** numeric, 0 if the variable doesn't exist

**Examples:**

    selected = GemRB.GetVar ('SelectedMovie')

**See also:** [SetVar](SetVar.md), [Control_SetVarAssoc](Control_SetVarAssoc.md)

### `GemRB.CheckVar`

===== CheckVar =====

**Prototype:** GemRB.CheckVar (VariableName, Context)

**Description:** Return (and output on terminal) the value of a Game 
Variable. It executes the CheckVariable gamescript function in the last 
actor's context, or, short of that, in the current area's context. If there 
is no running game, it terminates the script. 
GetGameVar('variable') is effectively the same as CheckVar('variable','GLOBAL').

**Parameters:**
  * VariableName - must be shorter than 32 bytes
  * Context      - must be exactly 6 bytes long
  * Special cases for Context: LOCALS, GLOBAL, MYAREA

**Return value:** numeric

**See also:** [GetGameVar](GetGameVar.md)

### `GemRB.SetGlobal`

===== SetGlobal =====

**Prototype:** GemRB.SetGlobal (VariableName, Context, Value)

**Description:** Sets a gamescript variable to the specified numeric value.

**Parameters:** 
  * VariableName - name of the variable
  * Context - LOCALS, GLOBALS, MYAREA or area specific
  * Value - value to set

**Return value:** N/A

**See also:** [SetVar](SetVar.md), [Control_SetVarAssoc](Control_SetVarAssoc.md), [SetToken](SetToken.md)

### `GemRB.GetGameVar`

===== GetGameVar =====

**Prototype:** GemRB.GetGameVar (VariableName)

**Description:** Get a Variable value from the Game Global Dictionary. This 
is what gamescripts know as GLOBAL variables. 

**Parameters:**
  * VariableName - name of the variable

**Return value:** numeric

**Examples:**

    Chapter = GemRB.GetGameVar ('chapter')

**See also:** [GetVar](GetVar.md), [GetToken](GetToken.md), [CheckVar](CheckVar.md)

### `GemRB.PlayMovie`

===== PlayMovie =====

**Prototype:** GemRB.PlayMovie (MOVResRef[, flag=0])

**Description:** Plays the named movie. Sets the configuration variable 
MOVResRef to 1. If flag was set to 1 it won't play the movie if the 
configuration variable was already set (saved in game ini).

**Parameters:**
  * MOVResRef - a .mve/.bik (or vlc compatible) resource reference.
  * flag:
      * 0 - only play the movie if it has never been played before
      * 1 - always play

**Return value:**
  * 0 - movie played
  * -1 - error occurred
  * 1 - movie skipped

**See also:** [SetVar](SetVar.md), [GetVar](GetVar.md)

### `GemRB.DumpActor`

===== DumpActor =====

**Prototype:** GemRB.DumpActor (globalID)

**Description:** Prints the character's debug dump

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** N/A

### `GemRB.SaveCharacter`

===== SaveCharacter =====

**Prototype:** GemRB.SaveCharacter (PartyID, filename)

**Description:** Saves (exports) the designated partymember into the Characters 
directory of the game. This character is importable later by a special 
CreatePlayer call.

**Parameters:**
  * PartyID  - the saved character's position in the party
  * filename - the filename of the character

**Return value:** N/A

**Examples:** 

    pc = GemRB.GameGetSelectedPCSingle ()
    GemRB.SaveCharacter (pc, ExportFileName)

The above example exports the currently selected character.

**See also:** [CreatePlayer](CreatePlayer.md)

### `GemRB.SaveConfig`

===== SaveConfig =====

**Prototype:** GemRB.SaveConfig ()

**Description:** Exports the game configuration to a file.

**Return value:** bool denoting success

### `GemRB.SaveGame`

===== SaveGame =====

**Prototype:** GemRB.SaveGame (savegame, description[, version, preview])
**Prototype:** GemRB.SaveGame (position[, version, preview])

**Description:** Saves the current game. If version is given, it will save 
to a specific SAV version.

**Parameters:**
  * position - the saved game's index; 0 and 1 are reserved
  * savegame - a save game python object (GetSaveGames)
  * description - the string that will also appear in the filename
  * version - an optional SAV version override
  * preview - an optional GSprite2D with an area screenshot

**Return value:** 0 on success

**Examples:** 

    GemRB.SaveGame (10, 'After meeting Dhall')

**See also:** [LoadGame](LoadGame.md), [SaveCharacter](SaveCharacter.md), [GetGamePreview](GetGamePreview.md)

### `GemRB.GetSaveGames`

===== GetSaveGames =====

**Prototype:** GemRB.GetSaveGameCount ()

**Description:** Returns a list of saved games.

**Return value:** python list

### `GemRB.DeleteSaveGame`

===== DeleteSaveGame =====

**Prototype:** GemRB.DeleteSaveGame (Slot)

**Description:** Deletes a saved game folder completely.

**Parameters:**
  * Slot - saved game object

**Return value:** N/A

**See also:** [GetSaveGames](GetSaveGames.md)

### `SaveGame.GetName`

===== SaveGame_GetName =====

**Prototype:** GemRB.SaveGame_GetName ()

**Metaclass Prototype:** GetName ()

**Description:**  Returns name of the saved game.

**Return value:** string/int

### `SaveGame.GetDate`

===== SaveGame_GetDate =====

**Prototype:** GemRB.SaveGame_GetDate ()

**Metaclass Prototype:** GetDate ()

**Description:** Returns date of the saved game.

**Return value:** string/int

### `SaveGame.GetGameDate`

===== SaveGame_GetGameDate =====

**Prototype:** GemRB.SaveGame_GetGameDate ()

**Metaclass Prototype:** GetGameDate ()

**Description:** Returns game date of the saved game.

**Return value:** string/int

### `SaveGame.GetSaveID`

===== SaveGame_GetSaveID =====

**Prototype:** GemRB.SaveGame_GetSaveID ()

**Metaclass Prototype:** GetSaveID ()

**Description:** Returns ID of the saved game.

**Return value:** string/int

### `SaveGame.GetPreview`

===== SaveGame_GetPreview =====

**Prototype:** GemRB.SaveGame_GetPreview ()

**Metaclass Prototype:** GetPreview ()

**Description:** Returns preview of the saved game.

**Return value:** string/int

### `SaveGame.GetPortrait`

===== SaveGame_GetPortrait =====

**Prototype:** GemRB.SaveGame_GetPortrait (save, index)

**Metaclass Prototype:** GetPortrait (index)

**Description:** Returns portrait of the saved game.

**Parameters:** 
  * save - save game object
  * index - portrait index

**Return value:** string/int

### `GemRB.GetGamePreview`

===== GetGamePreview =====

**Prototype:** GemRB.GetGamePreview ()

**Description:** Gets current game area preview.

**Return value:** python image object

### `GemRB.Roll`

===== Roll =====

**Prototype:** GemRB.Roll (Dice, Size, Add)

**Description:** Calls traditional dice roll calculation.

**Parameters:**
  * Dice - the number of the dice.
  * Size - the size of the die.
  * Add  - add this value directly to the sum

**Return value:** numeric

**Examples:** 

    dice = 3
    size = 5
    v = GemRB.Roll (dice, size, 3)

The above example generates a 3d5+3 number.

### `TextArea.ListResources`

===== TextArea_ListResources =====

**Metaclass Prototype:** ListResources (type [, flags])

**Description:** Lists the resources of 'type' as selectable options in the TextArea.

**Parameters:** 
  * type - one of CHR_PORTRAITS, CHR_SOUNDS, CHR_EXPORTS or CHR_SCRIPTS
  * flags:
    - for CHR_PORTRAITS chooses suffix: 0 'M', 1 'S', 2 'L'

**Return value:** list - the list of options added to the TextArea

### `TextArea.SetOptions`

===== TextArea_SetOptions =====

**Metaclass Prototype:** SetOptions (Options)

**Description:** Set the selectable options for the TextArea

**Parameters:** 
  * Options - python list of options

**Return value:** N/A

### `GemRB.GetPartySize`

===== GetPartySize =====

**Prototype:** GemRB.GetPartySize ()

**Description:** Returns the actual number of PCs (dead included). This 
command works only after a LoadGame().

**Parameters:** N/A

**Return value:** numeric (0-10)

**See also:** [LoadGame](LoadGame.md), [QuitGame](QuitGame.md), [GameSetPartySize](GameSetPartySize.md)

### `GemRB.GetGameTime`

===== GetGameTime =====

**Prototype:** GemRB.GetGameTime ()

**Description:** Returns current game time (seconds since start).

**Parameters:** N/A

**Return value:** numeric

**See also:** [GameGetPartyGold](GameGetPartyGold.md), [GetPartySize](GetPartySize.md)

### `GemRB.GameGetReputation`

===== GameGetReputation =====

**Prototype:** GemRB.GameGetReputation ()

**Description:** Returns current party's reputation.

**Parameters:** N/A

**Return value:** numeric

**See also:** [GetPlayerStat](GetPlayerStat.md), [GameSetReputation](GameSetReputation.md)

### `GemRB.GameSetReputation`

===== GameSetReputation =====

**Prototype:** GemRB.GameSetReputation (Reputation)

**Description:** Sets current party's reputation.

**Parameters:**
  * Reputation - amount to be set. It is divided by ten when displayed.

**Return value:** N/A

**See also:** [GameGetReputation](GameGetReputation.md), [IncreaseReputation](IncreaseReputation.md)

### `GemRB.IncreaseReputation`

===== IncreaseReputation =====

**Prototype:** GemRB.IncreaseReputation (Donation)

**Description:** Increases party's reputation based on Donation. (see reputatio.2da)

**Parameters:**
  * donation - gold spent to increase reputation. You have to change the
  party's gold separately.

**Return value:** Nonzero if the reputation has been increased. The amount
of increase is multiplied by ten.

**See also:** [GameGetReputation](GameGetReputation.md), [GameGetPartyGold](GameGetPartyGold.md), [GameSetPartyGold](GameSetPartyGold.md)

### `GemRB.GameGetPartyGold`

===== GameGetPartyGold =====

**Prototype:** GemRB.GameGetPartyGold ()

**Description:** Returns current party gold.

**Parameters:** N/A

**Return value:** numeric

**See also:** [GetPlayerStat](GetPlayerStat.md), [GameSetPartyGold](GameSetPartyGold.md)

### `GemRB.GameSetPartyGold`

===== GameSetPartyGold =====

**Prototype:** GemRB.GameSetPartyGold (Gold)

**Description:** Sets current party gold.

**Parameters:**
  * Gold - the target party gold amount
  * feedback - optional, off by default

**Return value:** N/A

**See also:** [GameGetPartyGold](GameGetPartyGold.md)

### `GemRB.GameGetFormation`

===== GameGetFormation =====

**Prototype:** GemRB.GameGetFormation ([Which])

**Description:** Returns current party formation. The formations are stored 
in the GemRB specific formatio.2da table. If Which was supplied, it returns 
one of the preset formations.

**Parameters:**
  * Which - optionally return a preset formation (index)

**Return value:** integer

**See also:** [GameSetFormation](GameSetFormation.md)

### `GemRB.GameSetFormation`

===== GameSetFormation =====

**Prototype:** GemRB.GameSetFormation (Formation[, Which])

**Description:** Sets party formation. If Which was supplied, it sets one 
of the preset formations.

**Parameters:**
  * Formation - the row index of formatio.2da
  * Which - the preset formation to use (0-4)

**Return value:** N/A

**See also:** [GameGetFormation](GameGetFormation.md)

### `GemRB.GetJournalSize`

===== GetJournalSize =====

**Prototype:** GemRB.GetJournalSize(chapter[, section])

**Description:** Returns the number of entries in the given section of 
journal. Please note that various engines implemented the chapter/sections 
at various degree. For example PST has none of these. Section will default 
to zero.

**Parameters:**
  * chapter - the chapter of the journal page
  * section - 0,1,2 or 4 - general, quest, solved quest or user notes.

**Return value:** numeric

**See also:** [GetJournalEntry](GetJournalEntry.md), [SetJournalEntry](SetJournalEntry.md)

### `GemRB.GetJournalEntry`

===== GetJournalEntry =====

**Prototype:** GemRB.GetJournalEntry (chapter, index[, section])

**Description:** Returns dictionary representing journal entry with given 
chapter, section and index. Section will default to zero.

**Parameters:**
  * chapter - the chapter of the journal entry
  * index - the index of the entry in the given section/chapter
  * section - the section of the journal to use

**Return value:** dictionary with the following fields:
  * 'Text'     - strref of the journal entry
  * 'GameTime' - time of entry
  * 'Section'  - same as the input parameter
  * 'Chapter'  - same as the input parameter

**See also:** [GetJournalSize](GetJournalSize.md), [SetJournalEntry](SetJournalEntry.md)

### `GemRB.SetJournalEntry`

===== SetJournalEntry =====

**Prototype:** GemRB.SetJournalEntry (strref[, section, chapter, feedback])

**Description:** Sets a journal journal entry with given chapter and section. 
If section was not given, then it will delete the entry. Chapter is 
optional, if it is omitted, then the current chapter will be used. If 
strref is -1, then it will delete the whole journal.

**Parameters:**
  * strref - strref of the journal entry
  * section - the section of the journal (only if the journal has sections)
  * chapter - the chapter of the journal entry
  * feedback - strref, optional different second half of the feedback message

**Return value:** N/A

**See also:** [GetJournalEntry](GetJournalEntry.md)

### `GemRB.GameIsBeastKnown`

===== GameIsBeastKnown =====

**Prototype:** GemRB.GameIsBeastKnown (index)

**Description:** Returns whether beast with given index is known to PCs. 
Works only in PST.

**Parameters:**
  * index - the beast's index as of beast.ini

**Return value:** boolean, 1 means beast is known.

**See also:** [GetINIBeastsKey](GetINIBeastsKey.md)

### `GemRB.GetINIPartyCount`

===== GetINIPartyCount =====

**Prototype:** GemRB.GetINIPartyCount ()

**Description:** Returns the Number of Parties defined in Party.ini. 
Works only in IWD2.

**Parameters:** N/A

**Return value:** the number of predefined parties in party.ini

**See also:** [GetINIPartyKey](GetINIPartyKey.md)

### `GemRB.GetINIQuestsKey`

===== GetINIQuestsKey =====

**Prototype:** GemRB.GetINIQuestsKey (Tag, Key, Default)

**Description:** Returns a Value from the quests.ini file. 
Works only in PST.

**Parameters:**
  * Tag - a section in the quests.ini file
  * Key - a field in the section
  * Default - default value in case the entry doesn't exist

**Return value:** string, the entry from the ini file

**See also:** [GetINIBeastsKey](GetINIBeastsKey.md)

### `GemRB.GetINIBeastsKey`

===== GetINIBeastsKey =====

**Prototype:** GemRB.GetINIBeastsKey (Tag, Key, Default)

**Description:** Returns a Value from the beast.ini file. 
Works only in PST.

**Parameters:**
  * Tag - a section in the beast.ini file
  * Key - a field in the section
  * Default - default value in case the entry doesn't exist

**Return value:** string, the entry from the ini file

**See also:** [GetINIQuestsKey](GetINIQuestsKey.md)

### `GemRB.GetINIPartyKey`

===== GetINIPartyKey =====

**Prototype:** GemRB.GetINIPartyKey(Tag, Key, Default)

**Description:** Returns a Value from the party.ini file. 
Works only in IWD2.

**Parameters:**
  * Tag - a section in the party.ini file
  * Key - a field in the section
  * Default - default value in case the entry doesn't exist

**Return value:** string, the entry from the ini file

**See also:** [GetINIPartyCount](GetINIPartyCount.md)

### `GemRB.CreatePlayer`

===== CreatePlayer =====

**Prototype:** GemRB.CreatePlayer (CREResRef, Slot [,Import, VersionOverride])

**Description:** Adds an actor (PC) to the current game. It works only 
after a LoadGame() was executed, and should be used before an EnterGame(). 
It is also used to import a .chr file as a PC. A new character will need 
additional SetPlayerStat() and FillPlayerInfo() calls to be a working 
character. 
Note: if the slot is already filled, it will delete that pc instead!

**Parameters:**
  * CREResRef - name of the creature to use, usually 'charbase'
  * Slot      - The player character's position in the party
  * Import    - Set it to 1 if you want to import a .chr instead of creating a new character
  * VersionOverride - Force CRE version of new actor.

**Return value:** the new player's index in the game structure

**Examples:**

    MyChar = GemRB.GetVar ('Slot')
    GemRB.CreatePlayer ('charbase', MyChar)

The above example will create a new player character in the slot selected
by the Slot variable.

    MyChar = GemRB.GetVar ('Slot')
    ImportName = 'avenger'
    GemRB.CreatePlayer (ImportName, MyChar, 1)

The above example would import avenger.chr into the slot selected by the 
Slot Variable. If it exists in the Characters directory of the game.

**See also:** [LoadGame](LoadGame.md), [EnterGame](EnterGame.md), [QuitGame](QuitGame.md), [FillPlayerInfo](FillPlayerInfo.md), [SetPlayerStat](SetPlayerStat.md)

### `GemRB.GetPlayerStates`

===== GetPlayerStates =====

**Prototype:** GemRB.GetPlayerStates (PartyID)

**Description:** Returns the active spell states on the player. The state 
descriptions are in the statdesc.2da file which comes with the original 
games. The values in the character array equal to the corresponding cycle 
number in states.bam. To reference statdesc.2da, subtract 65 from the 
values.

**Parameters:**
  * PartyID - the character's position in the party

**Return value:** a string whose letters are greater or equal ascii 65. 
Using the states.bam font, they will be drawn as the status icons.

**See also:** [GetPlayerName](GetPlayerName.md), [GetPlayerStat](GetPlayerStat.md)

### `GemRB.GetPlayerActionRow`

===== GetPlayerActionRow =====

**Prototype:** GemRB.GetPlayerActionRow (globalID)

**Description:** Returns the actor's action bar

**Parameters:**
  * globalID - the PC's position in the party (1 based)

**Return value:** tuple with individual action button data

### `GemRB.GetPlayerLevel`

===== GetPlayerLevel =====

**Prototype:** GemRB.GetPlayerLevel (globalID, class)

**Description:** Returns the actor's level in the specified class. Takes
dual-classing into account (inactive duals).

**Parameters:**
  * globalID - the PC's position in the party (1 based)
  * class - which level to query, see ie_stats.py

**Return value:** number

### `GemRB.GetPlayerName`

===== GetPlayerName =====

**Prototype:** GemRB.GetPlayerName (PartyID[, LongOrShort])

**Description:** Queries the player character's (script)name.

**Parameters:**
  * PartyID - the PC's position in the party (1 based)
  * LongOrShort - which name to query
    * -1: default name
    * 0: shortname
    * 1: longname
    * 2: scripting name

**Return value:** string

**See also:** [SetPlayerName](SetPlayerName.md), [GetPlayerStat](GetPlayerStat.md)

### `GemRB.SetPlayerName`

===== SetPlayerName =====

**Prototype:** GemRB.SetPlayerName(Slot, Name[, LongOrShort])

**Description:** Sets the player name. Each actor has 2 names, this 
command can set either or both.

**Parameters:**
  * Slot - numeric, the character's slot
  * Name - string, the name
  * LongOrShort - 0 (both), 1 (short), 2 (long)

**Return value:** N/A

**Examples:**

    GemRB.SetPlayerName (MyChar, GemRB.GetToken('CHARNAME'), 0)

In the above example we set the player's name to a previously set Token (global string).

**See also:** [Control_QueryText](Control_QueryText.md), [GetToken](GetToken.md)

### `GemRB.CreateString`

===== CreateString =====

**Prototype:** GemRB.CreateString (Strref, Text)

**Description:** Creates or updates a custom string.

**Parameters:**
  * Strref - string index to use
  * Text - string contents

**Return value:** the actual strref of the new string

### `GemRB.SetPlayerString`

===== SetPlayerString =====
Missing function already used in bg2 biography (cg uses a token)

**Prototype:** GemRB.SetPlayerString (PlayerSlot, StringSlot, StrRef)

**Description:** Sets one of the player character's verbal constants. 
Mostly useful for setting the biography.

**Parameters:**
  * PlayerSlot - party ID
  * StringSlot - verbal constant index (0-99)
  * StrRef - new string resref

**Return value:** N/A

### `GemRB.SetPlayerSound`

===== SetPlayerSound =====

**Prototype:** GemRB.SetPlayerSound (Slot, SoundFolder)

**Description:** Sets the player character's soundset.

**Parameters:**
  * Slot        - numeric, the character's slot
  * SoundFolder - string, a folder in Sounds (iwd2 style), or a filename (bg2 style)

**Return value:** N/A

**See also:** [GetPlayerSound](GetPlayerSound.md), [FillPlayerInfo](FillPlayerInfo.md), [SetPlayerString](SetPlayerString.md)

### `GemRB.GetPlayerSound`

===== GetPlayerSound =====

**Prototype:** GemRB.GetPlayerSound (Slot[, flags])

**Description:**  Gets the player character's sound set.

**Parameters:** 
  * Slot - party slot
  * flags - if set, the whole subpath will be returned for games with sound subfolders

**Return value:** string

**See also:** [SetPlayerSound](SetPlayerSound.md)

### `GemRB.GetSlotType`

===== GetSlotType =====

**Prototype:** GemRB.GetSlotType (idx[, PartyID])

**Description:** Returns dictionary of an itemslot type (slottype.2da).
Alternatively if idx is -1, returns the 'Count' of inventory items.

**Parameters:**
  * idx - a row number of slottype.2da
  * PartyID - optional actor ID for a richer dictionary

**Return value:** dictionary
  * 'Type'   - bitfield, The inventory slot's type.
  * 'ID'     - the gui button's controlID which belongs to this slot.
  * 'Tip'    - the tooltip resref for this slot.
  * 'ResRef' - the background .bam of the slot.
  * 'Flags'  - the slot flags.
  * 'Effects'- the slot effects.

**See also:** [Button_SetItemIcon](Button_SetItemIcon.md)

### `GemRB.GetPCStats`

===== GetPCStats =====

**Prototype:** GemRB.GetPCStats (PartyID)

**Description:** Returns dictionary of PC's performance stats.

**Parameters:**
  * PartyID - the PC's position in the party (1 based)

**Return value:** A Python dictionary containing the following items
  * 'BestKilledName'   - strref of killed creature with biggest XP
  * 'BestKilledXP'     - XP value of this creature
  * 'JoinDate'         - date joined the team
  * 'KillsChapterXP'   - total XP from kills gathered in this chapter
  * 'KillsChapterCount'- total number of kills in this chapter
  * 'KillsTotalXP'     - total XP from kills
  * 'KillsTotalCount'  - total number of kills
  * 'FavouriteSpell'   - spell used the most of the time
  * 'FavouriteWeapon'  - weapon bringing the most kill XP

**See also:** [GetPlayerStat](GetPlayerStat.md)

### `GemRB.GameSelectPC`

===== GameSelectPC =====

**Prototype:** GemRB.GameSelectPC (PartyID, Selected[, Flags = SELECT_NORMAL])

**Description:** Selects or deselects a PC. Note: some things use a 
different PC selection mechanism (dialogs and stores are not unified yet).

**Parameters:**
  * PartyID - the PC's position in the party, 0 means ALL
  * Selected - boolean
  * Flags - bitflags
    * SELECT_REPLACE - if set deselect all other actors
    * SELECT_QUIET - do not run SelectionHandler (no GUI feedback)

**Return value:** N/A

**Examples:**

    def SelectAllOnPress ():
      GemRB.GameSelectPC (0, 1)
      return

The above function is associated to the 'select all' button of the GUI screen.

**See also:** [GameIsPCSelected](GameIsPCSelected.md), [GameSelectPCSingle](GameSelectPCSingle.md), [GameGetSelectedPCSingle](GameGetSelectedPCSingle.md), [GameGetFirstSelectedPC](GameGetFirstSelectedPC.md)

### `GemRB.GameIsPCSelected`

===== GameIsPCSelected =====

**Prototype:** GemRB.GameIsPCSelected (Slot)

**Description:** Returns true if the PC is selected.

**Parameters:**
  * Slot - the PC's position in the party (1 based)

**Return value:** boolean, 1 if the PC is selected

**See also:** [GameSelectPC](GameSelectPC.md), [GameGetFirstSelectedPC](GameGetFirstSelectedPC.md)

### `GemRB.GameSelectPCSingle`

===== GameSelectPCSingle =====

**Prototype:** GemRB.GameSelectPCSingle (PartyID)

**Description:** Selects one PC in non-walk environment (i.e. in shops, 
inventory, ...).

**Parameters:**
  * PartyID - the PC's position in the party

**Return value:** N/A

**See also:** [GameSelectPC](GameSelectPC.md), [GameGetSelectedPCSingle](GameGetSelectedPCSingle.md)

### `GemRB.GameGetSelectedPCSingle`

===== GameGetSelectedPCSingle =====

**Prototype:** GemRB.GameGetSelectedPCSingle ()

**Description:** Returns currently active pc 
in non-walk environment (i.e. in shops, inventory, ...).

**Return value:** PartyID (1-10) or 0 if there is no such PC

**See also:** [GameSelectPC](GameSelectPC.md), [GameSelectPCSingle](GameSelectPCSingle.md)

### `GemRB.GameGetFirstSelectedPC`

===== GameGetFirstSelectedPC =====

**Prototype:** GemRB.GameGetFirstSelectedPC ()

**Description:** Returns index of the first selected PC or 0 if none.

**Parameters:** N/A

**Return value:** the first selected PC's position in the party (it will 
look in the original party order, thus the protagonist will be always 
first!)

**See also:** [GameSelectPC](GameSelectPC.md), [GameIsPCSelected](GameIsPCSelected.md), [GameGetFirstSelectedActor](GameGetFirstSelectedActor.md)

### `GemRB.GameGetFirstSelectedActor`

===== GameGetFirstSelectedActor =====

**Prototype:** GemRB.GameGetFirstSelectedActor ()

**Description:** Returns the global ID of the first selected actor, party ID if a pc or 0 if none.

**Return value:** int

**See also:** [GameGetFirstSelectedPC](GameGetFirstSelectedPC.md)

### `GemRB.GameSwapPCs`

===== GameSwapPCs =====

**Prototype:** GemRB.GameSwapPCs (PC1, PC2)

**Parameters:**
  * PC1 - party ID of the first PC
  * PC2 - party ID of the second PC

**Description:**  Swap the party order of PC1 with PC2.

**Return value:** None

### `GemRB.ActOnPC`

===== ActOnPC =====

**Prototype:** GemRB.ActOnPC (player)

**Description:** Targets the selected PC for an action (cast spell, attack,  ...)

**Parameters:**
  * player - the pc's party position (1-10)

**Return value:** N/A

**See also:** [ClearActions](ClearActions.md), [SetModalState](SetModalState.md), [SpellCast](SpellCast.md)

### `GemRB.GetPlayerPortrait`

===== GetPlayerPortrait =====

**Prototype:** GemRB.GetPlayerPortrait (Slot[, SmallOrLarge])

**Description:** Queries the player's portrait. To set the portrait of a 
new character you must use FillPlayerInfo().

**Parameters:**
  * Slot         - the PC's position in the party
  * SmallOrLarge - boolean, specify 1 if you want to get the large portrait

**Return value:** dict or None
  * Sprite - the player's portrait (image)
  * ResRef - the portrait's name (image resref)

**See also:** [FillPlayerInfo](FillPlayerInfo.md)

### `GemRB.GetPlayerString`

===== GetPlayerString =====

**Prototype:** GemRB.GetPlayerString (globalID, StringIndex)

**Description:** Returns the string reference of a Verbal Constant set in the player. 
The biography string is an example of such a string.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * StringIndex - the verbal constant's index

**Return value:** a string reference.

**See also:** [GetPlayerName](GetPlayerName.md), [GetPlayerStat](GetPlayerStat.md), [GetPlayerScript](GetPlayerScript.md)

**See also:** sndslot.ids, soundoff.ids (it is a bit unclear which one is it)

### `GemRB.GetPlayerStat`

===== GetPlayerStat =====

**Prototype:** GemRB.GetPlayerStat(globalID, StatID[, Base])

**Description:** Queries a stat of the player character. The stats are 
listed in ie_stats.py. For IWD2 skills, it takes all bonuses into account.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * StatID - stat index
  * Base - if set to 1, the function will return the base instead of the modified (current) value

**Return value:** numeric

**See also:** [SetPlayerStat](SetPlayerStat.md), [GetPlayerName](GetPlayerName.md), [GetPlayerStates](GetPlayerStates.md)

### `GemRB.SetPlayerStat`

===== SetPlayerStat =====

**Prototype:** GemRB.SetPlayerStat (globalID, ID, Value[, PCF])

**Description:** Sets a player character's base stat. The stats are listed 
in ie_stats.py.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * ID - Stat index
  * Value - New stat value
  * PCF - Set to 0 if you don't want the stat's post-change function to be ran

**Return value:** N/A

**Examples:** 

    PickedColor = ColorTable.GetValue (ColorIndex, GemRB.GetVar('Selected'))
    GemRB.SetPlayerStat (pc, IE_MAJOR_COLOR, PickedColor)

The above example sets the player's color just picked via the color customisation dialog. ColorTable holds the available colors.

**See also:** [GetPlayerStat](GetPlayerStat.md), [SetPlayerName](SetPlayerName.md), [ApplyEffect](ApplyEffect.md)

### `GemRB.GetPlayerScript`

===== GetPlayerScript =====

**Prototype:** GemRB.GetPlayerScript (globalID[, Index])

**Description:** Queries the player's script. If index is omitted, it will 
default to the class script slot (customisable by players).

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Index - script index (see scrlev.ids)

**Return value:** the player's script (.bcs or .baf resref)

**See also:** [SetPlayerScript](SetPlayerScript.md)

### `GemRB.SetPlayerScript`

===== SetPlayerScript =====

**Prototype:** GemRB.SetPlayerScript (globalID, ScriptName[, Index])

**Description:** Sets the player character's script. Normally only the class 
script is customisable via the GUI (used if Index is omitted).

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * ScriptName - the script resource
  * Index      - the script index (see scrlev.ids)

**Return value:** N/A

**See also:** [GetPlayerScript](GetPlayerScript.md)

### `GemRB.SetPlayerDialog`

===== SetPlayerDialog =====

**Prototype:** GemRB.SetPlayerDialog (globalID, Resource)

**Description:** Sets the dialog resource for a player.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Resource - the dialog resource

**Return value:** N/A

### `GemRB.FillPlayerInfo`

===== FillPlayerInfo =====

**Prototype:** GemRB.FillPlayerInfo (globalID[, Portrait1, Portrait2, clear=0])

**Description:** Fills basic character info that is not stored in stats. 
This command will generate an AnimationID for the character based on the 
avprefix.2da table, the character must have the stats referenced in the 
avprefix structure already set. It will also set the player's portraits if 
given. It will set the actor's area/position according to the 'PlayMode' 
variable and the Slot value (using the startpos.2da table). This command 
must be called once after a character was created and before EnterGame().

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Portrait1 - medium (or large) portrait
  * Portrait2 - small portrait
  * clear - clear all the quickslot/spell/item fields?

avprefix.2da is a gemrb specific table. Its first row contains the base animationID used for the actor. Its optional additional rows contain other table resrefs which refine the animationID by different player stats. The first row of these tables contain the stat which affects the animationID. The other rows assign cumulative values to the animationID. 

**For example:**
avprefix.2da
        RESOURCE
0       0x6000
1       avprefr
2       avprefg
3       avprefc

avprefr.2da
                RACE
TYPE            201
HUMAN           0
ELF             1
HALF_ELF        1
GNOME           4
HALFLING        3
DWARF           2
HALFORC         5

Based on the avatar's stat (201 == race) the animationID (0x6000) will be increased by the given values. For example an elf's animationID will be 0x6001. The animationID will be further modified by gender and class.

**Return value:** N/A

**Examples:**

    GemRB.FillPlayerInfo (MyChar, PortraitName + 'M', PortraitName + 'S')

**See also:** [LoadGame](LoadGame.md), [CreatePlayer](CreatePlayer.md), [SetPlayerStat](SetPlayerStat.md), [EnterGame](EnterGame.md)

### `Button.SetSpellIcon`



### `Button.SetItemIcon`

===== Button_SetItemIcon =====

**Metaclass Prototype:** SetItemIcon (ITMResRef[, Type, Tooltip, FunctionKey, ITM2ResRef, BAM3ResRef]])

**Description:** Sets Item icon image on a Button control.

**Parameters:**
  * ITMResRef                 - the name of the item (.itm resref)
  * Type                      - the icon's type
    * 0 - Inventory Icon1
    * 1 - Inventory Icon2
    * 2 - Description Icon (for BG)
    * 3 - No Icon (empty slot)
    * 4 - Activation Icon1
    * 5 - Activation Icon2
    * 6 - Item ability icon for first extended header
    * 7 - Item ability icon for second extended header
    * 8 - etc.
  * Tooltip  - if set to 1 or 2 (identified), the tooltip for the item will also be set
  * FunctionKey  - F-key to map to [1-12]
  * ITM2ResRef - if set, a second item to display in the icon. ITM2 is drawn first. The tooltip of ITM is used. Only valid for Type 4 and 5
  * BAM3ResRef - if set, a third image will be stacked on top of the others

**Return value:** N/A

**See also:** [Button_SetSpellIcon](Button_SetSpellIcon.md), [Button_SetActionIcon](Button_SetActionIcon.md)

### `GemRB.EnterStore`

===== EnterStore =====

**Prototype:** GemRB.EnterStore (StoreResRef)

**Description:** Loads a store, sets it as current and opens the window.

**Parameters:**
  * StoreResRef - the store's resource name

**Return value:** N/A

**See also:** [GetStore](GetStore.md), [GetStoreCure](GetStoreCure.md), [GetStoreDrink](GetStoreDrink.md), [LeaveStore](LeaveStore.md), [SetPurchasedAmount](SetPurchasedAmount.md)

### `GemRB.LeaveStore`

===== LeaveStore =====

**Prototype:** GemRB.LeaveStore ()

**Description:** Saves the current store to the Cache folder and removes it 
from memory. If there was no active store, this function causes a runtime 
error.

**Return value:** N/A

**See also:** [EnterStore](EnterStore.md), [GetStore](GetStore.md)

### `GemRB.LoadRighthandStore`

===== LoadRighthandStore =====

**Prototype:** GemRB.LoadRighthandStore (StoreResRef)

**Description:** Loads a secondary (right-hand) store.  Used for trading to/from
containers. The previous right-hand store, if any, is saved to cache.

**Parameters:**
  * StoreResRef - the store's resource name

**Return value:** N/A

**See also:** [CloseRighthandStore](CloseRighthandStore.md), [GetStore](GetStore.md), [GetStoreItem](GetStoreItem.md), [SetPurchasedAmount](SetPurchasedAmount.md)

### `GemRB.CloseRighthandStore`

===== CloseRighthandStore =====

**Prototype:** GemRB.CloseRighthandStore ()

**Description:** Unloads the current right-hand store and saves it to cache.
If there was no right-hand store opened, the function does nothing.

**Return value:** N/A

**See also:** [LoadRighthandStore](LoadRighthandStore.md)

### `GemRB.LeaveContainer`

===== LeaveContainer =====

**Prototype:** GemRB.LeaveContainer ()

**Description:** Closes the current container by calling 'CloseContainerWindow' 
in the next update cycle. You cannot call 'CloseContainerWindow' directly, 
because the core system needs to know if the container subwindow is still 
open. This function will also remove empty ground piles.

**Return value:** N/A

**See also:** [GetContainer](GetContainer.md), [GetContainerItem](GetContainerItem.md), [LeaveStore](LeaveStore.md)

### `GemRB.GetContainer`

===== GetContainer =====

**Prototype:** GemRB.GetContainer (PartyID[, autoselect])

**Description:** Gets the current container's type and other basic header 
information. The player is always the first selected player. If PartyID is 
0 then the default PC is the first multiselected PC. Autoselect will always 
select a groundpile. If there is no container at the feet of the PC 
autoselect will create the container.

**Parameters:**
  * PartyID    - the PC's position in the party
  * autoselect - is 1 if you call this function from a player inventory (so you select the pile at their feet)

**Return value:** dictionary
  * 'Type'      - the container's type, numeric (see IESDP)
  * 'ItemCount' - the number of items in the container

**See also:** [GetStore](GetStore.md), [GameGetFirstSelectedPC](GameGetFirstSelectedPC.md), [GetContainerItem](GetContainerItem.md)

### `GemRB.GetContainerItem`

===== GetContainerItem =====

**Prototype:** GemRB.GetContainerItem (PartyID, index)

**Description:** Returns the container item referenced by the index. If 
PartyID is 0 then the container was opened manually and should be the 
current container. If PartyID is not 0 then the container is autoselected 
and should be at the feet of the player.

**Parameters:**
  * PartyID - the PC's position in the party
  * index   - the item's index in the container

**Return value:** dictionary
  * 'ItemResRef' - the ResRef of the item
  * 'ItemName'   - the StrRef of the item's name (identified or not)
  * 'ItemDesc'   - the StrRef of the item's description (identified or not)
  * 'Usages0'    - The primary charges of the item (or the item's stack amount if the item is stackable).
  * 'Usages1'    - The secondary charges of the item.
  * 'Usages2'    - The tertiary charges of the item.
  * 'Flags'      - Item flags.

**See also:** [GetContainer](GetContainer.md), [GameGetFirstSelectedPC](GameGetFirstSelectedPC.md), [GetStoreItem](GetStoreItem.md)

### `GemRB.ChangeContainerItem`

===== ChangeContainerItem =====

**Prototype:** GemRB.ChangeContainerItem (PartyID, slot, action)

**Description:** Moves an item from PC's inventory into a container or vice 
versa. If PartyID is 0 then PC is the first selected PC and container is 
the current container. If PartyID is not 0 then the container is the pile 
at the feet of that PC.

**Parameters:**
  * PartyID - the PC's position in the party
  * slot    - the item's inventory or container slot
  * action
    * 0 - put item of PC into container
    * 1 - get item from container and put it in PC's inventory

**Return value:** N/A

**See also:** [GetContainer](GetContainer.md), [GetSlotItem](GetSlotItem.md)

### `GemRB.GetStore`

===== GetStore =====

**Prototype:** GemRB.GetStore ([righthand])

**Description:** Gets the basic header information of the current store and 
returns it in a dictionary.

**Parameters:**
  * righthand - set to non-zero to query the right-hand store (bag) instead

**Return value:** dictionary
  * 'StoreType'       - numeric (see IESDP)
  * 'StoreName'       - the StrRef of the store name
  * 'StoreDrinkCount' - the count of drinks served (tavern)
  * 'StoreCureCount'  - the count of cures served (temple)
  * 'StoreItemCount'  - the count of items sold, in case of PST the availability trigger is also checked
  * 'StoreCapacity'   - the capacity of the store
  * 'StoreOwner   '   - the ID of the owner of the store
  * 'StoreRoomPrices' - a four elements tuple, negative if the room type is unavailable
  * 'StoreButtons'    - a four elements tuple, possible actions
  * 'StoreFlags'      - the store flags if you ever need them, StoreButtons is a digested information, but you might have something else in mind based on these
  * 'TavernRumour'    - ResRef of tavern rumour dialog
  * 'TempleRumour'    - ResRef of temple rumour dialog
  * 'IDPrice'    - price for identification
  * 'Lore'    - lore requirement
  * 'Depreciation'    - price depreciation
  * 'SellMarkup'    - markup for selling
  * 'BuyMarkup'    - markup for buying
  * 'StealFailure'    - chance to succeed at stealing

**See also:** [EnterStore](EnterStore.md), [GetStoreCure](GetStoreCure.md), [GetStoreDrink](GetStoreDrink.md), [GetRumour](GetRumour.md)

### `GemRB.IsValidStoreItem`

===== IsValidStoreItem =====

**Prototype:** GemRB.IsValidStoreItem (PartyID, slot[, type])

**Description:** Returns if a pc's inventory item or a store item is valid 
for buying, selling, identifying or stealing. If Type is 1, then this is a 
 store item.

**Parameters:**
  * PartyID - the PC's position in the party
  * slot    - the item's inventory or store slot
  * type - which inventory to look at?
    * 0 - PC
    * 1 - store
    * 2 - right-hand store (bag)

**Return value:** bitfield
  * 1 - valid for buy
  * 2 - valid for sell
  * 4 - valid for identify
  * 8 - valid for steal
  * 0x40 - selected for buy or sell

**See also:** [EnterStore](EnterStore.md), [GetSlotItem](GetSlotItem.md), [GetStoreItem](GetStoreItem.md), [ChangeStoreItem](ChangeStoreItem.md)

### `GemRB.FindStoreItem`

===== FindStoreItem =====

**Prototype:** GemRB.FindStoreItem (resref)

**Description:** Returns the amount of the specified items in the open 
store. 0 is also returned for an infinite amount.

**Parameters:** 
  * resref - item resource

**Return value:** integer

### `GemRB.SetPurchasedAmount`

===== SetPurchasedAmount =====

**Prototype:** GemRB.SetPurchasedAmount (Index, Amount[, type])

**Description:** Sets the amount of purchased items of a type. If it is 0, 
then the item will be deselected from the purchase list. This function 
works only with an active store.

**Parameters:**
  * Index  - the store item's index
  * Amount - a numeric value not less than 0
  * type - set to non-zero to affect right-hand store (bag)

**Return value:** N/A

**See also:** [EnterStore](EnterStore.md), [LeaveStore](LeaveStore.md), [SetPurchasedAmount](SetPurchasedAmount.md)

### `GemRB.ChangeStoreItem`

===== ChangeStoreItem =====

**Prototype:** GemRB.ChangeStoreItem (PartyID, slot, action)

**Description:** Performs a buy, sell, identify or steal action. It has the 
same bit values as IsValidStoreItem. It can also toggle the selection of an item.
If a right-hand store is currently loaded, it will be acted upon instead of
the PC's inventory.

**Parameters:**
  * PartyID - the PC's position in the party
  * slot    - the item's inventory or store slot
  * action  - bitfield
    * 1 - buy
    * 2 - sell
    * 4 - identify
    * 8 - steal
    * Add 0x20000 for selection (in case of buy/sell only)

**Return value:**
  * 0 - failure
  * 2 - success

**See also:** [EnterStore](EnterStore.md), [GetSlotItem](GetSlotItem.md), [GetStoreItem](GetStoreItem.md), [IsValidStoreItem](IsValidStoreItem.md)

### `GemRB.GetStoreItem`

===== GetStoreItem =====

**Prototype:** GemRB.GetStoreItem (index[, righthand])

**Description:** Gets the item resref, price and other details of a store 
item referenced by the index. In case of PST stores the item's availability 
is also checked against the availability triggers.

**Parameters:**
  * index - the number of the item in the store list
  * righthand - set to non-zero to query the right-hand store (bag) instead

**Return value:** dictionary
  * 'ItemResRef' - the ResRef of the item
  * 'ItemName'   - the StrRef of the item's name (identified or not)
  * 'ItemDesc'   - the StrRef of the item's description (identified or not)
  * 'Price'      - the price of the item (subtract this from the party gold)
  * 'Amount'     - the amount of item in store (-1 means infinite)
  * 'Usages0'    - The primary charges of the item (or the item's stack amount if the item is stackable).
  * 'Usages1'    - The secondary charges of the item.
  * 'Usages2'    - The tertiary charges of the item.
  * 'Flags'      - Item flags.
  * 'Purchased'  - The count of purchased items of this type.

**See also:** [EnterStore](EnterStore.md), [GetStoreDrink](GetStoreDrink.md), [GetStoreCure](GetStoreCure.md), [GetStore](GetStore.md), [GetSlotItem](GetSlotItem.md)

### `GemRB.GetStoreDrink`

===== GetStoreDrink =====

**Prototype:** GemRB.GetStoreDrink (index)

**Description:** Gets the name, strength and price of a store drink 
referenced by the index.

**Parameters:**
  * index - the number of the drink in the store list

**Return value:** dictionary
  * 'DrinkName' - the StrRef of the drink name
  * 'Strength'  - the strength if the drink (affects rumour and intoxication)
  * 'Price'     - the price of the drink (subtract this from the party gold)

**See also:** [EnterStore](EnterStore.md), [GetStoreCure](GetStoreCure.md), [GetStore](GetStore.md)

### `GemRB.GetStoreCure`

===== GetStoreCure =====

**Prototype:** GemRB.GetStoreCure (index)

**Description:** Gets the spell resref, price and description of a store 
cure referenced by the index.

**Parameters:**
  * index - the number of the cure in the store list

**Return value:** dictionary
  * 'CureResRef'  - the ResRef of the cure spell
  * 'Description' - the StrRef of the spell's description
  * 'Price'       - the price of the spell (subtract this from the party gold)

**See also:** [EnterStore](EnterStore.md), [GetStoreDrink](GetStoreDrink.md), [GetStore](GetStore.md)

### `GemRB.ExecuteString`

===== ExecuteString =====

**Prototype:** GemRB.ExecuteString (String[, Slot])

**Description:** Executes an in-game script action. If a valid Slot (greater than 0) 
is specified, the actor in that Slot is used as the script context. Slot numbers 
[1-1000] are treated as portrait indices, while Slot numbers greater than 1000 are 
treated as global actor IDs. If no Slot is specified, the scriptable object (actor, 
container, door, etc.) currently under the cursor (if available) becomes the script 
context. If no valid object exists under the cursor, the current area script is used 
as the script context instead.

The script context determines which scriptable executes the action and its 
associated behavior. For example, LOCALS used by the action will be those of the 
object acting as the script context.

**Parameters:**
  * String - a gamescript action
  * Slot   - a player slot or global ID

**Return value:** N/A

**Examples:**

    GemRB.ExecuteString('ActionOverride([PC], Attack(NearestEnemyOf(Myself)) )')

The above example will force a player (most likely Player1) to attack an enemy, issuing the command as it would come from the current area's script. The current gametype must support the scripting action.


    GemRB.ExecuteString('Attack(NearestEnemyOf(Myself))', 2)

The above example will force Player2 to attack an enemy, as the example will run in that actor's script context.

**See also:** [EvaluateString](EvaluateString.md), gamescripts

### `GemRB.EvaluateString`

===== EvaluateString =====

**Prototype:** GemRB.EvaluateString (String[, quiet=False])

**Description:** Evaluates an ingame script trigger in the current area 
script context. It prints the result. The command is more useful from the 
ingame debug console than from scripts.

**Parameters:**
  * String - a gamescript trigger
  * quiet - set to True to skip printing the result

**Return value:** the trigger's return value

**Examples:**

GemRB.EvaluateString('HPPercentLT(Player1, 20)', True)

**See also:** [ExecuteString](ExecuteString.md)

### `GemRB.UpdateVolume`

===== UpdateVolume =====

**Prototype:** GemRB.UpdateVolume ([type])

**Description:** Updates volume on-the-fly.

**Parameters**:
  * type:
    * 1 - music
    * 2 - ambients
    * 3 - both, default

**Return value:** N/A

### `GemRB.ConsoleWindowLog`

ConsoleWindowLog(log_level)

Enable/Disable debug messages of log_level in the Console Window.

### `GemRB.ConsolidateLoot`

===== ConsolidateLoot =====

**Prototype:** GemRB.ConsolidateLoot ()

**Description:** Moves all visible loot piles under the selected actor, merges 
and sorts the items, then opens up the container window.

**Return value:** N/A

### `GemRB.GetCurrentArea`

===== GetCurrentArea =====

**Prototype:** GemRB.GetCurrentArea ()

**Description:** Returns the resref of the current area. It is the same as 
GetGameString(1). It works only after a LoadGame() was issued.

**Return value:** string, (ARE resref)

**See also:** [GetGameString](GetGameString.md)

### `GemRB.MoveToArea`

===== MoveToArea =====

**Prototype:** GemRB.MoveToArea (resref)

**Description:** Moves the selected actors to the named area.

**Parameters:**
  * resref - The name of the area.

**Return value:** N/A

**See also:** [GetCurrentArea](GetCurrentArea.md)

### `GemRB.GetMemorizableSpellsCount`

===== GetMemorizableSpellsCount =====

**Prototype:** GemRB.GetMemorizableSpellsCount (PartyID, SpellType, Level[, Bonus])

**Description:** Returns number of memorizable spells of given type and 
level in a player character's spellbook.

**Parameters:**
  * PartyID   - the PC's position in the party
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the memorized spell's level
  * Bonus     - whether querying the (wisdom) modified or the base value

**Return value:** numeric, -1 if the query is invalid (no spellcaster, bad spelltype, too high level).

**See also:** [SetMemorizableSpellsCount](SetMemorizableSpellsCount.md)

### `GemRB.SetMemorizableSpellsCount`

===== SetMemorizableSpellsCount =====

**Prototype:** GemRB.SetMemorizableSpellsCount (PartyID, Value, SpellType, Level)

**Description:** Sets number of memorizable spells of given type and level 
in a player character's spellbook.

**Parameters:**
  * PartyID   - the PC's position in the party
  * Value     - number of memorizable spells
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the memorized spell's level

**Return value:** N/A

**See also:** [GetMemorizableSpellsCount](GetMemorizableSpellsCount.md)

### `GemRB.CountSpells`

===== CountSpells =====

**Prototype:** GemRB.CountSpells (PartyID, SpellName[, SpellType=-1, Flag=0])

**Description:** Returns number of memorized spells of given name and type 
in PC's spellbook. If flag is set then spent spells are also count.

**Parameters:**
  * PartyID   - the PC's position in the party
  * SpellName - spell to count
  * SpellType:
    - -1 - any
    - 0 - priest
    - 1 - wizard
    - 2 - innate
  * Flag      - count depleted spells too?

**Return value:** integer

**See also:** [GetMemorizableSpellsCount](GetMemorizableSpellsCount.md)

### `GemRB.GetKnownSpellsCount`

===== GetKnownSpellsCount =====

**Prototype:** GemRB.GetKnownSpellsCount (PartyID, SpellType[, Level])

**Description:** Returns number of known spells of given type and level in 
a player character's spellbook. If Level isn't given, it will return the 
number of all spells of the given type.

**Parameters:**
  * PartyID   - the PC's position in the party
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the known spell's level (-1 for any level)

**Return value:** numeric

**See also:** [GetMemorizedSpellsCount](GetMemorizedSpellsCount.md), [GetKnownSpell](GetKnownSpell.md)

### `GemRB.GetKnownSpell`

===== GetKnownSpell =====

**Prototype:** GemRB.GetKnownSpell (PartyID, SpellType, Level, Index)

**Description:** Returns dictionary with specified known spell from PC's spellbook.

**Parameters:**
  * PartyID   - the PC's position in the party
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the memorized spell's level
  * Index     - the memorized spell's index

**Return value:** dictionary
  * 'SpellResRef' - The name of the spell (.spl resref)

**See also:** [GetMemorizedSpell](GetMemorizedSpell.md)

### `GemRB.GetMemorizedSpellsCount`

===== GetMemorizedSpellsCount =====

**Prototype:** GemRB.GetMemorizedSpellsCount (globalID, SpellType, Level, Castable)

**Description:** Returns number of spells of given type and level in 
selected character's memory. If level is negative then it returns the 
number of distinct spells memorised.

**Parameters:**
  * globalID  - party ID or global ID of the actor to use
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the memorized spell's level
  * Castable  - ignore depleted spells?

**Return value:** numeric

**See also:** [GetMemorizedSpell](GetMemorizedSpell.md), [GetKnownSpellsCount](GetKnownSpellsCount.md)

### `GemRB.GetMemorizedSpell`

===== GetMemorizedSpell =====

**Prototype:** GemRB.GetMemorizedSpell (PartyID, SpellType, Level, Index)

**Description:** Returns dict with specified memorized spell from PC's spellbook.

**Parameters:** 
  * PartyID   - the PC's position in the party
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the memorized spell's level
  * Index     - the memorized spell's index

**Return value:** dictionary
  * 'SpellResRef' - The name of the spell (.spl resref)
  * 'Flags'       - Is the spell castable, or already spent

**See also:** [GetMemorizedSpellsCount](GetMemorizedSpellsCount.md)

### `GemRB.GetSpell`

===== GetSpell =====

**Prototype:** GemRB.GetSpell (ResRef[, silent])

**Description:** Returns dictionary with the specified spell's data. If silent 
is set, nothing will be printed to the console.

**Parameters:**
  * ResRef - the resource reference of the spell.
  * silent - turn off verbose output.

**Return value:** dictionary
  * 'SpellName'       - strref of unidentified name.
  * 'SpellDesc'       - strref of unidentified description.
  * 'SpellbookIcon'   - the spell's icon (.bam resref)
  * 'SpellExclusion'  - the excluded schools and alignments
  * 'SpellDivine'     - this field tells divine magics apart
  * 'SpellSchool'     - the spell's school (primary type)
  * 'SpellType'       - the type of text that appears on spell dispelling
  * 'SpellLevel'      - the spell's level
  * 'Completion'      - the spell's completion sound
  * 'SpellTargetType' - the spell's target type
  * 'SpellSecondary'  - the spell's secondary type
  * 'HeaderFlags'     - the spell's header flags
  * 'NonHostile'      - is the spell considered hostile?
  * 'SpellResRef'     - the spell's resource reference
  * 'SpellLocation'   - the spell's header ability location

**See also:** [GetItem](GetItem.md), [Button_SetSpellIcon](Button_SetSpellIcon.md), spell_structure(IESDP)

### `GemRB.CheckSpecialSpell`

===== CheckSpecialSpell =====

**Prototype:** GemRB.CheckSpecialSpell (globalID, SpellResRef)

**Description:** Checks if an actor's spell is considered special (splspec.2da).

**Parameters:**
  * globalID - global or party ID of the actor to use
  * SpellResRef - spell resource to check

**Return value:** bitfield
  * 0 for normal ones
  * SP_IDENTIFY - any spell that cannot be cast from the menu
  * SP_SILENCE  - any spell that can be cast in silence
  * SP_SURGE    - any spell that cannot be cast during a wild surge
  * SP_NOCLONE  - any spell that shouldn't be copied to simulacra
  * SP_AREA     - any spell that requires their ability header targets changed to area (knock)
  * SP_DEAD     - any spell that can target dead actors despite its target type being 1 (pst)
  * SP_HEAL_ALL - any healing spell that is cast upon rest at more than one target (healing circle, mass cure)
  * SP_REST     - any spell that is cast upon rest if memorized

### `GemRB.GetSpelldataIndex`

===== GetSpelldataIndex =====

**Prototype:** GemRB.GetSpelldataIndex (globalID, SpellResRef, type)

**Description:** Returns the index of the spell in the spellbook's 
spellinfo structure.

**Parameters:**
  * globalID - global ID of the actor to use
  * SpellResRef - spell resource to check
  * type - spell(book) type (0 means any)

**Return value:** integer

### `GemRB.GetSpelldata`

===== GetSpelldata =====

**Prototype:** GemRB.GetSpelldata (globalID[, type])

**Description:** Returns resrefs of the spells in the spellbook's spellinfo structure.

**Parameters:**
  * globalID - global ID of the actor to use
  * type - spell(book) type (2047 means any)

**Return value:** tuple of uppercase spell resresfs

### `GemRB.LearnSpell`

===== LearnSpell =====

**Prototype:** GemRB.LearnSpell (PartyID, SpellResRef[, Flags, BookType, Level])

**Description:** Tries to learn the specified spell. Flags control xp 
granting, stat checks and feedback.

**Parameters:**
  * PartyID     - the PC's position in the party
  * SpellResRef - the spell's Resource Reference
  * Flags       - bitmap with the following bits (default is 0):
    * 1 - Give XP for learning (Level * 100)
    * 2 - Display message
    * 4 - Check for insufficient stats
    * 8 - Also memorize it
  * BookType - override which spellbook to use
  * Level - override at which level to learn it

**Return value:** integer, 0 on success, nonzero on failure (LSR_*).

**See also:** [MemorizeSpell](MemorizeSpell.md), [RemoveSpell](RemoveSpell.md)

### `GemRB.DispelEffect`

===== DispelEffect =====

**Prototype:** GemRB.DispelEffect (globalID, EffectName, Parameter2)

**Description:** Removes all effects from target whose opcode and second 
parameter matches the arguments.

**Parameters:** 
  * globalID  - party ID or global ID of the actor to use
  * EffectName - effect reference name (eg. 'State:Helpless')
  * Parameter2 - parameter2 of targeted effect

**Return value:** N/A

### `GemRB.RemoveEffects`

===== RemoveEffects =====

**Prototype:** GemRB.RemoveEffects (globalID, SpellResRef)

**Description:** Removes all effects created by the spell/item named SpellResRef. 
This is useful for removing class abilities (CLAB/HLA AP_* entries).

**Parameters:**
  * globalID  - party ID or global ID of the actor to use
  * SpellResRef - a spell or item resource reference (source of effects)

**Return value:** N/A

**See also:** [RemoveSpell](RemoveSpell.md), [RemoveItem](RemoveItem.md)

### `GemRB.RemoveSpell`

===== RemoveSpell =====

**Prototype:** GemRB.RemoveSpell (globalID, SpellType, Level, Index)
**Prototype:** GemRB.RemoveSpell (globalID, SpellResRef)

**Description:** Unlearns a specified known spell.

**Parameters:**
  * globalID  - party ID or global ID of the actor to use
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the known spell's level
  * Index     - the known spell's index
  * SpellResRef - spell resource reference to remove by

**Return value:** boolean, 1 on success

**See also:** [UnmemorizeSpell](UnmemorizeSpell.md), [GetKnownSpellsCount](GetKnownSpellsCount.md), [GetKnownSpell](GetKnownSpell.md), [LearnSpell](LearnSpell.md), [RemoveEffects](RemoveEffects.md)

### `GemRB.RemoveItem`

===== RemoveItem =====

**Prototype:** GemRB.RemoveItem (PartyID, Slot[, Count])

**Description:** Removes and destroys an item in an actor's inventory. This 
works even if the item is cursed or indestructible. If an item has charges 
it decreases the charge count instead.

**Parameters:**
  * PartyID - the PC's position in the party
  * Slot    - The inventory slot index of the item
  * Count   - the number of items

**Return value:** boolean, 1 on success

**See also:** [CreateItem](CreateItem.md)

### `GemRB.MemorizeSpell`

===== MemorizeSpell =====

**Prototype:** GemRB.MemorizeSpell (PartyID, SpellType, Level, Index[, Enabled])

**Description:** Memorizes specified known spell. If Enabled is set, the 
spell will be ready for use.

**Parameters:**
  * PartyID   - the PC's position in the party
  * SpellType - 0 - priest, 1 - wizard, 2 - innate
  * Level     - the known spell's level
  * Index     - the known spell's index
  * Enabled   - defaults to 0, which means the spell is depleted

**Return value:** boolean, 1 on success.

**See also:** [GetKnownSpell](GetKnownSpell.md), [UnmemorizeSpell](UnmemorizeSpell.md)

### `GemRB.UnmemorizeSpell`

===== UnmemorizeSpell =====

**Prototype:** GemRB.UnmemorizeSpell (PartyID, SpellType, Level, Index[, flags])

**Description:** Unmemorizes specified memorized spell. If flags are set, 
they will limit removal to a spell with specified depletion (and the same 
resref as the provided spell).

**Parameters:**
  * PartyID      - the PC's position in the party
  * SpellType    - 0 - priest, 1 - wizard, 2 - innate
  * Level        - the memorized spell's level
  * Index        - the memorized spell's index
  * flags        - optional, remove only an already depleted (1) or non-depleted (2) spell

**Return value:** boolean, 1 on success

**See also:** [MemorizeSpell](MemorizeSpell.md), [GetMemorizedSpellsCount](GetMemorizedSpellsCount.md), [GetMemorizedSpell](GetMemorizedSpell.md)

### `GemRB.GetInventoryInfo`

===== GetInventoryInfo =====

**Prototype:** GemRB.GetInventoryInfo (globalID)

**Description:** Returns several details about current slots in the specified actor's inventory

**Parameters:**
  * globalID - the actor's global ID or the PC's position in the party

**Return value:** dictionary
  * 'FistSlot'
  * 'MagicSlot' - The magic slot if a magic weapon was spawned, None othewise.
  * 'WeaponSlot' - The first melee slot.
  * 'UsedSlot' - The equipped slot, the fist slot if nothing is equipped.
  * 'HasEquippedAbilities' - Whether any inventory item is granting a usable ability

**See also:** [GetSlotItem](GetSlotItem.md), [GetItem](GetItem.md)

### `GemRB.GetSlotItem`

===== GetSlotItem =====

**Prototype:** GemRB.GetSlotItem (PartyID, slot[, translated])

**Description:** Returns dictionary with the specified actor's inventory 
slot data. Or the dragged item if globalID is 0. If translated is nonzero, 
the slot will not be looked up again.

**Parameters:**
  * PartyID   - the PC's position in the party
  * slot      - the item's inventory slot
  * translated - look up the slot again (useful for quickweapons)

**Return value:** dictionary
  * 'ItemResRef' - The name of the item (.itm resref)
  * 'Usages0' - The primary charges of the item (or the item's stack amount if the item is stackable).
  * 'Usages1' - The secondary charges of the item.
  * 'Usages2' - The tertiary charges of the item.
  * 'Flags'   - Item flags:
    * IE_INV_ITEM_IDENTIFIED = 1,   The item is identified.
    * IE_INV_ITEM_UNSTEALABLE = 2,  The item is unstealable.
    * IE_INV_ITEM_STOLEN = 4,       The item is stolen.
    * IE_INV_ITEM_UNDROPPABLE =8,   The item is undroppable.
    * IE_INV_ITEM_ACQUIRED = 0x10,  The item was recently moved.
    * IE_INV_ITEM_DESTRUCTIBLE = 0x20,  The item is removable (sellable or destructible).
    * IE_INV_ITEM_EQUIPPED = 0x40,  The item is currently equipped.
    * IE_INV_ITEM_STACKED = 0x80,   The item is a stacked item.
  * 'Header'  - Item's extended header assigned to the inventory slot (the
  ability to use). Only applicable to quickslots.
  * 'Slot'  - The same as the slot parameter.
  * 'LauncherSlot' - The slot of the launcher, if any, 0 otherwise.

**See also:** [GetItem](GetItem.md), [Button_SetItemIcon](Button_SetItemIcon.md), [ChangeItemFlag](ChangeItemFlag.md)

### `GemRB.ChangeItemFlag`

===== ChangeItemFlag =====

**Prototype:** GemRB.ChangeItemFlag (PartyID, slot, flags, mode)

**Description:** Changes the flags of an inventory slot. For example, 
identifies an item.

**Parameters:**
  * PartyID - the PC's position in the party (1 based)
  * slot    - inventory slot
  * flags   - a bitfield, same as the GetSlotItem flags
    * IE_INV_ITEM_IDENTIFIED    = 0x01 - the item is identified
    * IE_INV_ITEM_UNSTEALABLE   = 0x02 - the item is unstealable
    * IE_INV_ITEM_STOLEN        = 0x04 - the item is marked as stolen
    * IE_INV_ITEM_UNDROPPABLE   = 0x08 - the item is undroppable (dragitem fails)
    * IE_INV_ITEM_ACQUIRED      = 0x10 - the item was recently acquired
    * IE_INV_ITEM_DESTRUCTIBLE  = 0x20 - the item is removable
    * IE_INV_ITEM_EQUIPPED      = 0x40 - the item is equipped
    * IE_INV_ITEM_STACKED       = 0x80 - the item is a stacked item
  * mode    - binary operation type

**Return value:** Returns 0 if the item was not found, 1 otherwise.

**See also:** [GetSlotItem](GetSlotItem.md)

### `GemRB.CanUseItemType`

===== CanUseItemType =====

**Prototype:** GemRB.CanUseItemType (slottype, itemname[, actor, equipped])

**Description:** Checks the itemtype vs. slottype, and also checks the 
usability flags vs. actor's stats (alignment, class, race, kit etc.)

**Parameters:**
  * slottype    - the slot to check (See ie_slots.py)
  * itemname    - the resource reference of the item
  * actor       - the actor's PartyID (if 0, skips actor checks)
  * equipped    - whether the item is equipped (if so, don't consider disabled items to be unusable)

**Return value:** boolean

**See also:** [DropDraggedItem](DropDraggedItem.md), [UseItem](UseItem.md)

### `GemRB.GetSlots`

===== GetSlots =====

**Prototype:** GemRB.GetSlots (PartyID, SlotType[, Flag])

**Description:** Returns the tuple of slots of a PC matching the SlotType 
criteria.

**Parameters:**
  * PartyID - a PC
  * SlotType - bitfield, the inventory slot's type (32768 means inventory)
  * Flag (defaults to 1)
    * <0 - returns empty slots
    * 0  - returns all slots.
    * >0 - returns filled slots

**Return value:** tuple

**See also:** [GetSlotType](GetSlotType.md)

### `GemRB.FindItem`

===== FindItem =====

**Prototype:** GemRB.FindItem (globalID, itemname)

**Description:** Returns the slot number of the actor's item (or -1).

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * itemname - item resource reference

**Return value:** integer, -1 if not found

**See also:** [GetItem](GetItem.md), [GetSlots](GetSlots.md), [GetSlotType](GetSlotType.md)

### `GemRB.GetItem`

===== GetItem =====

**Prototype:** GemRB.GetItem (ResRef)

**Description:** Returns dictionary with the specified item's data.

**Parameters:**
  * ResRef - the resource reference of the item

**Return value:** dictionary
  * 'ItemName'           - strref of unidentified name.
  * 'ItemNameIdentified' - strref of identified name.
  * 'ItemDesc'           - strref of unidentified description.
  * 'ItemDescIdentified' - strref of identified description.
  * 'ItemIcon'           - the item's icon (.bam resref)
  * 'DescIcon'           - the description icon
  * 'BrokenItem'         - the replacement item (used for items with broken sounds)
  * 'MaxStackAmount'     - maximum stackable amount
  * 'Dialog'             - item dialog (.dlg resref)
  * 'DialogName'         - the item dialog name
  * 'Price'              - the base item price
  * 'Type'               - the item type (see itemtype.2da)
  * 'AnimationType'      - the item animation ID
  * 'Exclusion'          - the exclusion bit (used by eg. magic armor and rings of protection).
  * 'LoreToID'           - the required lore to identify the item
  * 'MaxCharge'          - the maximum amount of charges
  * 'Tooltips'           - the item tooltips
  * 'Locations'          - the item extended header's ability locations
  * 'Spell'              - the spell's strref if the item is a copyable scroll
  * 'UsabilityBitmask'   - class usability bitmask
  * 'KitUsability'       - kit usability bitmask
  * 'Function'           - returns special function
    * 0 - no special function
    * 1 - item is a copyable scroll (2nd header's 1st feature is 'Learn spell')
    * 2 - item is a drinkable potion 
    * 4 - item is a container
    * 8 - item has selectable abilities (headers)

**See also:** [GetSlotItem](GetSlotItem.md), [GetSpell](GetSpell.md), [Button_SetItemIcon](Button_SetItemIcon.md)

### `GemRB.DragItem`

===== DragItem =====

**Prototype:** GemRB.DragItem (PartyID, Slot, ResRef, [Count=0, Type])

**Description:** Start dragging specified item. If Count is given, it will 
try to split the item. If an  item is already dragged, it won't do 
anything. If Slot is negative, drag the actor's party portrait instead.

**Parameters:**
  * PartyID - the PC's position in the party
  * Slot    - actor index in game structure
  * ResRef  - item name (.itm resref)
  * Count   - stack size (0 means all)
  * Type    - if nonzero, drag from pile at actor's feet instead

**Return value:** N/A

**See also:** [DropDraggedItem](DropDraggedItem.md), [IsDraggingItem](IsDraggingItem.md)

### `GemRB.DropDraggedItem`

===== DropDraggedItem =====

**Prototype:** GemRB.DropDraggedItem (PartyID, Slot)

**Description:** Put currently dragged item to specified PC and slot. Stop 
dragging. Dropping the item in an invalid slot will result in 0. Partial 
success may happen if the item was dropped into a stack, but not all items 
were moved. The dragging status will be removed only after a complete 
success. Not all inventory slots may carry any type of item. The item could 
be dropped in an unspecified inventory slot, the ground, or an equippable 
slot fitting for the item.

**Parameters:**
  * PartyID - the actor's inparty index
  * Slot    - the Inventory Slot or special values:
    * -1 any equippable slot fitting for the item
    * -2 ground
    * -3 any empty inventory slot

**Return value:** integer, 0 (failure), 1 (partial success), 2 (success) or 3 (swapped item)

**See also:** [DragItem](DragItem.md), [IsDraggingItem](IsDraggingItem.md), [CanUseItemType](CanUseItemType.md)

### `GemRB.IsDraggingItem`

===== IsDraggingItem =====

**Prototype:** GemRB.IsDraggingItem ()

**Description:** Returns true if we are dragging some item.

**Parameters:** N/A

**Return value:** boolean

**See also:** [DragItem](DragItem.md), [DropDraggedItem](DropDraggedItem.md)

### `GemRB.GetSystemVariable`

===== GetSystemVariable =====

**Prototype:** GemRB.GetSystemVariable (Index)

**Description:** Returns the named Interface attribute.

**Parameters:**
  * Index could have the following values:
    * SV_BPP = 0 - bpp (color resolution)
    * SV_WIDTH = 1 - screen width
    * SV_HEIGHT = 2 - screen height
    * SV_GAMEPATH = 3 - game path
    * SV_TOUCH = 4 - are we using touch input mode?
    * SV_SAVEPATH = 5 - path to the parent of save/mpsave/bpsave dir
    * SV_INICONF = 6 - path to our copy of the game ini file
    * SV_UNHARDCODEDPATH = 7 - path to our unhardcoded/ dir

**Return value:** -1 if the index is invalid, otherwise the requested value.

**See also:** [GetGameString](GetGameString.md)

### `GemRB.CreateItem`

===== CreateItem =====

**Prototype:** GemRB.CreateItem (PartyID, ItemResRef, [SlotID, Charge0, Charge1, Charge2])

**Description:** Creates item in the inventory of the player character.

**Parameters:** 
  * PartyID    - the PC's position in the party
  * ItemResRef - the item's name (.itm resref)
  * SlotID     - Inventory Slot (-1 means any backpack slot)
  * Charge0-2  - the item's stack amount/charges

**Return value:** N/A

### `GemRB.GetAvatarsValue`

===== GetAvatarsValue =====

**Prototype:** GemRB.GetAvatarsValue (globalID, column)

**Description:** Returns an entry from the avatars.2da table, accounting 
for animation ID ranges.

**Parameters:** 
  * globalID - party ID or global ID of the actor to use
  * column - which armor level to use

**Return value:** string, bam resref

### `GemRB.SetMapAnimation`

===== SetMapAnimation =====

**Prototype:** GemRB.SetMapAnimation (X, Y, BAMresref[, flags, cycle, height])

**Description:** Creates an area animation. Used for PST Modron mazes.

**Parameters:** 
  * X, Y - map position to create at
  * BAMresref - bam animation to use
  * flags - drawing flags
  * cycle - select a different cycle to play
  * height - vertical offset 

**Return value:** N/A

### `GemRB.SetMapnote`

===== SetMapnote =====

**Prototype:** GemRB.SetMapnote(X, Y[, color, text])

**Description:** Adds or removes a mapnote to the current map (area).

**Parameters:**
  * X, Y - the position of the mapnote
  * color - the color index (0-7) of the note (in case of PST it is only 0 or 1)
  * text - string, the text of the note. If it's empty, the mapnote is removed.

**Return value:** N/A

**See also:** [Window_CreateMapControl](Window_CreateMapControl.md)

### `GemRB.SetMapDoor`

===== SetMapDoor =====

**Prototype:** GemRB.SetMapDoor (DoorName, State)

**Description:** Modifies a door's open state in the current area.

**Parameters:** 
  * DoorName - scripting name of the targe door
  * State - boolean, opened or closed

**Return value:** N/A

### `GemRB.SetMapExit`

===== SetMapExit =====

**Prototype:** GemRB.SetMapExit (ExitName[, NewArea, NewEntrance])

**Description:** Modifies the target of an exit in the current area. If no 
destination is given, then the exit will be disabled.

**Parameters:** 
  * ExitName - scripting name
  * NewArea - new exit target area
  * NewEntrance - target areas entrance to link to

**Return value:** N/A

### `GemRB.SetMapRegion`

===== SetMapRegion =====

**Prototype:** GemRB.SetMapRegion (TrapName[, trapscript])

**Description:** Enables or disables an infopoint in the current area.

**Parameters:** 
  * TrapName - scripting name
  * trapscript - new script to assign

**Return value:** N/A

### `GemRB.CreateCreature`

===== CreateCreature =====

**Prototype:** GemRB.CreateCreature (globalID, CreResRef[, posX, posY])

**Description:** Creates creature in the vicinity of the specified actor or 
at the specified point (takes precedence if both are specified).

**Parameters:** 
  * globalID - party ID or global ID of the actor to use
  * CreResRef  - the creature's name (.cre resref)
  * posX, posY - position to create at

**Return value:** global ID of the created creature

**See also:** [CreateItem](CreateItem.md)

### `GemRB.RevealArea`

===== RevealArea =====

**Prototype:** GemRB.RevealArea (x, y, radius, type)

**Description:** Reveals part of the area.

**Parameters:** 
  * x - x coordinate of the center point
  * y - y coordinate of the center point
  * radius - radius of the circle to explore
  * type - if positive will make the effect ignore blocked portions of the map

**Return value:** N/A

**See also:** [ExploreArea](ExploreArea.md)

### `GemRB.ExploreArea`

===== ExploreArea =====

**Prototype:** GemRB.ExploreArea ([explored=True])

**Description:** Explores or unexplores the whole area.

**Parameters:**
  * explored:
    * False - undo explore
    * True - explore
    * all other values give meaningless results

**Return value:** N/A

**See also:** [MoveToArea](MoveToArea.md), [RevealArea](RevealArea.md)

### `GemRB.GetRumour`

===== GetRumour =====

**Prototype:** GemRB.GetRumour (percent, DialogResRef)

**Description:** Gets a rumour string reference from a rumour dialog.

**Parameters:**
  * percent - chance of not returning -1
  * DialogResRef - a rumour dialog resource

**Return value:** a string reference

**See also:** [EnterStore](EnterStore.md), [GetStoreDrink](GetStoreDrink.md), [GetStore](GetStore.md)

### `GemRB.GamePause`

===== GamePause =====

**Prototype:** GemRB.GamePause (pause, quiet)

**Description:** Pauses or unpauses the current game or toggle whatever was 
set. This affects all ingame events, including: scripts, animations, 
movement. It doesn't affect the GUI.

**Parameters:**
  * pause  - int,
    * 0 = continue
    * 1 = pause
    * 2 = toggle pause
    * 3 = query state
  * quiet  - int bitfield,
    * 1 - no feedback
    * 2 - forced pause

**Return value:** the resulting paused state

### `GemRB.CheckFeatCondition`

===== CheckFeatCondition =====

**Prototype:** GemRB.CheckFeatCondition (partyslot, a_stat, a_value, b_stat, b_value, c_stat, c_value, d_stat, d_value[, a_op, b_op, c_op, d_op])

**Description:** Checks if a party character is eligible for a feat. The 
formula is: (stat[a]~a or stat[b]~b) and (stat[c]~c or stat[d]~d). Where ~ 
is a relational operator. If the operators are omitted, the default 
operator is >=.

**Parameters:**
  * partyslot - the characters position in the party
  * a_stat ... d_stat - stat IDs
  * a_value ... d_value - stat value limits
  * a_op ... d_op - operator to use for comparing x_stat to x_value:
    * 0: less or equals
    * 1: equals
    * 2: less than
    * 3: greater than
    * 4: greater or equals
    * 5: not equals

**Return value:** bool

**See also:** [GetPlayerStat](GetPlayerStat.md), [SetPlayerStat](SetPlayerStat.md)

### `GemRB.HasFeat`

===== HasFeat =====

**Prototype:** GemRB.HasFeat (globalID, feat)

**Description:** Returns the number of times this feat was taken if the 
actor has the passed feat id (from ie_feats.py).

**Parameters:** 
  * globalID - party ID or global ID of the actor to use
  * feat - feat index from ie_feats.py

**Return value:** number of feat levels

**See also:** [CheckFeatCondition](CheckFeatCondition.md)

### `GemRB.SetFeat`

===== SetFeat =====

**Prototype:** GemRB.SetFeat (globalID, feat, value)

**Description:** Sets a feat. Handles both boolean and numeric fields.

**Parameters:** 
  * globalID - party ID or global ID of the actor to use
  * feat - feat index from ie_feats.py
  * value - target feat value

**Return value:** N/A

**See also:** [HasFeat](HasFeat.md)

### `GemRB.GetMaxEncumbrance`

===== GetMaxEncumbrance =====

**Prototype:** GemRB.GetMaxEncumbrance (globalID)

**Description:** Returns the maximum weight the PC may carry before 
becoming encumbered.

**Parameters:** 
  * globalID - party ID or global ID of the actor to use

**Return value:** integer

### `GemRB.GetAbilityBonus`

===== GetAbilityBonus =====

**Prototype:** GemRB.GetAbilityBonus (stat, column, value[, ex])

**Description:** Returns ability based values from different .2da files.

**Parameters:**
  * stat   - a stat ID, like IE_STR
  * column - integer, the column index of the value in the .2da file:
    * **IE_STR:** 0 - To hit, 1 - Damage, 2 - Open doors, 3 - Weight allowance
    * **IE_INT:** 0 - learn spell, 1 - max spell level, 2 - max spell number on level
    * **IE_DEX:** 0 - reaction adjustment, 1 - missile,  2 - AC
    * **IE_CON:** 0 - normal hp, 1 - warrior hp, 2 - minimum hp roll, 3 - hp regen rate, 4 - fatigue
    * **IE_CHR:** 0 - reaction
    * **IE_LORE:** 0 - lore bonus (int+wis based)
    * **IE_REPUTATION:** 0 - reaction (chr+reputation based)
    * **IE_WIS:** 0 - percentile xp bonus
  * value - stat value to check with
  * ex - extra stat value to check with (used for extended strength)

**Return value:** -9999 if the parameters are illegal, otherwise the required bonus

**See also:** [SetPlayerStat](SetPlayerStat.md), [GetPlayerStat](GetPlayerStat.md), [Table_GetValue](Table_GetValue.md)

### `GemRB.LeaveParty`

===== LeaveParty =====

**Prototype:** GemRB.LeaveParty (globalID [, Dialog])

**Description:** Removes the character from the party and initiates dialog 
if demanded.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Dialog:
    * if set to 1, initiate the dialog.
    * if set to 2, execute 'SetLeavePartyDialogFile' and initiate dialog.

**Return value:** N/A

**See also:** [GetPartySize](GetPartySize.md)

### `Button.SetActionIcon`

===== Button_SetActionIcon =====

**Metaclass Prototype:** SetActionIcon (Dict, ActionIndex[, Function])

**Description:** Sets up an action button based on the guibtact table. 
The ActionIndex should be less than 34. This action will set the button's 
image, the tooltip and the push button event handler.

**Parameters:**
  * Dict - the environment you want to have access to
  * ActionIndex - the row number in the guibtact.2da file
  * Function - function key to assign
**Return value:** N/A

**See also:** [Button_SetSpellIcon](Button_SetSpellIcon.md), [Button_SetItemIcon](Button_SetItemIcon.md)

### `GemRB.HasResource`

===== HasResource =====

**Prototype:** GemRB.HasResource (ResRef, ResType[, silent])

**Description:** Returns true if the resource is accessible.

**Parameters:**
  * ResRef - the resource reference (8 characters filename)
  * ResType - the class ID of the resource
  * silent - if nonzero, don't give any output

**Return value:** boolean

### `Window.SetupEquipmentIcons`

===== Window_SetupEquipmentIcons =====

**Metaclass Prototype:** SetupEquipmentIcons (Dict, Slot[, Start, Offset])

**Description:** Sets up all 12 action buttons for a player character 
with the usable equipment functions. 
It also sets up the scroll buttons left and right if needed. 
If Start is supplied, it will skip the first few items.

**Parameters:**
  * Dict - the environment you want to have access to
  * Slot        - the player character's index in the party
  * Start       - start the equipment list from this value
  * Offset      - control ID offset to the first usable button

**Return value:** N/A

**See also:** [UseItem](UseItem.md)

### `GemRB.ClearActions`

===== ClearActions =====

**Prototype:** GemRB.ClearActions (globalID)

**Description:** Stops an actor's movement and any pending action.

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** N/A

### `GemRB.SetDefaultActions`

===== SetDefaultActions =====

**Prototype:** GemRB.SetDefaultActions (qslot, action1, action2, action3)

**Description:** Sets whether quick slots need an additional translation 
like in iwd2. Also sets up the first three default action types.

**Parameters:**
  * qslot     - bool
  * action1-3 - button codes (slots)

**Return value:** N/A

### `GemRB.SetupQuickSpell`

===== SetupQuickSpell =====

**Prototype:** GemRB.SetupQuickSpell (globalID, spellslot, spellindex, type)

**Description:** Set up a quick spell slot of a PC. It also returns the 
target type of the selected spell.

**Parameters:**
  * globalID - global ID of the actor to use
  * spellslot - quickspell slot to use
  * spellindex - spell to assign
  * type - spell(book) type (255 means any)

**Return value:** integer, target type constant — or None for actors with no quick slots

### `GemRB.SetupQuickSlot`

===== SetupQuickSlot =====

**Prototype:** GemRB.SetupQuickSlot (globalID, quickSlotID, actionID)

**Description:** Changes the action assigned to the specified action bar button.
It only changes it for the specified creature, so it does not use the class 
default any more. This is only used in iwd2.

**Parameters:**
  * globalID - the PC's position in the party (1 based) or global ID
  * quickSlotID - the quickslot (button) to set up (0-11) or -1 to revert all to class defaults
  * actionID - the actionbar action id to assign to this quickslot

**Return value:** N/A

**See also:** [SetupQuickItemSlot](SetupQuickItemSlot.md), [SetEquippedQuickSlot](SetEquippedQuickSlot.md)

### `GemRB.SetupQuickItemSlot`

===== SetupQuickItemSlot =====

**Prototype:** GemRB.SetupQuickItemSlot (PartyID, QuickSlotID, InventorySlot[, AbilityIndex=0, Translation=1])

**Description:** Sets up a quick item or weapon slot to point to a particular 
inventory slot. Also sets the used ability for that given quickslot. 
If the abilityindex is omitted, it will be assumed as 0. 
If the InventorySlot is -1, then it won't be assigned to the quickslot 
(this way you can alter the used Ability index only). 
If the QuickSlotID is 0, then it will try to find the quickslot/weaponslot 
by the InventorySlot, and assign the AbilityIndex to it. 
(Use this if you don't know the exact quick slot, or don't care to find it).

**Parameters:**
  * PartyID       - the PC's position in the party (1 based)
  * QuickSlotID   - the quickslot to set up
  * InventorySlot - the inventory slot assigned to this quickslot, this is
usually constant and taken care by the core
  * AbilityIndex  - the number of the item extended header to use with this quickslot
  * Translation   - whether the slot needs an extra lookup in slottypes.2da

**Return value:** N/A

**See also:** [GetEquippedQuickSlot](GetEquippedQuickSlot.md), [SetEquippedQuickSlot](SetEquippedQuickSlot.md)

### `GemRB.SetEquippedQuickSlot`

===== SetEquippedQuickSlot =====

**Prototype:** GemRB.SetEquippedQuickSlot (PartyID, QWeaponSlot[, ability])

**Description:** Sets the specified weapon slot as equipped weapon slot. 
Optionally sets the used ability.

**Parameters:**
  * PartyID     - the PC's position in the party (1 based)
  * QWeaponSlot - the quickslot to equip
  * ability     - optional integer, sets the used extended header

**Return value:** N/A

**See also:** [GetEquippedQuickSlot](GetEquippedQuickSlot.md), [SetupQuickItemSlot](SetupQuickItemSlot.md)

### `GemRB.GetEquippedQuickSlot`

===== GetEquippedQuickSlot =====

**Prototype:** GemRB.GetEquippedQuickSlot (PartyID[, NoTrans])

**Description:** Returns the quickweapon slot index or the inventory slot.

**Parameters:**
  * PartyID - the PC's position in the party (1 based)
  * NoTrans - which equipped slot to return?
    * 0 - return the inventory slot
    * 1 - return the quickweapon slot index

**Return value:** numeric

**See also:** [SetEquippedQuickSlot](SetEquippedQuickSlot.md), [GetEquippedAmmunition](GetEquippedAmmunition.md)

### `GemRB.GetEquippedAmmunition`

===== GetEquippedAmmunition =====

**Prototype:** GemRB.GetEquippedAmmunition (globalID)

**Description:** Returns the equipped ammunition slot, if any

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** If ammunition is equipped, the inventory slot, otherwise -1.

**See also:** [GetEquippedQuickSlot](GetEquippedQuickSlot.md)

### `GemRB.GetModalState`

===== GetModalState =====

**Prototype:** GemRB.GetModalState (globalID)

**Description:** Gets an actor's modal state. The modal states are listed 
in ie_modal.py.

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** state number

**See also:** [SetModalState](SetModalState.md)

### `GemRB.SetModalState`

===== SetModalState =====

**Prototype:** GemRB.SetModalState (globalID, Value[, spell])

**Description:** Sets an actor's modal state. The modal states are listed 
in ie_modal.py. If 'spell' is not given, it will set a default spell 
resource associated with the state.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Value - new modal state
  * Spell - the spell resource associated with the state

**Return value:** N/A

**Examples:** 

    GemRB.SetModalState (pc, MS_TURNUNDEAD)

The above example makes the player start the turn undead action.

**See also:** [SetPlayerStat](SetPlayerStat.md), [SetPlayerName](SetPlayerName.md)

### `GemRB.PrepareSpontaneousCast`

===== PrepareSpontaneousCast =====

**Prototype:** GemRB.PrepareSpontaneousCast (globalID, spellIndex, type, level, spellResRef)

**Description:** Depletes the memorised spell and replaces it with another 
(in memory). WARNING: useful only immediately before casting.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * spellIndex - current spell's index
  * type - spell's booktype
  * level - spell's level
  * spellResRef - replacement spell's resource reference

**Return value:** new spell's spellinfo index

### `GemRB.SpellCast`

===== SpellCast =====

**Prototype:** GemRB.SpellCast (PartyID, Type, Spell[, ResRef])

**Description:** Makes PartyID cast a spell of Type. This handles targeting 
and executes the appropriate scripting command.

**Parameters:**
  * PartyID - player character's index in the party
  * Type    - switch between casting modes:
    * spell(book) type bitfield (1-mage, 2-priest, 4-innate and iwd2 versions)
    * -1: don't cast, but reinit the GUI spell list
    * -2: cast from a quickspell slot
    * -3: cast directly, does not require the spell to be memorized
  * Spell   - spell's index in the memorised list
  * ResRef  - (optional) spell resref for type -3 casts

**Return value:** N/A

**See also:** [UseItem](UseItem.md)

### `GemRB.ApplySpell`

===== ApplySpell =====

**Prototype:** GemRB.ApplySpell (globalID, resref[, casterID])

**Description:** Applies a spell on the actor. 
This function can be used to add abilities that are stored as spells 
(eg. innates).

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * resref   - spell resource reference
  * casterID - global id of the desired caster or the index in the party

**Return value:** N/A

**See also:** [SpellCast](SpellCast.md), [ApplyEffect](ApplyEffect.md), [CountEffects](CountEffects.md)

### `GemRB.UseItem`

===== UseItem =====

**Prototype:** GemRB.UseItem (globalID, Slot, header[,forcetarget])

**Description:** Makes the actor try to use an item. 
If slot is non-negative, then header is the header of the item in the 'slot'. 
If slot is -1, then header is the index of the item functionality in the use item list. 
If slot is -2, then header is the quickslot index. 
This handles targeting and executes the appropriate scripting command.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * Slot     - item's inventory slot
  * header   - item index from the SetupEquipmentIcons list, an item may have multiple entries, because of multiple features
  * forcetarget - overrides Target number if set

**Return value:** N/A

**See also:** [CanUseItemType](CanUseItemType.md), [SpellCast](SpellCast.md), [Window_SetupEquipmentIcons](Window_SetupEquipmentIcons.md)

### `GemRB.SetGamma`

===== SetGamma =====

**Prototype:** GemRB.SetGamma (brightness, contrast)

**Description:** Adjusts brightness and contrast.

**Parameters:**
  * brightness - value must be 0 ... 40
  * contrast   - value must be 0 ... 5

**Return value:** N/A

**See also:** [SetFullScreen](SetFullScreen.md)

### `GemRB.SetMouseScrollSpeed`

===== SetMouseScrollSpeed =====

**Prototype:** GemRB.SetMouseScrollSpeed (speed)

**Description:** Adjusts the mouse scroll speed.

**Parameters:**
  * speed - defaults between 30 and 50

**Return value:** N/A

**See also:** [UpdateTooltipDelay](UpdateTooltipDelay.md)

### `GemRB.UpdateTooltipDelay`

===== UpdateTooltipDelay =====

**Prototype:** GemRB.UpdateTooltipDelay (time)

**Description:** Updates the tooltip delay as set by "Tooltips" in slider steps.


**See also:** [View_SetTooltip](View_SetTooltip.md), [SetMouseScrollSpeed](SetMouseScrollSpeed.md)

### `GemRB.SetFullScreen`

===== SetFullScreen =====

**Prototype:** GemRB.SetFullScreen (flag)

**Description:** Adjusts fullscreen mode.

**Parameters:**
  * flag:
    * -1 -  toggle fullscreen mode
    * 0 - set windowed mode
    * 1 - set fullscreen mode

**Return value:** N/A

**See also:** [SetGamma](SetGamma.md)

### `GemRB.RunRestScripts`

===== RunRestScripts =====

**Prototype:** GemRB.RunRestScripts ()

**Description:** Executes the party pre-rest scripts if any.

**Return value:** bool, true if a dream script ran Rest or RestParty.

### `GemRB.RestParty`

===== RestParty =====

**Prototype:** GemRB.RestParty (flags, movie, hp)

**Description:** Makes the party rest. It is possible to check various 
things that may forbid resting (hostile creatures, area flags, party 
scattered). It is possible to play a movie or dream too.

**Parameters:**
  * flags - which checks to run?
  * movie - a number, see restmov.2da
  * hp    - hit points healed, 0 means full healing

**Return value:** dict
  * Error: True if resting was prevented by one of the checks
  * ErrorMsg: a strref with a reason for the error
  * Cutscene: True if a cutscene needs to run

### `GemRB.ChargeSpells`

===== ChargeSpells =====

**Prototype:** GemRB.ChargeSpells (globalID)

**Description:** Recharges the actor's spells.

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** N/A

### `GemRB.HasSpecialItem`

===== HasSpecialItem =====

**Prototype:** GemRB.HasSpecialItem (globalID, itemtype, useup)

**Description:** Checks if the actor has an item, optionally depletes it.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * itemtype - see itemspec.2da (usually 1)
  * useup - destroy/remove a charge after use

**Return value:** bool

### `GemRB.HasSpecialSpell`

===== HasSpecialSpell =====

**Prototype:** GemRB.HasSpecialSpell (globalID, itemtype, useup)

**Description:** Checks if the actor has a spell, optionally depletes it.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * specialtype - see splspec.2da
  * useup - destroy/remove a charge after use

**Return value:** bool

### `GemRB.ApplyEffect`

===== ApplyEffect =====

**Prototype:** GemRB.ApplyEffect (globalID, opcode, param1, param2[, resref, resref2, resref3, source, timing])

**Description:** Creates a basic effect and applies it on the actor marked 
by globalID. 
This function cam be used to add stats that are stored in effect blocks.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * opcode   - the effect opcode name (for values see effects.ids)
  * param1   - parameter 1 for the opcode
  * param2   - parameter 2 for the opcode
  * resref   - (optional) resource reference to set in effect
  * resref2  - (optional) resource reference to set in the effect
  * resref3  - (optional) resource reference to set in the effect
  * source   - (optional) source to set in the effect
  * timing   - (optional) timing mode to set in the effect

**Return value:** N/A

**Examples:**

    for i in range(ProfCount-8):
      StatID = GemRB.GetTableValue (TmpTable, i+8, 0)
      Value = GemRB.GetVar ('Prof ' + str(i))
      if Value:
        GemRB.ApplyEffect (MyChar, 'Proficiency', Value, StatID)

The above example sets the weapon proficiencies in a bg2's CharGen9.py script.

**See also:** [SpellCast](SpellCast.md), [SetPlayerStat](SetPlayerStat.md), [GetPlayerStat](GetPlayerStat.md), [CountEffects](CountEffects.md)

### `GemRB.CountEffects`

===== CountEffects =====

**Prototype:** GemRB.CountEffects (globalID, opcode, param1, param2[, resref='', source=''])

**Description:** Counts how many matching effects are applied on the actor. 
If a parameter is set to -1, it will be ignored.
If a opcode is set to '', any opcode will be matched.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * opcode   - the effect opcode name (for values see effects.ids)
  * param1   - parameter 1 for the opcode
  * param2   - parameter 2 for the opcode
  * resref   - optional resource reference to match the effect
  * source   - optional resource reference to match the effect source

**Return value:** the count

**Examples:**

    res = GemRB.CountEffects (MyChar, 'HLA', -1, -1, AbilityName)

The above example returns how many HLA effects were applied on the character.

**See also:** [ApplyEffect](ApplyEffect.md)

### `GemRB.ModifyEffect`

===== ModifyEffect =====

**Prototype:** GemRB.ModifyEffects (PartyID, opcode, x, y)

**Description:** Changes/sets the target coordinates of the specified effect. 
This command is used for the farsight spell.

**Parameters:**
  * PartyID - the player character's index in the party
  * opcode  - the effect opcode (for values see effects.ids)
  * x       - target x coordinate
  * y       - target y coordinate

**Return value:** N/A

**See also:** [ApplyEffect](ApplyEffect.md), [CountEffects](CountEffects.md)

### `GemRB.GetEffects`

===== GetEffects =====

**Prototype:** GemRB.GetEffects (globalID, opcode)

**Description:** Returns a list of effects on the target matching opcode. Used for the contingency window.

**Parameters:**
  * globalID - the player character's index in the party
  * opcode  - the effect opcode (for values see effects.ids)

**Return value:** tuple of dicts with these keys derived from the effect:
  * Param1: first parameter
  * Param2: second parameter
  * Resource1
  * Resource2
  * Resource3
  * Spell1Icon: icon of the first resource if it is a spell
  * Spell2Icon: icon of the second resource if it is a spell
  * Spell3Icon: icon of the third resource if it is a spell

**See also:** [ApplyEffect](ApplyEffect.md), [CountEffects](CountEffects.md), [ModifyEffect](ModifyEffect.md)

### `GemRB.StealFailed`

===== StealFailed =====

**Prototype:** GemRB.StealFailed ()

**Description:** Sends the steal failed trigger (attacked) to the owner 
of the current store — the Sender of the StartStore action.

**Return value:** N/A

**See also:** [GetStore](GetStore.md), [EnterStore](EnterStore.md), [LeaveStore](LeaveStore.md), [GameGetSelectedPCSingle](GameGetSelectedPCSingle.md)

### `GemRB.DisplayString`

===== DisplayString =====

**Prototype:** GemRB.DisplayString (strref, color[, PartyID])

**Description:** Displays a string in the messagewindow using methods 
supplied by the core engine. The optional actor is the party ID of the 
character whose name will be displayed (as saying the string).

**Parameters:**
  * strref  - the tlk reference
  * color   - a hex packed RGB value
  * PartyID - if supplied, then the PC's name will be displayed too

**Return value:** N/A

**See also:** [Control_SetText](Control_SetText.md)

### `GemRB.GetCombatDetails`

===== GetCombatDetails =====

**Prototype:** GemRB.GetCombatDetails (pc, leftorright)

**Description:** Returns the current THAC0 and other data relating to the 
equipped weapon.

**Parameters:** 
  * pc - position in the party
  * leftorright - left or right hand weapon (main or offhand)

**Return value:** dict: 'ToHit', 'Flags', 'DamageBonus', 'Speed', 
'CriticalBonus', 'Style', 'Proficiency', 'Range', 'Enchantment', 'Slot', 
'APR', 'CriticalMultiplier', 'CriticalRange', 'ProfDmgBon', 'HitHeaderNumDice', 
'HitHeaderDiceSides', 'HitHeaderDiceBonus', 'LauncherDmgBon', 'WeaponStrBonus', 
'AC' (dict), 'ToHitStats' (dict), 'DamageOpcodes' (dict)

**See also:** [IsDualWielding](IsDualWielding.md)

### `GemRB.GetDamageReduction`

===== GetDamageReduction =====

**Prototype:** GemRB.GetDamageReduction (globalID, enchantment[, missile])

**Description:** returns the actor's damage reduction for the specified 
enchantment level and type. Used in iwd2. Can be cancelled by high 
weapon enchantment.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * enchantment - enchantment level (usually 0-5)
  * missile - look at missile reduction, not melee

**Return value:** integer, the amount of resisted damage

**See also:** [GetCombatDetails](GetCombatDetails.md)

### `GemRB.GetSpellFailure`

===== GetSpellFailure =====

**Prototype:** GemRB.GetSpellFailure (globalID[, divine])

**Description:** returns the arcane/divine spell failure in percent.

**Parameters:**
  * globalID - party ID or global ID of the actor to use
  * divine - return divine spell failure instead

**Return value:** dict, spell failure (Total, Armor, Shield)

### `GemRB.IsDualWielding`

===== IsDualWielding =====

**Prototype:** GemRB.IsDualWielding (globalID)

**Description:** 1 if the actor is dual wielding; 0 otherwise.

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** bool

**See also:** [GetCombatDetails](GetCombatDetails.md)

### `GemRB.GetSelectedSize`

===== GetSelectedSize =====

**Prototype:** GemRB.GetSelectedSize ()

**Description:** Returns the number of actors selected in the party.

**Return value:** int

**See also:** [GetSelectedActors](GetSelectedActors.md), [GetSelectedPCSingle](GetSelectedPCSingle.md)

### `GemRB.GetSelectedActors`

===== GetSelectedActors =====

**Prototype:** GemRB.GetSelectedActors ()

**Description:** Returns the global ids of selected actors in a tuple.

**Return value:** tuple of ints

**See also:** [GetSelectedSize](GetSelectedSize.md), [GetSelectedPCSingle](GetSelectedPCSingle.md)

### `GemRB.GetSpellCastOn`

===== GetSpellCastOn =====

**Prototype:** GemRB.GetSpellCastOn (pc)

**Description:** Returns the last spell cast on a party member.

**Parameters:**
  * pc - PartyID

**Return value:** resref

### `GemRB.SetTimer`

===== SetTimer =====

**Prototype:** GemRB.SetTimer (callback, interval[, repeats])

**Description:** Set callback to be called repeatedly at given interval. 
This is useful for things like running a twisted reactor.

**Parameters:**
  * callback - python function to run
  * interval - time interval in ticks
  * repeats - the number of times to repeat the action before expiring the timer

**Return value:** N/A

### `GemRB.SetupMaze`

===== SetupMaze =====

**Prototype:** GemRB.SetupMaze (x, y)

**Description:** Initializes a maze of size XxY. The dimensions shouldn't 
exceed the maximum possible maze size (8x8).

**Parameters:** 
  * x, y - dimensions

**Return value:** N/A

### `GemRB.SetMazeEntry`

===== SetMazeEntry =====

**Prototype:** GemRB.SetMazeEntry (entry, type, value)

**Description:** Sets a field in a maze entry. The entry index shouldn't 
exceed the maximum possible maze size (64).

**Parameters:** 
  * entry - index of entry to change
  * type - what sort of entry should it be?
    * ME_ACCESSED, ME_WALLS, ME_TRAP, ME_SPECIAL
  * value - what to set (meaning depends on type)

**Return value:** N/A

### `GemRB.SetMazeData`

===== SetMazeData =====

**Prototype:** GemRB.SetMazeData (field, value)

**Description:** Sets a field in the maze header.

**Parameters:** 
  * field - look at MH_* constants in maze_defs.py
  * value - target value

**Return value:** N/A

### `GemRB.GetMazeHeader`

===== GetMazeHeader =====

**Prototype:** GemRB.GetMazeHeader ()

**Description:** Returns the Maze header of Planescape Torment savegames.

**Return value:** dict

### `GemRB.GetMazeEntry`

===== GetMazeEntry =====

**Prototype:** GemRB.GetMazeEntry (entry)

**Description:** Returns a Maze entry from Planescape Torment savegames.

**Parameters:** 
  * entry - target entry (0-63; lesser than max maze size)

**Return value:** dict

### `GemRB.AddGameTypeHint`

===== AddGameTypeHint =====

**Prototype:** GemRB.AddGameTypeHint (type, weight[, flags=0])

**Description:** Asserts that GameType should be TYPE, with confidence WEIGHT. 
This is used by Autodetect.py scripts when GameType was set to 'auto'.

**Parameters:**
  * type - GameType (e.g. bg1, bg2, iwd, how, iwd2, pst and others)
  * weight - numeric, confidence that TYPE is correct. Standard games should use values <= 100, (eventual) new games based on the standard ones should use values above 100.
  * flags - numeric, not used now

**Return value:** N/A

### `GemRB.GetAreaInfo`

===== GetAreaInfo =====

**Prototype:** GemRB.GetAreaInfo ()

**Description:** Returns important values about the current area.

**Parameters:** N/A

**Return value:** dict with 'CurrentArea', 'PositionX', 'PositionY'

### `GemRB.Log`

===== Log =====

**Prototype:** GemRB.Log (log_level, owner, message)

**Description:** Log a message to GemRB's logging system.

**Parameters:**
  * log_level - integer log level (from GUIDefines.py)
    * LOG_NONE = -1
    * LOG_FATAL = 0
    * LOG_ERROR = 1
    * LOG_WARNING = 2
    * LOG_MESSAGE = 3
    * LOG_COMBAT = 4
    * LOG_DEBUG = 5
  * owner - name of the context or owner of the message
  * message - string to log

**Return value:** N/A

### `GemRB.SetFeature`

===== SetFeature =====

**Prototype:** GemRB.SetFeature (feature, value)

**Description:** Set GameType flag FEATURE to VALUE, either True or False.

**Parameters:**
  * FEATURE - GFFlags::xxx constant defined in GUIDefines.py and globals.h
  * VALUE - value to set the feature to. Either True or False

**Return value:** N/A

**Examples:**

    GemRB.SetFeature(GFFlags::ALL_STRINGS_TAGGED, True)

**See also:** [SetVar](SetVar.md)

### `GemRB.GetMultiClassPenalty`

===== GetMultiClassPenalty =====

**Prototype:** GemRB.GetMultiClassPenalty (globalID)

**Description:** Returns the experience penalty from unsynced classes.

**Parameters:**
  * globalID - party ID or global ID of the actor to use

**Return value:** integer

### `GemRB`

Module exposing GemRB data and engine internals

This module exposes to python GUIScripts GemRB engine data and internals. It's implemented in gemrb/plugins/GUIScript/GUIScript.cpp

### `GemRB.internal`

Internal module for GemRB metaclasses.

This module is only for implementing GUIClass.py.It's implemented in gemrb/plugins/GUIScript/GUIScript.cpp

