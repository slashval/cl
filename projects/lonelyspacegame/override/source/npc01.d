BEGIN ~NPC01~ 7

IF ~True()~ THEN BEGIN 0
  SAY #123 /* ~Wow, you're so small! I'm so big, and you're so small!~ */
  IF ~~ THEN REPLY #124 /* ~That's right, you're humongous.~ */ GOTO 1
  IF ~~ THEN REPLY #121 /* ~Bogus! You're not that big. I've seen bigger...~ */ GOTO 2
  IF ~~ THEN REPLY #130 /* ~I'm leaving to go J off into my brothers B.~ */ EXIT
END

IF ~~ THEN BEGIN 1
  SAY #125 /* ~I appreciate the sentimenet stranger. I will now have to kill you.~ */
  IF ~~ THEN REPLY #129 /* ~I accept your imminent killing of mine self.~ */ EXIT
END

IF ~~ THEN BEGIN 2
  SAY #127 /* ~Fuck you, pissboy!~ */
  IF ~~ THEN REPLY #128 /* ~I don't appreciate the coarse language, but I have no choice but toto yield.~ */ EXIT
END
