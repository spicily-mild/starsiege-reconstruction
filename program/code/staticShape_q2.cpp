// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x457518-0x457580: the static initialiser and destructor of StaticShape::t and the file Random ssRandom). See staticShape_p3.cpp for bounds and evidence; names are GUESSES (ssRandom 0.4).
#include "staticShape_p.h"

// (data order: retail has t at 0x6ba164, then the static int at 0x6ba1fc; the definitions sit here, ahead of processArguments, so that the whole file lays its data out in that order)
// the registration object of the class: Persistent::TaggedClass<StaticShape> at retail 0x6ba164 (tag 0x100, no second tag); its static initialiser (0x457518) and destructor
// (0x457570), the type descriptors (0x457674) and the template functions create (0x4576e4), dump (0x457704: "%8d %s\n") and initFields (0x457720) are the end block
Persistent::TaggedClass<StaticShape> StaticShape::t(0x100);

// the file's random generator (retail 0x71ea40, default seed PRIME = 0x8377, so it lives in _BSS; its constructor runs right after t's; spawnExplosion 0x451aa8 uses it; GUESS name)
Random ssRandom;
