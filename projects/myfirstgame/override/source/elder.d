BEGIN ~ELDER~ 7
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
