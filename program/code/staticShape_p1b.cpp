// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x4507bc-0x45082c: callFn). Exact function of staticShape_p1.cpp (see there for bounds and evidence; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x4507bc (GUESS name 0.3, cdecl with a variable argument list: `this` is the first stack argument): runs a script function on the server
// with `argc` arguments (the function name `*fnp` first); false when the name is not found
const char *StaticShape::callFn(int argc, char **fnp, ...)
{
   if (!manager->isServer())
      return 0;
   va_list ap;
   va_start(ap, fnp);
   fnResolve();
   const char *argv[16];
   const char *f = *fnp;
   if (!f)
      return 0;
   argv[0] = f;
   for (int i = 1; i < argc; i++)
      argv[i] = va_arg(ap, const char *);
   return Console->execute(argc, argv, 0);
}

extern bool ssMatsReady;                    // 0x6c581c (GUESS 0.2: the static material table below is built)
extern void ssMatsInit();                   // 0x4639d8 (GUESS 0.2)
extern TS::Material ssMats[];               // 0x71f304 (GUESS 0.2: 0x4c-byte entries)

inline TS::Material &ssMat(int slot)       // GUESS (0.2): the table builds itself on first use
{
   if (!ssMatsReady)
      ssMatsInit();
   return ssMats[slot];
}
