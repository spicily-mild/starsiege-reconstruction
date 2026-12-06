// Reconstruction (private header of hercf_w15*.cpp, Herc float file 1 of retail 1.000, 0x49aacc-0x49ae98 and 0x49c5b0-0x49c82c; nothing else includes it).
// Extends hercf_w10_p.h. Offsets from the retail 1.000 decompilation; names GUESSES (0.2-0.3). Twin: Tank::sub_432cd8 (tank_p4.cpp, 0x432cd8).
// Bounds: 0x49c5b0 is the first function after the helper-set copy 0x49c4bc-0x49c5b0 and the first user of the animation table 0x6c79b4;
// 0x49c82c opens the next part (hercf_w8_p3.cpp, sub_49c82c). Herc::reset 0x49ab04 sits between findDef 0x49aacc and the constructors.
#ifndef _HERCF_W15_P_H_
#define _HERCF_W15_P_H_
#include "hercf_w10_p.h"
// Herc data held as padding in herc_p.h (REQUEST herc_p.h: name them), seen through views of the same object.
struct HercR
{
   char  pad000[0xc30];
   char  flagC30;                        // +0xc30 (cleared by reset)
   char  padc31[0xcd0 - 0xc31];
   float fCd0;                           // +0xcd0
   char  padcd4[0xcdc - 0xcd4];
   float fCdc;                           // +0xcdc (here as float; HercM calls it the speed before the step)
   float fCe0;                           // +0xce0
   float fCe4;                           // +0xce4 (unkCe4 in herc_p.h is an int; retail also stores a float constant there)
   char  padce8[0xcec - 0xce8];
   char  blockCec[0x30];                 // +0xcec (cleared by reset)
};
struct HercZ                              // the blocks Herc::reset clears (padding in herc_p.h; REQUEST herc_p.h: name them)
{
   char  pad000[0x220];
   char  z220[0x14];                     // +0x220
   char  pad234[0xb38 - 0x234];
   char  zB38[0x34];                     // +0xb38
   char  zB6c[0x54];                     // +0xb6c (an EmptyMember at +0xb6c in herc_p.h; retail clears 0x54 bytes from there)
   char  padbc0[0xbf0 - 0xbc0 - 0x0 + 0x0];
   char  zBf0[0x40];                     // +0xbf0
   char  padc30[0xc50 - 0xc30];
   char  zC50[0x7c];                     // +0xc50 (the three states unkC50..C58 sit inside)
   char  padccc[0xcec - 0xccc];
   char  zCec[0x30];                     // +0xcec
};
struct DefW { char pad00[0x84]; float f84; };   // VehicleDef +0x84 (a dead band of the turn rate; GUESS 0.2)
struct HercD { char pad000[0xd14]; char hold; int dustKind; };   // +0xd14 (a flag byte: the vehicle waits for the followed object), +0xd18 (int, -1 after reset)
extern AnimHandler animHandlers[20];   // retail data 0x6c79b4
class HercF15 : public HercF10
{
public:
   HercD *dv() { return (HercD *)this; }
   HercZ *zv() { return (HercZ *)this; }
   HercR *rv() { return (HercR *)this; }
   DefW  *dw() { return (DefW *)def; }
   bool   ghostB() { return isGhost(); }   // two-layer bool in retail (as isRemote of hercf_w11_p.h)
   void   runHandler() { if (ghostB()) animHandlers[unkC54 * 2 + 1].fn((HercF10 *)this); else animHandlers[unkC54 * 2].fn((HercF10 *)this); }   // inline in retail (GUESS name)
   NavTarget *followed() { return nav->getTarget(); }   // inline in retail (GUESS name)
   void   sub_49d1fc();                  // 0x49d1fc (GUESS 0.2: turn-rate step; waits on the Vehicle turn-rate inline, not in this unit)
   void   sub_478f90();                  // a Vehicle member in retail (as Tank::sub_478f90)
   void   sub_478eb0();                  // 0x478eb0 (Vehicle::placeAtNavigator, vehicle_p.h; herc_p.h has no declaration)
};
#endif
