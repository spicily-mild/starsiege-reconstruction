// Reconstruction (Starsiege-only; part 1c of dustManager.cpp, run dust2, 2026-11-30). Retail 1.000 0x45bd48-0x45bf88: emit (exact, strict
// try_func), with its shape table 0x6bb238. Names GUESSES (see dustManager.h). emit has a 4th stack argument it never reads (retail `ret 4`).
#include "dustManager.h"

static const unsigned char dustShape[15][15] = {   // 0x6bb238: shape index [kind >> 8][kind & 0xff] (225 B, retail bytes)
   {  5, 10,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 10,  5,  5 },
   {  6,  3,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  3,  6,  6 },
   {  6,  3,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  3,  6,  6 },
   {  4,  9,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  9,  4,  4 },
   {  5, 10,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5 },
   {  7,  3,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7 },
   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 },
   {  2,  8,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  8,  2,  2 },
   {  2,  8,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  8,  2,  2 },
   {  2,  8,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  8,  2,  2 },
   {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
   {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
   {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
   {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
   {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 } };

void DustManager::emit(const Point3F &pos, int kind, float)
{
   int lo = kind & 0xff;
   Resource<TS::Shape> res;
   int hi = (kind & 0xff00) >> 8;
   res = shapes[dustShape[hi][lo]];
   if ((bool)res)
   {
      if (pools[lo] == 0)
         makePool(lo);
      DustPool *pool = pools[lo];
      DustPuff *p;
      if (pool->freeHead != 0)
      {
         p = pool->freeHead;
         pool->freeHead = pool->freeHead->next;
         if (pool->freeHead == 0)
            pool->freeTail = 0;
         if (p->image.shape == 0)
         {
            p->image.transform.identity();
            p->image.shape = new TS::ShapeInstance(res, *rm);
            p->image.thread = p->image.shape->CreateThread();
            p->image.thread->setTimeScale(0.8L * p->image.thread->getSequence().fDuration);
         }
         if (pool->activeHead)
            pool->activeHead->prev = p;
         p->next = pool->activeHead;
         p->prev = 0;
         pool->activeHead = p;
         if (pool->activeTail == 0)
            pool->activeTail = p;
         p->image.transform.p = pos;
         p->timeLeft = 0.75f + rng.getFloat(0.2f);
         p->fadeDelay = 0.25f;
         p->image.thread->SetPosition(0);
         p->image.shape->setAlphaAlways(true, 1.0f);
         p->active = true;
      }
   }
}
