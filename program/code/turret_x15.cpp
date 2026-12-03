// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x442f84 setDef, 153 B; GUESS name 0.3; supersedes turret_x14.cpp: the null test is written s == 0 ? 0 : copy, which gives retail jne/xor/jmp shape). Names are GUESSES (wa_turret_p.h).
// Takes the definition by id (findDef 0x443020), gives the shape and hulk names to SimTSShape, keeps a heap copy of the definition's string
// at def +0x24 (null stays null), copies the flag at def +0x2c, then calls 0x443094 (not written: GUESS name sub_443094).
#include "wa_turret_p.h"
#include <string.h>

void Turret::setDef(int id)
{
   defId = id;
   def = findDef(id);
   setShapeName(def->shapeName);
   setHulkName(def->hulkName);
   const char *s = def->str24;
   defString = (s == 0) ? 0 : strcpy(new char[strlen(s) + 1], s);
   flagFE1 = def->flag2c;
   sub_443094();
}
