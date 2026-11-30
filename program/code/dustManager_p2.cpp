// Reconstruction (Starsiege-only; part 2 of dustManager.cpp, run dust1, 2026-11-30). Retail 1.000 0x45c1dc-0x45c4ec: updatePuff, the timer
// event, processQuery/processEvent (replace the twin DustManager_45c3a8), clearPools, DustPuff ctor/dtor, DustPool ctor. All exact. Names GUESSES
// (see dustManager.h). The bytes at 0x45c28c-0x45c29e are the code-segment float constants of updatePuff (0, 0.4f, 1/0.4f as long double).
#include "dustManager.h"

bool DustManager::updatePuff(DustPuff *p, float dt)
{
   if (p->fadeDelay <= 0.0f)
   {
      if ((p->timeLeft -= dt) > 0.0f)
      {
         if (p->active)
         {
            float before = p->image.thread->getPosition();
            p->image.thread->AdvanceTime(dt);
            if (p->image.thread->getPosition() <= before)
               p->active = false;
         }
         if (p->timeLeft < 0.4f)
            p->image.shape->setAlphaAlways(true, (1 / (long double)0.4f) * p->timeLeft);
         return true;
      }
      return false;
   }
   p->fadeDelay -= dt;
   return true;
}

bool DustManager::onSimTimerEvent(const SimTimerEvent *ev)
{
   for (int i = 0; i < 15; i++)
   {
      DustPool *pool = pools[i];
      if (pool)
      {
         DustPuff *p = pool->activeHead;
         while (p)
         {
            DustPuff *next = p->next;
            if (!updatePuff(p, ev->timerInterval))
            {
               if (p->prev)
               {
                  if (p == pool->activeTail)
                     pool->activeTail = pool->activeTail->prev;
                  p->prev->next = p->next;
               }
               else
               {
                  if (p == pool->activeTail)
                     pool->activeTail = 0;
                  pool->activeHead = p->next;
               }
               if (p->next)
                  p->next->prev = p->prev;
               if (pool->freeTail)
               {
                  pool->freeTail->next = p;
                  pool->freeTail = pool->freeTail->next;
               }
               else
                  pool->freeHead = pool->freeTail = p;
               p->next = 0;
               p->prev = pool->freeTail;
            }
            p = next;
         }
      }
   }
   return true;
}

bool DustManager::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case SimRenderQueryImageType:
         return onSimRenderQueryImage(static_cast<SimRenderQueryImage *>(query));
   }
   return false;
}

bool DustManager::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimTimerEventType:
         return onSimTimerEvent(static_cast<const SimTimerEvent *>(event));
   }
   return false;
}

void DustManager::clearPools()
{
   for (int i = 0; i < 15; i++)
      if (pools[i])
         delete pools[i];
   memset(pools, 0, sizeof(pools));
}

DustPuff::DustPuff() : active(false)
{
   timeLeft = 0;
   next = 0;
   prev = 0;
   image.itype = SimRenderImage::Translucent;
   image.shape = 0;
   image.thread = 0;
}

DustPuff::~DustPuff()
{
   if (image.shape)
   {
      if (image.thread)
         image.shape->DestroyThread(image.thread);
      delete image.shape;
   }
}

DustPool::DustPool()
{
   freeHead = 0;
   freeTail = 0;
   activeHead = 0;
   activeTail = 0;
}

