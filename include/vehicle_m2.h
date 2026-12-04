// Reconstruction (private header of vehicle_m2*.cpp = the part of the Vehicle file A between 0x4701c4 and 0x4728fc; nothing else includes it). Everything here is a GUESS
// (0.1-0.3) read off the retail 1.000 code at the offsets named (matcher veh7, 2026-11-21). Extends vehicle_m.h without moving a member.
#ifndef _VEHICLE_M2_H_
#define _VEHICLE_M2_H_
#include "vehicle_m.h"
extern Obj9c4 *pilotGlobal;      // 0x74c2cc (veh7 GUESS 0.2: the global pilot record the player's vehicle clears the +0x10 flag of)
// the class of the object 0x273 of the client manager (retail type descriptor 0x40246c, RTTI name NetStats per tables/rtti_classes_retail.csv; GUESS 0.2: only its base SimObject is known)
class NetStats : public SimObject { public: virtual ~NetStats(); };
// 0x64dbf7 is m_muludiv32 (m_base.h: Int32 __cdecl m_muludiv32(Int32, Int32, UInt32); m_mdiv.asm, swapped); was unsigned __cdecl sub_64dbf7(unsigned, unsigned, unsigned) (stand-in), 2026-12-04. // 0x64dbf7 (veh7 GUESS 0.3: a * b / c on 64 bits: a random number scaled to 0..b-1 with c = 0xffffffff)
#endif
