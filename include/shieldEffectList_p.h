// Reconstruction (retail 1.000), Starsiege-only: the energy registry ("reactor") embedded in Vehicle at +0x9c8, one type for what
// recon/include/vehicle_p.h called Obj9c8 and recon/include/shieldState.h ShieldEffectList (inputconfigp report 2026-11-27, Request 1):
// the shield (shieldState_p5, swapped), the ECM/thermal-diffuser systems (0x40e5d0, 0x40eae0) and the weapons (Weapon_c, weaponArray_p1:
// were reactorAttach/reactorDetach) call the same 0x54ce24 add / 0x54cea4 remove on it. sources.py ShieldEffectList / Obj9c8: recon only
// (no Tribes, fork or debug-build class); the name ShieldEffectList is a GUESS (0.2), the methods sub_* are address names.
// Size 8 B as far as Vehicle shows (+0x9d0 is the next member, vehicle_p.h); +0 ref (vehicle_m1a reads it as Obj9c8Target *).
#ifndef _SHIELDEFFECTLIST_P_H_
#define _SHIELDEFFECTLIST_P_H_

#include <types.h>

namespace Net { class GhostManager; }
class BitStream;

class ShieldEffectList
{
public:
   int ref;                                                          // +0
   char pad04[4];
   void add(float *key, bool *flag, float value, float resource);   // 0x54ce24 (adds {key, flag, resource, value})
   void remove(float *key);                                         // 0x54cea4 (removes by key)
   void sub_54cf3c(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // 0x54cf3c (GUESS 0.2: packs the state)
   void sub_54cf98(Net::GhostManager *gm, BitStream *stream, bool initial); // 0x54cf98 (the reader twin)
   void sub_54d06c(int a, int b);
   void sub_54cb74(int a);
   void sub_54cabc(float f);
   char sub_54cb00();
   float sub_54cb44();                                              // 0x54cb44 (veh9 GUESS 0.2)
   float sub_54ca58();                                              // 0x54ca58 (veh9 GUESS 0.2)
};
typedef ShieldEffectList Obj9c8;          // was Obj9c8 (stand-in, vehicle_p.h, 2026-11-27): kept as a typedef for the vehicle files

#endif
