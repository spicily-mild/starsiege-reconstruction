// Reconstruction (part d of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x47868c: executeVehicleScript; a copy of the functions of vehicle_p1.cpp, which holds the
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
WeaponData *sub_49839c(int id);            // 0x49839c (GUESS 0.3: the weapon data of a weapon id)
CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)
const char *componentTypeLabel(unsigned mask);   // 0x419278 (compType_p1.cpp; was int sub_419278(int mask, float a, float b, float c): retail reads only eax, the three floats are the stack arguments of Damage::addPart; headers H-003 2026-11-30)

// 0x47868c (retail name vehicleEvent__executeScript; callers pass an address of a script-name slot, see Vehicle::scr33c..): runs a vehicle event script on the server
// with the arguments that follow the name (argc counts the function name); 0 when the vehicle is not on the server or has no script of that name. (cdecl, variadic)
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...)
{
   if (!v->getManager()->isServer())
      return 0;
   va_list ap;
   va_start(ap, name);
   v->resolveScripts();
   const char *argv[16];
   const char *fn = *name;
   if (!fn)
      return 0;
   argv[0] = fn;
   for (int i = 1; i < argc; i++)
      argv[i] = va_arg(ap, const char *);
   return Console->execute(argc, argv, 0);
}

