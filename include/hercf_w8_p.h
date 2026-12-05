// Reconstruction (private header of hercf_w8*.cpp, the Herc float file of retail 1.000, 0x49c82c-0x4a0f40; nothing else includes it).
// Herc members this chain needs that herc_p.h lacks (shared, not edited in this run) are members of HercF8, a class derived from Herc
// without data members or virtuals (same layout; the functions are reached by a down-cast of `this`). All names are GUESSES (0.2-0.3).
#ifndef _HERCF_W8_P_H_
#define _HERCF_W8_P_H_
#include "herc_p.h"
// Herc data this chain reads that herc_p.h holds as padding, seen through a view (a Herc cannot grow a member in this run: REQUEST herc_p.h).
// Offsets from the retail 1.000 decompilation; names GUESSES (0.2): the Tank float code has the same step (tank_vj2.cpp, Tank 0x43337c).
struct HercV
{
   char  pad000[0x504];
   float f504;                           // +0x504 (the speed along the forward axis; +0x500 gets the same value)
   char  pad508[0xc18 - 0x508];
   char  netFlag;                        // +0xc18
   char  padc19[3];
   float tgt1c, tgt20;                   // +0xc1c, +0xc20 (the aim targets the two aim values ease towards)
   float rate24, rate28;                 // +0xc24, +0xc28 (their rates; cleared when the target is reached)
   char  padc2c[0xcc8 - 0xc2c];
   char  inStepCc8;                      // +0xcc8 (nonzero: the stepped transform is posted as a message event instead of set)
   char  padcc9[0xcd0 - 0xcc9];
   float fCd0;                           // +0xcd0 (herc_qh.h calls it unkCd0)
};
class HercF8 : public Herc
{
public:
   HercV *tail() { return (HercV *)this; }   // the view above (an inline: no register of its own)
   void   sub_49c82c();                  // 0x49c82c (GUESS 0.3: the ghost's motion step; Tank twin 0x43337c)
   float  sub_49caf0();                  // 0x49caf0 (GUESS 0.2)
};
#endif
