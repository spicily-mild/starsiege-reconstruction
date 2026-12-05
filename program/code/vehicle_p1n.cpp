// Reconstruction (part n of the Vehicle file A tail, Starsiege-only; retail 1.000 0x4782a4-0x47868c: findScriptFn, resolveScripts; a copy of the functions of
// vehicle_p1.cpp, which holds the file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h). One part for both:
// findScriptFn's "::" literals end mid-dword unless the next function's literals follow (O3).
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

// 0x4784a8 (GUESS name Vehicle::resolveScripts; the retail tables call it fire_vehicleScriptCallback): looks up the script functions of the vehicle events
// (vehicle::onAdd ... vehicle::onAction; each is searched under the object's name first, see findScriptFn) the first time it is needed, or always in a mission
// that has started; the names found before are freed first
void Vehicle::resolveScripts()
{
   if (unk6c5b04 || scriptsPending)
   {
      delete [] scr33c;
      delete [] scr340;
      delete [] scr344;
      delete [] scr348;
      delete [] scr34c;
      delete [] scr350;
      delete [] scr35c;
      delete [] scr360;
      delete [] scr354;
      delete [] scr358;
      delete [] scr368;
      delete [] scr36c;
      delete [] scr370;
      const char *n = getName();
      findScriptFn("vehicle::onAdd", n, &scr33c);
      findScriptFn("vehicle::onAttacked", n, &scr340);
      findScriptFn("vehicle::onEnabled", n, &scr344);
      findScriptFn("vehicle::onDisabled", n, &scr348);
      findScriptFn("vehicle::onDestroyed", n, &scr34c);
      findScriptFn("vehicle::onArrived", n, &scr350);
      findScriptFn("vehicle::onScan", n, &scr35c);
      findScriptFn("vehicle::onSpot", n, &scr360);
      findScriptFn("vehicle::onNewLeader", n, &scr354);
      findScriptFn("vehicle::onNewTarget", n, &scr358);
      findScriptFn("vehicle::onTargeted", n, &scr368);
      findScriptFn("vehicle::onMessage", n, &scr36c);
      findScriptFn("vehicle::onAction", n, &scr370);
      scriptsPending = 0;
   }
}

