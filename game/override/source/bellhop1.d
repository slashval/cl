BEGIN ~BELLHOP1~ 7

IF ~True()~ THEN BEGIN 0
  SAY #161 /* ~Can I help you?~ */
  IF ~~ THEN REPLY #162 /* ~[Ask about the breakfast menu]~ */ GOTO 1
  IF ~~ THEN REPLY #163 /* ~[Ask for a black coffee to go]~ */ EXIT
  IF ~~ THEN REPLY #164 /* ~[Ask who that kid sitting there is]~ */ EXIT
END

IF ~~ THEN BEGIN 1
  SAY #165 /* ~"Uh, it's right in front of you"~ */
  IF ~~ THEN REPLY #166 /* ~Goodbye.~ */ JOURNAL #168 EXIT
END
