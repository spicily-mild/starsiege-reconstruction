// Reconstruction (private header of hercf_w9*.cpp, the Herc float file 1 of retail 1.000, movement, 0x49c4bc-0x49efbc; nothing else includes it).
// Extends hercf_w8_p.h (HercF8 : Herc, view struct HercV). Offsets from the retail 1.000 decompilation; all names GUESSES (0.2).
#ifndef _HERCF_W9_P_H_
#define _HERCF_W9_P_H_
#include "hercf_w8_p.h"
#include <m_dot.h>
#include <m_point.h>
#include "SaveGame.h"                  // gSaveGame.flag16f0 is the byte at 0x74d85c (PlayerManager_p0c.cpp; hudExtra/gFlag_74d85c are stand-ins no swapped object defines)
// extern bool gFlag_74d85c;                // 0x74d85c (the name the swapped PlayerManager files define; staticShape_p.h calls it hudExtra, which no swapped object defines)
// Herc data that herc_p.h holds as padding, seen through a view (REQUEST herc_p.h).
struct HercW
{
   char  pad000[0x4c];
   float &f1c0() { return v1b8.z; }      // +0x1c0
   bool isBit2() const { return flags4c.test(2); }
   BitSet32 flags4c;                     // +0x4c (a SimObject flag word of Herc's base chain; bit 2 tested)
   char  pad50[0x194 - 0x50];
   Point3F vel194;                       // +0x194 (the velocity a ghost update blends)
   char  pad1a0[0x1b8 - 0x1a0];
   Point3F v1b8;                         // +0x1b8 (cleared with vel194 by a snap; the z at +0x1c0 is also read alone below)
   char  pad1c4[0x4f0 - 0x1c4];
   float f4f0, f4f4, f4f8;               // +0x4f0.. (f4f4 is the heading-rate-like value; f4f8 cleared)
   char  pad4fc[0xb38 - 0x4fc];
   float netTimeB38;                     // +0xb38 (time stamp of the last update received)
   float h3c, h40;                       // +0xb3c, +0xb40 (Herc::rec3c, rec40)
   Point3F recPos;                       // +0xb44 (the update's position)
   Point3F recVel;                       // +0xb50 (the update's velocity, from the peer's +0x194)
   float recF5c;                         // +0xb5c (from the peer's +0x4f0)
   float recF60;                         // +0xb60 (from the peer's +0x4f4)
   float aimX64, aimZ68;                 // +0xb64, +0xb68 (the update's two aim values)
   float b6c;                            // +0xb6c (Herc::unkB6c is an EmptyMember there; retail stores a float: the time of the last server snap minus 1)
   char  padb70[0xbf4 - 0xb70];
   int   stepCount;                      // +0xbf4
   float stepTime;                       // +0xbf8 (the time of the update being blended)
   float lastTimeBfc;                    // +0xbfc
   Point3F tgtVel;                       // +0xc00 (the target velocity; +0xc10 the target f4f0)
   float tgtC0c;                         // +0xc0c
   float tgtC10;                         // +0xc10
   float tgtC14;                         // +0xc14
   char  netFlag;                        // +0xc18
   char  padc19[0xc24 - 0xc19];
   Point2F rates;                        // +0xc24, +0xc28 (the two aim rates of HercV)
   char  padc2c[0xcc8 - 0xc2c];
   char  inStepCc8;                      // +0xcc8
};
// The vehicle-like object Vehicle::getUnk1fc (0x479ed4) returns: only what sub_49eb08 reads (GUESS 0.2; Herc.h/herc_p.h carry the member as padding).
struct Peer1fc
{
   char  pad000[0x94];
   TMat3F xform94;                       // +0x94 (its translation at +0xbc)
   char  padc8[0x194 - 0x94 - sizeof(TMat3F)];
   Point3F vel194;                       // +0x194 (peer)
   char  pad1a0[0x1c0 - 0x1a0];
   float f1c0;                           // +0x1c0
   char  pad1c4[0x444 - 0x1c4];
   Point3F aim444;                       // +0x444 (f444 .. f44c: retail copies it to a temporary before reading x and z)
   char  pad450[0x4f0 - 0x450];
   float f4f0, f4f4;                     // +0x4f0, +0x4f4
   Point3F getAim() { return aim444; }   // by-value return (retail copies it to a temporary before reading a component)
};
// Herc data sub_49cd10 reads that herc_p.h holds as padding or as another type (REQUEST herc_p.h; tank_p.h has t310 as a float at +0x310).
struct HercX
{
   char  pad000[0x310];
   float t310;                           // +0x310 (the time of the last good step / placement, as Tank::t310)
   char  pad314[0xcf0 - 0x314];
   float tCf0, tCf4;                     // +0xcf0, +0xcf4 (times: the last ghost correction; herc_p.h's unkCf4 is an int at 0xcf4)
};
struct CamAxis { void sub_4843b0(float a, float b); };   // 0x4843b0 (the name the swapped taggedClassESDestroyEvent.cpp defines; as tank_vj3.cpp)
bool sub_49ded4(Herc *self, const SimEvent *ev);   // 0x49ded4 (the name herc_qa.cpp declares extern; Herc member in retail: the transform event, processEvent case 0x405)
class HercF9 : public HercF8
{
public:
   HercW *wv() { return (HercW *)this; }
   SimManager *mgr() { return manager; }   // manager is protected; an inline accessor costs nothing
   HercX *xv() { return (HercX *)this; }
   void   sub_49cd10();                  // 0x49cd10 (GUESS 0.3: the Herc physics step, Tank twin sub_42e37c 0x42e37c)
   void   sub_49eb08();                  // 0x49eb08 (GUESS 0.3: per-update ghost blend step, sets the velocity/rate targets)
   void   sub_49e8c0();                  // 0x49e8c0 (GUESS 0.3: snap the ghost to the last received update)
};
#endif
