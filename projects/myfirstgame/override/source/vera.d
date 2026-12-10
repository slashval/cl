BEGIN ~VERA~ 7
IF ~True()~ THEN BEGIN 0
  SAY ~Need potions or a lantern before heading north into the Sunken Vault?~
  IF ~~ THEN REPLY ~Show me what you have for sale.~ DO ~StartStore("verasto",LastTalkedToBy)~ EXIT
  IF ~~ THEN REPLY ~Just browsing, thank you.~ EXIT
END
