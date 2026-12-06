// Reconstruction (private header of projectile_w14_p2.cpp / _p3.cpp; nothing else includes it): the class as declared in projectile_vf.h plus the
// stand-ins the functions of retail 0x44c83c and 0x44e54c need. Not a 1999 header. All names are GUESSES (0.2-0.3).
#ifndef _PROJECTILE_W14_VF_H_
#define _PROJECTILE_W14_VF_H_
#include "code/projectile_vf.h"

// ProjDef +0x44..+0x58 as the retail 0x44c83c reads them (REQUEST: name these in ProjDef): three explosion ids with their cached sound ids
// (id +0x44 -> sound +0x50, id +0x4c -> +0x58, id +0x48 -> +0x54; same shape as ESBeam 0x492f58). Layout evidence: Ghidra of 0x44c83c.
struct ProjDefSnd
{
   char pad00[0x44];
   int  expId44, expId48, expId4c;
   int  snd50, snd54, snd58;
};

// the object looked up by id in 0x44c83c: bit word at +0x48 and the connection id at +0x314 (GUESS 0.2)
class ProjOwnerView : public SimObject
{
public:
   char pad_a[0x314 - sizeof(SimObject)];
   int  i314;
   BitSet32 flags() { return type; }
};

extern bool sub_44c720(SimManager *mgr, const Point3F *pos, int arg);   // 0x44c720 (REGISTERS-ONLY, delinked; same declaration as esBeamRenderImage_p11.cpp)
#endif
