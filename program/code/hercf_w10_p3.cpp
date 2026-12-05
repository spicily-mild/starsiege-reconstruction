// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x49f3c8, 112 B). Names GUESSES (0.3).
#include "hercf_w10_p.h"

// 0x49f3c8 (GUESS 0.3): the reverse, for a received block
void HercF10::sub_49f3c8(const AnimBlock *b)
{
   obj594->updateDetail();
   unkC50 = (b->packed >> 8) & 0xf;
   unkC54 = (b->packed >> 4) & 0xf;
   unkC58 = b->packed & 0xf;
   av()->thread->setStatus(b->state, 1.0f, b->pos, b->seq, b->trans, b->fwd, b->back);
   av()->timeScale = b->scale;
}
