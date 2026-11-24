// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x4504cc-0x4507bc: fnLookup, fnResolve). A contiguous run of the exact functions of staticShape_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see staticShape_p.h). Their literals start mid-dword (harness: mid-dword _DATA, docs/HARNESS.md).
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x4504cc (twin job01): looks a script function up as "<name>::fn", "<className>::fn", then "fn"
void StaticShape::fnLookup(const char *fn, const char *name, char **result)
{
   *result = 0;
   char function[256];
   if (name)
   {
      strcpy(function, name);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function, className);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}

// 0x4506d0 (slot 65, GUESS name 0.3): looks the six "structure::on..." script functions up again
void StaticShape::fnResolve()
{
   if (resolveFns)
   {
      delete [] fn[0];
      delete [] fn[1];
      delete [] fn[2];
      delete [] fn[3];
      delete [] fn[4];
      delete [] fn[5];
      const char *n = getName();
      fnLookup("structure::onAdd", n, &fn[0]);
      fnLookup("structure::onAttacked", n, &fn[1]);
      fnLookup("structure::onEnabled", n, &fn[2]);
      fnLookup("structure::onDisabled", n, &fn[3]);
      fnLookup("structure::onDestroyed", n, &fn[4]);
      fnLookup("structure::onScan", n, &fn[5]);
      resolveFns = 0;
   }
}
