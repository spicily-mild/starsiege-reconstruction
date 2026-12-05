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
// Herc data sub_49e22c reads (GUESS 0.2): the terrain object cached at +0x644, a flag byte at +0xc2c, the fall height at +0xce8 and the surface kind at +0xd18.
struct HercT
{
   char  pad000[0x644];
   class SimTerrain *terrain;           // +0x644 (vehicle_p.h: the terrain object, found by a message when 0)
   char  pad648[0xc2c - 0x648];
   char  c2c;                            // +0xc2c (a flag byte: nonzero stops the fall test)
   char  padc2d[0xce4 - 0xc2d];
   int   cE4;                            // +0xce4
   float fallHeight;                     // +0xce8 (the height above the ground below)
   char  padcec[0xd18 - 0xcec];
   int   surfKind;                       // +0xd18 (the footstep/dust kind of the ground material, -1: none)
};
struct MatEntry { char pad00[0x3c]; int kind; char pad40[0x4c - 0x40]; };   // one 0x4c-byte record of the terrain's material table (kind at +0x3c)
struct MatTable { char pad00[8]; int base; char pad0c[0x1c - 0xc]; MatEntry *entries; };       // +0x8 first index, +0x1c the array
struct TerrLink { char pad00[0x14]; MatTable *tab14; };                                        // what terrain +0x580 points to: +0x14 the table owner
struct TerrM { char pad000[0x580]; TerrLink **link; };                                         // SimTerrain +0x580 (a pointer to a pointer; GUESS 0.2)
struct DefV { char pad7c[0x7c]; float f7c; char pad80[4]; float f84; char pad88[0x18c - 0x88]; float f18c, f190, f194, f198; };   // VehicleDef +0x84 (the dead zone of the turn input), +0x194 (a speed limit); herc_p.h holds them as padding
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
   void   sub_49e22c();                  // 0x49e22c (GUESS 0.3: the ground test of a step: fall height, landing/falling state, ground material kind)
   void   sub_49e8c0();                  // 0x49e8c0 (GUESS 0.3: snap the ghost to the last received update)
};
#endif
