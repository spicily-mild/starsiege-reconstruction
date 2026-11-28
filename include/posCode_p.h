// Reconstruction (private header; not a 1999 header). The position coder: ctor 0x490884, 0x49045c, 0x490564, 0x49061c. Called by Tank, Herc,
// Vehicle (its ctor 0x4670f8 constructs one at +0x5dc), Projectile (0x44dc1c..0x44e54c), ShieldState and ESBeam (pack/unpackUpdate).
// Its real class is unnamed: sources.py PosCode (2026-11-28) found it only in recon (tank_p.h, herc_p.h, vehicle_p.h stand-ins of 0x28 B and
// esBeamRenderImage_p.h's 0x1c B layout), nothing in Tribes, the forks, the June 1999 debug build or the tables. Name PosCode: GUESS 0.2.
// Layout from the ctor 0x490884: two Point3F at +0 and +0xc, an int at +0x18; size 0x1c from the stack slots of ESBeam packUpdate
// (-0x28..-0xc) and unpackUpdate (-0x30..-0x14). The old 0x28 B stand-ins in the vehicle headers held the Vehicle's next member too
// (Point3F lastPos at +0x5f8), which is now a Vehicle member of its own.
#ifndef _POSCODE_P_H_
#define _POSCODE_P_H_
#include <m_point.h>
class SimObject;
class BitStream;

struct PosCode
{
   Point3F lastSent;                  // +0x00
   Point3F decoded;                   // +0x0c (ESBeam unpackUpdate takes the position from here after 0x49061c)
   SimObject *terrain;                // +0x18 (GUESS 0.4: set from manager->findObject(8) by the callers; Vehicle::onDeleteNotify clears it, veh10)
   PosCode();                         // 0x490884 (not defined here)
   void sub_49045c(Point3F *pos, char *moved, char *zoneChanged);   // 0x49045c
   void sub_490564(BitStream *stream, bool full);                   // 0x490564
   void sub_49061c(BitStream *stream);                              // 0x49061c (reads what 0x490564 wrote)
};
typedef char PosCode_size_check[sizeof(PosCode) == 0x1c ? 1 : -1];
#endif
