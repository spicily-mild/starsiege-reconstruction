// Reconstruction (Starsiege-only; a partial file cut from hercf_w10_d1.cpp, retail 1.000 0x49f33c-0x49f3c5; every name is a GUESS). Its one function is exact
// (scripts/part_move.py, 2026-12-05). Bounds and evidence of the whole file: hercf_w10_d1.cpp.
#include "hercf_w10_p.h"

// 0x49f33c (GUESS 0.3; herc_p.h: void sub_49f33c(char *block), retail copies the 0x1c bytes out through a hidden struct return): pack the animation
// state into the block packUpdate sends
// H-060 applied: was void ...(char *block) with *(AnimBlock *)block = b;
AnimBlock Herc::sub_49f33c()
{
   int st;
   float ts;
   AnimBlock b;
   b.packed = (unkC50 << 8) | (unkC54 << 4) | unkC58;
   b.packed &= 0xfff;
   ((HercA *)this)->thread->getStatus(st, ts, b.pos, b.seq, b.trans, b.fwd, b.back);
   b.scale = ((HercA *)this)->timeScale;
   b.state = st;
   return b;
}
