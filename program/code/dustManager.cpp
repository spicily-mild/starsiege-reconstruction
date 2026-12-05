// Reconstruction (Starsiege-only; draft, run dust1, 2026-11-30). Retail 1.000 0x45bb1c-0x45c6c0 (whole file candidate; end at the
// TaggedClass<DustManager> vfunc 0x45c6c0). Every name is a GUESS (see dustManager.h). Bounds evidence: 0x45bb1c is the first user of the
// vtable 0x6c3aec (the DustManager ctor); the file ends with the static init/dtor pair of DustManager::t (0x45c54c/0x45c594), the
// Resource<TS::Shape>::Resource out-of-line ctor (0x45c5a4, used by the array ctor of the DustManager ctor), the type descriptor block
// (0x45c5ac-0x45c6a0), the TaggedClass create thunk 0x45c6a0 and vfunc 0x45c6c0. 0x45c6dc (48 B, calls 0x58bd0c) belongs to the next file.
#include "dustManager.h"

DustManager::DustManager()
{
   containerMask = 0;
   id = 0x28e;
}

DustManager::~DustManager()
{
}

DustManager *DustManager::get(SimManager *mgr)
{
   return (DustManager *)mgr->findObject(0x28e);
}

bool DustManager::onAdd()
{
   const char *names[11] = { 0, "fx_dust_bl.dts", "fx_dust_br.dts", "fx_dust_gr.dts", "fx_dust_or.dts", "fx_dust_yl.dts",
                             "fx_dust_lbl.dts", "fx_dust_lgr.dts", "fx_dust_dbr.dts", "fx_dust_dor.dts", "fx_dust_dyl.dts" };
   ResourceObject *obj;
   if (Parent::onAdd())
   {
      rm = SimResource::get(manager);
      for (int i = 1; i < 10; i++)
      {
         obj = rm->load(names[i], true);
         shapes[i] = obj;
      }
      memset(pools, 0, sizeof(pools));
      addToSet(SimRenderSetId);
      addToSet(SimTimerSetId);
      return true;
   }
   return false;
}

void DustManager::onRemove()
{
   clearPools();
   Parent::onRemove();
}

void DustManager::makePool(int kind)
{
   DustPool *pool = new DustPool;
   DustPuff *p;
   for (int i = 0; i < 50; i++)
   {
      if (pool->freeTail == 0)
      {
         p = new DustPuff;
         pool->freeHead = pool->freeTail = p;
      }
      else
      {
         p = new DustPuff;
         pool->freeTail->next = p;
         p->prev = pool->freeTail;
         pool->freeTail = p;
      }
   }
   pools[kind] = pool;
}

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

// run dust2: retail 0x45bd48 has a 4th, unused stack argument (ret 4; the caller 0x4a0846 pushes [obj+0x230]); needs header request
// `void emit(const Point3F &pos, int kind, int unused)`. Strict try_func is SAME-SHAPE with that signature (see dustManager_p1b.cpp, macro stand-in).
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

bool DustManager::onSimRenderQueryImage(SimRenderQueryImage *q)
{
   TS::Light *light = 0;
   ColorF saveAmbient, saveDirectional;
   TSRenderContext *rc = q->renderContext;
   TS::SceneLighting *lights = rc->getLights();
   manager->findObject(7);
   saveAmbient = lights->getAmbientIntensity();
   if (lights->size() > 0)
   {
      light = (*lights)[0];
      saveDirectional.set(light->fLight.fRed, light->fLight.fGreen, light->fLight.fBlue);
   }
   q->count = 0;
   Point3F camPos = rc->getCamera()->getTCW().p;
   extern float fxDetail;
   if (fxDetail >= 0.3f)
   {
      float range = 1500.0f * fxDetail;
      range *= range;
      for (int i = 0; i < 15 && q->count < 256; i++)
      {
         if (pools[i])
            for (DustPuff *p = pools[i]->activeHead; p && q->count < 256; p = p->next)
            {
               Point3F d;
               d = p->image.transform.p - camPos;
               if (m_dot(d, d) < range)
               {
                  p->image.faceCamera(*rc);
                  p->image.setSortValue(rc->getCamera());
                  q->image[q->count++] = &p->image;
               }
            }
      }
   }
   lights->setAmbientIntensity(saveAmbient);
   if (light)
      light->setIntensity(saveDirectional);
   return true;
}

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

DustPool::~DustPool()
{
   while (activeHead)
   {
      DustPuff *p = activeHead;
      activeHead = p->next;
      delete p;
   }
   while (freeHead)
   {
      DustPuff *p = freeHead;
      freeHead = p->next;
      delete p;
   }
}

IMPLEMENT_PERSISTENT_TAG(DustManager, 0x28e);
