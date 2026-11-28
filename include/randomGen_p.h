// Reconstruction (private header; not a 1999 header). Since 2026-11-28 this only brings in Tribes' Random (m_random.h); the game's
// random number generator IS that class, its file darkstar/Dgfx/code/m_random.cpp at 0x645878-0x645ab0 (recon/gfx/code/m_random.cpp,
// 5 of 5 functions exact, in the relink).
// Evidence: sizeof(Random) = 250*4 + 4*4 + bool, padded = 0x3fc, as retail (ESBeam +0x104 .. +0x500; headRandom 0x722294 / iconRandom
// 0x722690 lie 0x3fc apart); PRIME 33655 = 0x8377, the seed every static initialiser passes; ctor 0x645878 -> setSeed 0x6458ac; the
// June 1999 debug build's Dgfx m_random.obj has the same five functions in the same order (Random, quickRand, setSeed, getInt,
// getNormal); getInt(max) is Tribes' inline m_muludiv(getInt(), max, MAX_UINT) -> m_muludiv32 0x64dbf7 (m_mdiv.asm).
// Objects: globalRandom 0x71f464 (vehicle files), vriRandom 0x71fc9c, headRandom 0x722294, iconRandom 0x722690, the damage file's one,
// beamRandom 0x720098, and ESBeam::rng at +0x104.
// Was: class RandomGen (stand-in name, GUESS 0.2, 2026-11-27..28; tables/placeholder_names.csv), with a guessed inline
// getFloat(lo, hi) that Tribes' getFloat(min, max) replaces.
#ifndef _RANDOMGEN_P_H_
#define _RANDOMGEN_P_H_
#include <m_random.h>
#endif
