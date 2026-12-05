// Reconstruction (private header of hercf_w11*.cpp, the Herc float file 3 of retail 1.000: the slot-1 (bit 2 of +0x4c set) animation handlers,
// 0x4a0a88-0x4a1b08; nothing else includes it). Extends hercf_w10_p.h (HercF10 : HercF9 : HercF8 : Herc). All names GUESSES (0.2-0.3).
// The handlers are the slot-1 entries of the table at 0x6c79b4 (see hercf_w10_p.h): copies of the slot-0 handlers with other inputs.
#ifndef _HERCF_W11_P_H_
#define _HERCF_W11_P_H_
#include "hercf_w10_p.h"
// Herc data this file reads that herc_p.h holds as padding, seen through a view (REQUEST herc_p.h).
struct HercB
{
   char  pad000[0xb5c];
   float fB5c;                           // +0xb5c (a speed component, squared against 1e-12)
   float fB60;                           // +0xb60
};
class HercF11 : public HercF10
{
public:
   HercB *bv() { return (HercB *)this; }
   bool isRemote() { return flags5d8.test(1); }   // two-layer bool in retail 0x4a0b7c (inline accessor)
   void anim_4a0b7c();                   // 0x4a0b7c (GUESS 0.2: slot 1 of state 2)
   void anim_4a0d84();                   // 0x4a0d84 (GUESS 0.2: slot 1 of state 3)
   void anim_4a0e20();                   // 0x4a0e20 (GUESS 0.2: slot 1 of state 9)
   void anim_4a0e8c();                   // 0x4a0e8c (GUESS 0.2: slot 1 of state 8)
   void sub_4a0ec4(float *rate, int *next);   // 0x4a0ec4 (GUESS 0.3: the walk state machine step without the mode-change time test)
   void anim_4a1144();                   // 0x4a1144 (GUESS 0.2: slot 1 of state 0)
   void anim_4a117c();                   // 0x4a117c (GUESS 0.2: slot 1 of state 1)
   void anim_4a11b4();                   // 0x4a11b4 (GUESS 0.2: slot 1 of state 6)
};
#endif
