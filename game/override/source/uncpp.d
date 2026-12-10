BEGIN ~UNCPP~ 7

IF ~Global("uncpp_met","GLOBAL",0)~ THEN BEGIN 0
  SAY #143 /* ~Hey nephews, it's me Unkee. What are you boys doing in this podunk backwater town?~ */
  IF ~~ THEN REPLY #144 /* ~Go fuck yourself.~ */ DO ~SetGlobal("uncpp_met","GLOBAL",1)~ JOURNAL #146 GOTO 2
  IF ~~ THEN REPLY #145 /* ~Breakfast?~ */ GOTO 0
  IF ~~ THEN REPLY #147 /* ~Adios muchachos, ciao, see ya.~ */ EXIT
END

IF ~Global("uncpp_met","GLOBAL",1)~ THEN BEGIN 1
  SAY #151 /* ~I could eat... HUmans...~ */
  IF ~~ THEN REPLY #152 /* ~Oh no don't eat us we're brothers~ */ EXIT
END

IF ~~ THEN BEGIN 2
  SAY #148 /* ~I am sad, I will cry now. (He begins to sob unccontrollably and piss his pants)~ */
  IF ~~ THEN REPLY #150 /* ~Aw, don't cry, it makes you look really bad. ~ */ GOTO 3
  IF ~~ THEN REPLY #149 /* ~Ew, gross.~ */ EXIT
END

IF ~~ THEN BEGIN 3
  SAY #133 /* ~New dialog state.~ */
  IF ~~ THEN REPLY #120 /* ~Farewell.~ */ EXIT
END
