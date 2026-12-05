// Reconstruction (private header of hercf_w10*.cpp, the Herc float file 2 of retail 1.000: animation / footprints, 0x49efbc-0x4a0a88; nothing
// else includes it). Extends hercf_w9_p.h (HercF9 : HercF8 : Herc). Offsets from the retail 1.000 decompilation; all names GUESSES (0.2-0.3).
// The animation state machine: Herc +0xd1c is a TS::ShapeInstance::Thread* (SetSequence/getStatus/setStatus calls, fPosition +0x1c, fpSequence
// +0x20), +0xc50/+0xc54/+0xc58 the previous / current / requested animation state (0..9), +0xc5c.. a table of ten rates, +0xcb0 the time scale.
#ifndef _HERCF_W10_P_H_
#define _HERCF_W10_P_H_
#include "hercf_w9_p.h"
#include "ts_shapeInst.h"
#include "esShapeInstance.h"
// Herc data this file reads that herc_p.h holds as padding, seen through a view (REQUEST herc_p.h).
struct HercA
{
   char  pad000[0x4c];
   BitSet32 flags4c;                     // +0x4c (SimObject flag word; bit 2 tested as in hercf_w9_p.h)
   char  pad050[0x9b4 - 0x50];
   float f9b4;                           // +0x9b4 (the signed turn / strafe input; cleared when it is inside the definition's dead zone)
   char  pad9b8[0xc5c - 0x9b8];
   float rates[10];                      // +0xc5c.. (a rate per animation state)
   float f84;                            // +0xc84 (the animation's speed scale; taken from rates[] when the sequence has no length)
   float lim[10];                        // +0xc88.. (speed limits per animation state)
   float timeScale;                      // +0xcb0
   char  padcb4[0xcd0 - 0xcb4];
   float fCd0;                           // +0xcd0
   char  padcd4[0xcd8 - 0xcd4];
   float fCd8;                           // +0xcd8
   float fCdc;                           // +0xcdc
   char  padce0[0xcf0 - 0xce0];
   float fCf0;                           // +0xcf0 (the time of the last mode change)
   char  padcf4[0xd1c - 0xcf4];
   TS::ShapeInstance::Thread *thread;    // +0xd1c
};
// The 0x1c-byte block at Herc +0xc34 (Herc::sub_49f33c fills it from the animation thread, sub_49f3c8 restores it; packUpdate sends it whole).
// Layout from the two functions: the three states packed in 12 bits, the thread's state, the time scale, then getStatus' outputs.
struct AnimBlock
{
   unsigned short packed;                // +0: prev << 8 | cur << 4 | requested
   unsigned char  state;                 // +2: the thread's state (TS::ShapeInstance::Thread::States)
   float          scale;                 // +4: Herc +0xcb0
   float          pos;                   // +8: the thread's position
   int            seq, trans, fwd, back; // +0xc..+0x18: sequence, transition, forward and backward transition indices
};
struct DefV { char pad[0x84]; float f84; char pad88[0x194 - 0x88]; float f194; };   // VehicleDef +0x84 (the dead zone of the turn input), +0x194 (a speed limit); herc_p.h holds them as padding
struct TransV                            // a TS::Shape::Transition seen with its Transform: Quat16 fRotate at +0x14 (four shorts), fTranslate at +0x1c
{
   char  pad00[0x10];
   float duration;                       // +0x10
   short qx, qy, qz, qw;                 // +0x14
   float tx, ty, tz;                     // +0x1c
};
class HercF10;
// 0x6c79b4: ten 24-byte records = two 12-byte slots each: a handler (called with this in eax) and two dwords of padding (zero in retail). Slot 0
// runs when bit 2 of the flag word at +0x4c is clear, slot 1 when it is set (sub_49f438 below).
struct AnimHandler { void (*fn)(HercF10 *); int pad1, pad2; };
class HercF10 : public HercF9
{
public:
   HercA *av() { return (HercA *)this; }
   void sub_49f0b0(int seq);             // 0x49f0b0 (GUESS 0.3: apply the animation: transition, time scale, advance, root animation)
   void sub_49f1b8();                    // 0x49f1b8 (GUESS 0.3: restart the current sequence at its scaled position)
   void sub_49f208(int seq);             // 0x49f208 (GUESS 0.3: transition to a sequence and derive the speed scale)
   void sub_49f3c8(const AnimBlock *b);  // 0x49f3c8 (GUESS 0.3: restore the animation state from a received block)
   void anim_49f520();                   // 0x49f520 (GUESS 0.2: handler in the animation table, slot 0 of state 2)
   void anim_49f6c8();                   // 0x49f6c8 (GUESS 0.2: handler, slot 0 of state 3)
   void anim_49f764();                   // 0x49f764 (GUESS 0.2: handler, slot 0 of state 9)
   void anim_49f7b8();                   // 0x49f7b8 (GUESS 0.2: handler, slot 0 of state 8)
   int  sub_49f7d4();                    // 0x49f7d4 (GUESS 0.3: the state the speeds ask for)
   void sub_49f8b4(float *rate, int *next);   // 0x49f8b4 (GUESS 0.3: the walk state machine: the rate and the state to switch to)
   void anim_49fb54();                   // 0x49fb54 (GUESS 0.2: handler, slot 0 of state 0)
   void anim_49fb8c();                   // 0x49fb8c (GUESS 0.2: handler, slot 0 of state 1)
   void anim_49fbc4();                   // 0x49fbc4 (GUESS 0.2: handler, slot 0 of state 7)
   void sub_4a06f4();                    // 0x4a06f4
};
#endif
