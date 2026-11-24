// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x457074-0x4570f0: processArguments, version). Exact functions of
// staticShape_p3.cpp (bounds and evidence there; names are GUESSES, see staticShape_p.h). Data in two pieces (two-piece _DATA device, docs/DELINK.md):
// ssVersion (4 B at 0x6ba1fc) and the literals "true" "false" from 0x6ba486 (mid-dword).
#include "staticShape_p.h"

// 0x457074 (vtable slot 10, retail name StaticShape::processArguments): "true"/"false" as the first argument set/clear the type flag 0x10000
bool StaticShape::processArguments(int argc, const char **argv)
{
   if (argc >= 1)
   {
      if (stricmp(argv[0], "true") == 0)
      {
         type |= 0x10000;
         return Parent::processArguments(argc - 1, argv + 1);
      }
      if (stricmp(argv[0], "false") == 0)
      {
         type &= ~0x10000;
         return Parent::processArguments(argc - 1, argv + 1);
      }
   }
   return Parent::processArguments(argc, argv);
}

// 0x4570e8 (vtable slot 2, retail name StaticShape::version): the static at 0x6ba1fc (7)
static int ssVersion = 7;
int StaticShape::version()
{
   return ssVersion;
}

