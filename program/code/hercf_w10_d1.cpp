// Reconstruction (DRAFT (not a part; none of these is exact) of the Herc float file 2, animation; retail 1.000 0x49f1b8, 0x49f208, 0x49f33c, 0x49f438). Names GUESSES (0.3).
#include "hercf_w10_p.h"

float quatHeading(QuatF *q);   // 0x479450 (vehicle_p1.cpp)
extern AnimHandler animHandlers[20];   // retail data 0x6c79b4 (the delinker resolves the extern by address)

void HercF10::sub_49f1b8()
{
   TS::ShapeInstance::Thread *t = av()->thread;
   const TS::Shape::Sequence *s = &t->getSequence();
   float pos = av()->thread->getPosition() * s->fDuration;
   t->SetSequence(s->getIndex(*hdr590), pos, true);
   unkC58 = unkC54;
}

// 0x49f208 (GUESS 0.3): start a transition to sequence `seq` and derive the animation speed scale (+0xc84) from the transition: the heading
// change over its duration for states 4 and 5 (a turn), the transform's y translation for the others
void HercF10::sub_49f208(int seq)
{
   av()->thread->TransitionToSequence(seq);
   const TransV *tv;
   if (av()->timeScale >= 0.0f)
      tv = (const TransV *)&av()->thread->getForwardTransition();
   else
      tv = (const TransV *)&av()->thread->getBackwardTransition();
   if (tv == 0)
      return;
   unkC58 = seq;
   av()->f84 = 0.0f;
   switch ((unsigned)unkC58)
   {
      case 0: case 1: case 2: case 3: case 7: case 8:
      {
         float len = tv->ty;
         if (len != 0.0f)
            av()->f84 = tv->duration / len;
         break;
      }
      case 4:
      case 5:
      {
         float q[4];
         const short *r = &tv->qx;
         q[0] = (long double)r[0] * (1.0L / 32767);
         q[1] = (long double)r[1] * (1.0L / 32767);
         q[2] = (long double)r[2] * (1.0L / 32767);
         q[3] = (long double)r[3] * (1.0L / 32767);
         float h = quatHeading((QuatF *)q);
         if (h != 0.0f)
            av()->f84 = tv->duration / h;
         break;
      }
   }
   if (av()->f84 == 0.0f)
      av()->f84 = av()->rates[unkC54];
}

// 0x49f33c (GUESS 0.3; herc_p.h: void sub_49f33c(char *block), retail copies the 0x1c bytes out through a hidden struct return): pack the animation
// state into the block packUpdate sends
void Herc::sub_49f33c(char *block)
{
   int st;
   float ts;
   AnimBlock b;
   b.packed = (unkC50 << 8) | (unkC54 << 4) | unkC58;
   b.packed &= 0xfff;
   ((HercA *)this)->thread->getStatus(st, ts, b.pos, b.seq, b.trans, b.fwd, b.back);
   b.scale = ((HercA *)this)->timeScale;
   b.state = st;
   *(AnimBlock *)block = b;
}


// 0x49f438 (GUESS 0.2, Herc member in retail; herc_qd.cpp calls it as this extern): shift the animation states (previous <- current <-
// requested), make the thread play the new state's sequence, clear a turn input inside the dead zone and run the state's handler
void sub_49f438(Herc *self, bool restart)
{
   HercF10 *h = (HercF10 *)self;
   h->unkC50 = h->unkC54;
   h->unkC54 = h->unkC58;
   if (restart)
      h->av()->thread->SetSequence(h->unkC54, 0.0f, true);
   if (h->av()->thread->getSequence().getIndex(*h->hdr590) != h->unkC54)
      h->av()->thread->SetSequence(h->unkC54, 0.0f, true);
   if (h->av()->f9b4 < ((DefV *)h->def)->f84 && -((DefV *)h->def)->f84 < h->av()->f9b4)
      h->av()->f9b4 = 0.0f;
   if (((HercW *)h)->isBit2())
      animHandlers[h->unkC54 * 2 + 1].fn(h);
   else
      animHandlers[h->unkC54 * 2].fn(h);
}
