// Reconstruction (part x2 of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x47a090: clearAmmo; a copy of the functions of vehicle_p1.cpp, which holds the
// file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simPreLoadManager.h"

// the vehicle lab compares limits rounded to a tenth (GUESS name; the constants 0.05, 10 and 0.1 are in retail's code segment after each function). Retail
// shows it as a macro: an inline function copies a float argument taken through a call result into a stack temporary, retail's code does not.
#define tenth(x) ((int)(((x) + 0.05f) * 10.0f) * 0.1L)
WeaponData *findWeaponData(int id);            // 0x49839c (was the stand-in sub_49839c, 2026-12-04; free function of weaponArray_p4.cpp)
CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)
const char *componentTypeLabel(unsigned mask);   // 0x419278 (compType_p1.cpp; was int sub_419278(int mask, float a, float b, float c): retail reads only eax, the three floats are the stack arguments of Damage::addPart; headers H-003 2026-11-30)
// 0x4782a4 (GUESS name Vehicle::findScriptFn): looks for the script function "<prefix>::<fn>" (the object's own name), then "<name338>::<fn>", then <fn> itself, and
// stores a copy of the first name the console knows in *out (0 when none). (The two "::" literals sit twice in retail: the compiler does not merge them.)
void Vehicle::findScriptFn(const char *fn, const char *prefix, char **out)
{
   char buf[256];
   *out = 0;
   if (prefix)
   {
      strcpy(buf, prefix);
      strcat(buf, "::");
      strcat(buf, fn);
      if (Console->isFunction(buf))
         *out = strnew(buf);
   }
   if (*out == 0 && name338)
   {
      strcpy(buf, name338);
      strcat(buf, "::");
      strcat(buf, fn);
      if (Console->isFunction(buf))
         *out = strnew(buf);
   }
   if (*out == 0)
      if (Console->isFunction(fn))
         *out = strnew(fn);
}
