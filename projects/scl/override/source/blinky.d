BEGIN ~BLINKY~ 7

IF ~Global("blinky_met","GLOBAL",0)~ THEN BEGIN 0
  SAY #160 /* ~You two look like you've been driving all night. Hhhhhhgggg~ */
  IF ~~ THEN REPLY #154 /* ~Who's asking?~ */ DO ~SetGlobal("blinky_met","GLOBAL",1)~ GOTO 1
  IF ~~ THEN REPLY #119 /* ~Just passing through.~ */ EXIT
  IF ~~ THEN REPLY #155 /* ~How did you just speak to me just now?~ */ GOTO 2
END

IF ~Global("blinky_met","GLOBAL",1)~ THEN BEGIN 1
  SAY #156 /* ~Someone who keeps an eye on this town.~ */
  IF ~~ THEN REPLY #157 /* ~Good to know.~ */ EXIT
END

IF ~~ THEN BEGIN 2
  SAY #158 /* ~Butts forever, butts are king, don't regret.~ */
  IF ~~ THEN REPLY #159 /* ~Sal. Utash.~ */ EXIT
END
