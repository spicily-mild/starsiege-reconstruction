// Reconstruction (Starsiege-only; partial file of the AI pilot maneuver file, see aiManeuver.cpp and aiManeuver_p.h): retail 1.000 0x425c98-0x425db4,
// the constructor of the class we call Navigator (GUESS 0.3), 284 B with its padding. All names are GUESSES.
// What decided it (lead, 2026-12-02; first as a clone class, recon/program/tools_aiman5/code/ctor_nested.cpp): the members are TEN STRUCTS and
// the body clears each with one memset in the order below (+0x100 BEFORE +0xe4: an order the offsets do not give, so it is the 1999 body's
// order, not a member constructor order). The five structs that hold a class with an inline constructor (Point3F, BitSet32, Point2F) get
// their addresses computed first by the implicit member constructors, and BitSet32's constructor stores the 0 at +0x100 before the first
// memset: that is retail's `lea eax,[ebx+0x100]` / `mov [eax],0` head and its lea of +0xa0, +0x78, +0x44, +0x17c into ebp, edi, esi, ecx.
// aiman5's reading (ten inline constructors that memset(this)) gave 52.9%, the flat members 88%.
#include "aiManeuver_p.h"

// 0x425c98
Navigator::Navigator()
{
   memset(&self, 0, sizeof(self));
   memset(&goal, 0, sizeof(goal));
   memset(&tgt, 0, sizeof(tgt));
   memset(&avoid, 0, sizeof(avoid));
   memset(&st100, 0, sizeof(st100));
   memset(&man, 0, sizeof(man));
   memset(&st170, 0, sizeof(st170));
   memset(&st17c, 0, sizeof(st17c));
   memset(&fl194, 0, sizeof(fl194));
   memset(&fl198, 0, sizeof(fl198));
   unk00 = 0.0f;
   unk04 = 0.0f;
   fl194.unk194 = true;
   fl194.unk195 = true;
   fl194.unk196 = true;
   sub_42d834(false);
   unk08 = false;
   avoid.unkD4 = 0;
   avoid.unkD8.set(0.0f, 0.0f, 0.0f);
}
