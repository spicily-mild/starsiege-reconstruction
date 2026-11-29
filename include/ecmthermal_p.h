// Private header of the ECM (ProbeA, Vehicle +0x3e4) and ToggledSystem (+0x3fc) files' tick/setData/lookup code (class run ecmthermal, 2026-11-29).
// Only what no shared header has (sources.py ProbeA/ToggledSystem/MountableDefinition: vehicle_p.h ProbeData is a plain struct without the
// constructor; shieldState.h MountableDefinition has the layout and the inline constructor of retail's new(0xc4)). All names GUESSES (0.2).
#ifndef _ECMTHERMAL_P_H_
#define _ECMTHERMAL_P_H_
#include "vehicle_p.h"
#include "projectile_p.h"
#include "tVector.h"
#include <simContainer.h>
#include <m_random.h>

// The 0xc4-byte record of both systems (setData stores a pointer to it in +0x10): MountableDefinition-shaped (shieldState.h cannot be included next to vehicle_p.h: IntRef/ShieldState clash, so the layout is repeated) (+0x24 = 0, +0xb0 = 1 stored by
// an inline constructor), then the fields vehicle_p.h calls ProbeData (+0xb4 radius, +0xb8 strength, +0xbc energyRate, +0xc0 f).
// Header request: vehicle_p.h ProbeData should derive from MountableDefinition (or take its constructor).
struct EcmRecord
{
   int id;                            // +0
   char pad04[0x24 - 4];
   char f24;                          // +0x24 (the inline constructor stores 0)
   char pad25[0xb0 - 0x25];
   char fb0;                          // +0xb0 (the constructor stores 1)
   char padb1[0xb4 - 0xb1];
   EcmRecord() { f24 = 0; fb0 = 1; }
   float radius;                      // +0xb4 (the tick: query box half size and the falloff radius)
   float strength;                    // +0xb8 (scales the kill chance)
   float energyRate;                  // +0xbc
   float f;                           // +0xc0
};

// The projectile definition's byte at +0x109 (ProjDef in projectile_p.h declares pad109 only; the tick tests it before jamming): header request.
struct ProjDef109 { char pad[0x109]; char flag; };
struct ProjDef10a { char pad[0x10a]; char flag; };   // the thermal diffuser tick tests +0x10a instead (retail 0x40ec6b)
#endif
