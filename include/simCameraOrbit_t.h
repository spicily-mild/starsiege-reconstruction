// Reconstruction (retail 1.000), Starsiege-only: private "light" header of simCameraOrbit_p8.cpp (nothing else includes it). It declares what
// restoreTarget 0x404cc0 needs WITHOUT simCameraOrbit.h: that header pulls in grdBlock.h, grdFile.h and simAction.h, whose default-argument
// literals ".dtb" ".dtf" ".sae" open the object's _DATA, but retail's data of this part is only its own "lockOrbit" at 0x6b507c (BORLAND_QUIRKS
// O3/C38; optionsDelegate_t.h style). Offsets are those of simCameraOrbit.h (evidence there); the padding stands for the real members.
#ifndef _SIMCAMERAORBIT_T_H_
#define _SIMCAMERAORBIT_T_H_

#include <simBase.h>
#include <simMovement.h>
#include <m_mat3.h>
#include "console.h"

float tmatHeading(TMat3F *tm);                                 // 0x4793e0 (as tank_p.h)
class Vehicle;
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);  // 0x406cc0 (GUESS 0.2)

class SimCameraOrbit
{
   char   pad000[0xed];
public:
   bool   dirty;                // +0xed
private:
   char   pad0ee[0x19c - 0xee];
public:
   Point3F speed;               // +0x19c
private:
   char   pad1a8[0x1b4 - 0x1a8];
public:
   Point3F accel;               // +0x1b4
   float  dist;                 // +0x1c0
   float  azimuth;              // +0x1c4
   float  elevation;            // +0x1c8
   void restoreTarget(SimObject *to, float d, float azim, float elev);  // 0x404cc0 (GUESS name 0.3)
};

#endif
