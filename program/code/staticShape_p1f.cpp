// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x4522a4-0x4527d4: playExplosion, startDestruction, postSelfDestruct, spawnDebrisBurst). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x4522a4 (GUESS name 0.3): starts explosion fire 1, 2 or 3 on this shape
void StaticShape::playExplosion(int which)
{
   if (manager)
   {
      int t;
      int fireId;
      Point3F pos;
      switch (which)
      {
      case 1:
         fireId = explId[0];
         t = explTime[0];
         pos = explPos[0];
         break;
      case 2:
         fireId = explId[1];
         t = explTime[1];
         pos = explPos[1];
         break;
      case 3:
         fireId = explId[2];
         t = explTime[2];
         pos = explPos[2];
         break;
      default:
         return;
      }
      if ((float)t < 0.05f)
      {
         if (destroyedNotified)
            return;
         t = 36000;
      }
      const SimFireRecord *rec = SimFireTable::lookup(fireId, manager);
      if (rec)
      {
         SimFire *f = new SimFire(rec, (float)t);
         f->setObject(this, pos);
         Point3F smokeVel(0, 0, 15.0f);
         f->setSmokeVel(smokeVel);
         manager->addObject(f);
         deleteNotify(f);
         switch (which)
         {
         case 1:
            explObj[0] = f;
            break;
         case 2:
            explObj[1] = f;
            break;
         case 3:
            explObj[2] = f;
            break;
         }
      }
   }
}

// 0x452428 (GUESS name 0.3): the shape is about to be destroyed: schedules the explosion fires and tells the script
void StaticShape::startDestruction()
{
   if (!exploding && manager)
   {
      exploding = true;
      setShapeFlag(0x10);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         if (m_currentDamage < m_sustainableDamage)
            postSelfDestruct();
      }
      else
      {
         if (SimGame::get()->getManager(SimGame::SERVER) != manager)
         {
            if (explId[0])
               playExplosion(1);
            if (explId[1])
               SimMessageEvent::post(this, (float)explDelay[0] + manager->getCurrentTime(), 0x82);
            if (explId[2])
               SimMessageEvent::post(this, (float)explDelay[1] + manager->getCurrentTime(), 0x83);
         }
         callFn(2, &fn[3], idString);
      }
   }
}

// retail's SimManager::postEvent(SimObject *, SimEvent *) inline (Tribes' header calls the non-virtual one; retail goes through the vtable, slot 20)
inline void StaticShape::postToManager(SimEvent *ev)
{
   ev->address.set(this);
   ((SimObject *)manager)->postEvent(ev, false);
}

// 0x4525ec (GUESS name 0.3): posts the self-destruct damage event (type 2) to this shape one second from now
void StaticShape::postSelfDestruct()
{
   SimDamageEvent *ev = new SimDamageEvent;
   ev->damageType = 2;
   ev->damageValue = selfDamage;
   ev->collisionInfo = 0;
   ev->origin = id;
   ev->mv = Point3F(0, 0, 0);
   ev->time = manager->getTargetTime() + 1.0f;
   postToManager(ev);
}

// 0x4526e4 (GUESS name 0.3): radius damage around the wreck when the destruction delay is long enough
void StaticShape::spawnDebrisBurst()
{
   if (selfDestructDelay >= 1.0f)
   {
      SimDamageEvent ev;
      ev.origin = -1;
      ev.damageType = 2;
      ev.damageValue = selfDestructDelay;
      ssRadiusDamage(&getTransform().p, Point3F(0, 0, 0), ssDamageTable, shapeInst->getShape().fRadius * 1.5f, 1000.0f, &ev, -1, manager);
   }
}
