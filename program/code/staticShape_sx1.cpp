// Reconstruction (sx_static 2026-12-03): retail 1.000 0x451aa8 StaticShape::spawnExplosion (vtable slot 55, 2044 B), from the not-worked list of staticShape_p1.cpp / we_static report.
// Names are GUESSES (staticShape_p.h). Evidence (retdis/ghidra export): the first call sets destroyedNotified (+0x67f); on a client manager only, and only the first time, up to three
// SimExplosion(effectId[i], -1) are put at the shape's lPosition (+0x188, SimMovement) with axis (0,0,1) and detonation time effectTime[i]; then the fire objects explObj[i] whose time
// is below 0.05 s get a message -1; then, when smokeOn and the shape instance exist, the destroyed-state debris: the detail "debris<n>" chosen from the distance to the player object
// of the manager's object 0x27c (+0x68, GUESS 0.2: a pointer to a SimMovement-like object whose position is at +0xbc), a SimPartDebrisCloud over the shape instance with the static
// SimDebrisPartInfo table at 0x6ba20c (ssDebrisInfo) and every part tuned with f720/f724/f728/f72c/f730 (GUESS names).
#include "staticShape_p.h"
#include "simExplosion.h"
#include "SimPartDebris.h"
#include "simDebris.h"
#include "m_random.h"
#include <m_mul.h>
#include <m_base.h>

extern SimDebrisPartInfo ssDebrisInfo[];   // 0x6ba20c (the file's debris table, see staticShape_p1.cpp)
extern Random ssRandom;                    // 0x71ea40

class Object27cViewer : public SimObject   // the manager's object 0x27c (GUESS 0.1; see esCSDelegate.cpp's Object27c)
{
public:
   char pad[0x68 - 0x4c];
   SimMovement *player;                     // +0x68
};

// HEADER REQUEST: SimDebrisCloud::database (protected, retail +0x120, its debrisList VectorPtr<SimDebris*> at +0x124) needs a public accessor; local overlay meanwhile
struct CloudView
{
   char pad[0x124];
   VectorPtr<SimDebris *> debrisList;
};

void StaticShape::spawnExplosion()
{
   char was = destroyedNotified;
   destroyedNotified = true;
   if (manager && SimGame::get()->getManager(SimGame::SERVER) != manager && !was)
   {
      if (effectId[0] > 0)
      {
         SimExplosion *ex0 = new SimExplosion(effectId[0], -1);
         ex0->setPosition(getLinearPosition());
         ex0->setAxis(Point3F(0, 0, 1), false);
         manager->addObject(ex0);
         ex0->setDetonationTime(effectTime[0]);
      }
      if (effectId[1] > 0)
      {
         SimExplosion *ex1 = new SimExplosion(effectId[1], -1);
         ex1->setPosition(getLinearPosition());
         ex1->setAxis(Point3F(0, 0, 1), false);
         manager->addObject(ex1);
         ex1->setDetonationTime(effectTime[1]);
      }
      if (effectId[2] > 0)
      {
         SimExplosion *ex2 = new SimExplosion(effectId[2], -1);
         ex2->setPosition(getLinearPosition());
         ex2->setAxis(Point3F(0, 0, 1), false);
         manager->addObject(ex2);
         ex2->setDetonationTime(effectTime[2]);
      }
      if (explId[0] > 0)
         startDestruction();
      if (explObj[0] && (float)explTime[0] < 0.05f)
         SimMessageEvent::post(explObj[0], manager->getCurrentTime(), -1);
      if (explObj[1] && (float)explTime[1] < 0.05f)
         SimMessageEvent::post(explObj[1], manager->getCurrentTime(), -1);
      if (explObj[2] && (float)explTime[2] < 0.05f)
         SimMessageEvent::post(explObj[2], manager->getCurrentTime(), -1);
      if (smokeOn && shapeInst)
      {
         ESShapeInstance *si = shapeInst;
         Object27cViewer *viewer = (Object27cViewer *)manager->findObject(0x27c);
         SimMovement *pl = viewer->player;
         int detail;
         if (pl)
         {
            const Point3F &pa = getTransform().p;
            const Point3F &pb = pl->getTransform().p;
            Point3F d = pa - pb;
            float d2 = m_dot(d, d);
            float inv;
            if (d2 < 1.0f)
               inv = 1.0f;
            else
               inv = m_invsqrtf(d2);
            float rad = si->getShape().fRadius;
            float sz = 1188.0f * rad * 0.4f * inv;
            detail = si->getShape().selectDetail(sz);
         }
         else
            detail = 0;
         if (detail >= 0)
         {
            int found = -1;
            char *nm = "debris0";
            while (detail >= 0 && found < 0)
            {
               nm[6] = (char)('0' + detail);
               found = si->getShape().findDetail(nm);
               detail--;
            }
            if (found < 0)
               found = 0;
            si->setDetailLevel(found);
            si->animate();
            Point3F p;
            m_mul(impulseOffset, getTransform(), &p);
            SimPartDebrisCloud *cloud = new SimPartDebrisCloud(si, getTransform(), p, &ssDebrisInfo[0], Point3F(0, 0, 0), debrisId, Point3F(0, 0, 0), 1000.0f);
            manager->addObject(cloud);
            VectorPtr<SimDebris *> &dl = ((CloudView *)cloud)->debrisList;
            for (int i = 0; i < dl.size(); i++)
            {
               float r = 1.0f;
               if ((float)ssRandom.getInt() * 2.3283064e-10f * r + 0.0f < f724)
               {
                  dl[i]->setCollisionMask(0);
                  dl[i]->setExplosion(0);
                  dl[i]->setDuration(10.0f);
               }
               else
               {
                  dl[i]->setDuration(f720);
                  dl[i]->setSinkDepth(f730);
                  dl[i]->setExplodeProbability(f728);
                  dl[i]->setElasticity(f72c);
               }
            }
         }
      }
   }
}
