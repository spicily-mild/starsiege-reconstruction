// Reconstruction (private header; not a 1999 header). The game's random number generator: ctor 0x645878 (seed), getInt 0x645938. Objects:
// globalRandom 0x71f464 (vehicle files), vriRandom 0x71fc9c, headRandom 0x722294, iconRandom 0x722690, the damage file's one, and a member of
// ESBeam at +0x104; each file object is built with seed 0x8377 by its file's static initialiser.
// sources.py RandomGen (2026-11-28): only recon (six private copies: guiVehIcon_p.h, guiHeadAnimate_p.h, vehicle_p.h, esDamage.h,
// vehicleOrders.h, and the inline getInt(max) in vehicle_m2.h), nothing in Tribes, the forks or the June 1999 debug build; the name is a GUESS 0.2.
// Size 0x3fc (1020 B): ESBeam holds one at +0x104 with its next member at +0x500, and headRandom 0x722294 / iconRandom 0x722690 lie 0x3fc apart.
// The members are not decoded (state: GUESS).
#ifndef _RANDOMGEN_P_H_
#define _RANDOMGEN_P_H_

class RandomGen
{
   unsigned state[0x3fc / 4];      // +0x00 (not decoded)
public:
   RandomGen(unsigned seed);        // 0x645878
   unsigned getInt();               // 0x645938
   unsigned getInt(unsigned max);   // inline in retail: getInt() scaled through 0x64dbf7 (veh7)
   float getFloat(float lo, float hi) { float range = hi - lo; return getInt() * 2.3283064e-10f * range + lo; }   // GUESS inline (retail: fild qword of the unsigned, * 2^-32 * (hi - lo) + lo)
};
typedef char RandomGen_size_check[sizeof(RandomGen) == 0x3fc ? 1 : -1];

unsigned __cdecl sub_64dbf7(unsigned a, unsigned b, unsigned c);   // 0x64dbf7 (a * b / c on 64 bits: a random number scaled to 0..b-1 with c = 0xffffffff)
inline unsigned RandomGen::getInt(unsigned max) { unsigned r = getInt(); return sub_64dbf7(r, max, 0xffffffff); }
#endif
