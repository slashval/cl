BEGIN ~NPC01~ 7

IF ~True()~ THEN BEGIN 0
  SAY #123 /* ~Hey brothers, it's me: Uncle Bobby, your favorite side character. How may I assist you on this fine November morning?~ */
  IF ~~ THEN REPLY #124 /* ~What the crap are you talkin about, unc?~ */ GOTO 1
  IF ~~ THEN REPLY #125 /* ~Come on, Sammy... We don't need this.~ */ EXIT
  IF ~~ THEN REPLY #128 /* ~Let's talk about something else.~ */ GOTO 2
END

IF ~~ THEN BEGIN 1
  SAY #126 /* ~I fear that I do not know, please unlock the full version of Supernatural: Chrome Lamented to find out more!~ */
  IF ~~ THEN REPLY #127 /* ~Okay.~ */ EXIT
END

IF ~~ THEN BEGIN 2
  SAY #129 /* ~Okay, what would you like to talk about?~ */
  IF ~~ THEN REPLY #132 /* ~I want to know more about thing A.~ */ GOTO 3
  IF ~~ THEN REPLY #135 /* ~I wnt to know more about thing B.~ */ GOTO 4
  IF ~~ THEN REPLY #120 /* ~Farewell.~ */ EXIT
END

IF ~~ THEN BEGIN 3
  SAY #137 /* ~Here is what you want to know about thing A.~ */
  IF ~~ THEN REPLY #120 /* ~Farewell.~ */ EXIT
END

IF ~~ THEN BEGIN 4
  SAY #136 /* ~Here is what you want to know bout thing B.~ */
  IF ~~ THEN REPLY #120 /* ~Farewell.~ */ EXIT
END
