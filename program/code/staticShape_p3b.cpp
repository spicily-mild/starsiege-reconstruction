// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x4570e8-0x4570f0: version). Exact function of staticShape_p3.cpp (see there for bounds and evidence; names are GUESSES, see staticShape_p.h). Data: the static int ssVersion (4 B at 0x6ba1fc = 7).
#include "staticShape_p.h"

// 0x4570e8 (vtable slot 2, retail name StaticShape::version): the static at 0x6ba1fc (7)
static int ssVersion = 7;
int StaticShape::version()
{
   return ssVersion;
}
