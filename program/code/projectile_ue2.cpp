// Reconstruction (partial file ue2 of projectile, Starsiege-only): retail 1.000 0x44cc60, Projectile::onAdd (virtual slot 13).
// 160th wg_proj_b. Names are GUESSES (0.2): projFollowId (0x6b9cc8), projSoundObj (0x6b9ccc, as projectile_q2.cpp), projDetail (0x6c785c).
#include "code/projectile_ue.h"
#include "simGuiTSCtrl.h"
#include "forceScopeHandler_p.h"

extern int projFollowId;    // retail 0x6b9cc8 (GUESS): the object id the view follows
extern int projSoundObj;    // retail 0x6b9ccc (GUESS): the id of the object the view showed before
extern bool projDetail;     // retail 0x6c785c (GUESS): a detail setting

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854

bool Projectile::onAdd()
{
   if (b483)
   {
      spawnExplosion(&p458, &p44c, i448, &i444, b441);
      return SimMovement::onAdd();
   }
   if (data->b128)
      type.set(0x1000000);
   if (data->b108)
      type.set(0x20000000);
   if (!SimMovement::onAdd())
      return false;
   if (!id)
      manager->assignId(this, 0);
   if (isGhost() && (((unsigned) i200 > 0x800 && i200 == projFollowId) || (b428 && projFollowId)))
   {
      SimGui::TSControl *ts = dynamic_cast<SimGui::TSControl *>(manager->findObject(0x28b));
      if (ts)
      {
         SimObject *o = ts->getObject();
         BitSet32 ot = o->getType();
         if (ot & 0x100)
            projFollowId = 0;
         else
         {
            projSoundObj = o->getId();
            ts->setObject(this, 0);
            projFollowId = 0;
            b1fc = true;
         }
      }
   }
   if (shooter)
      deleteNotify(shooter);
   addToSet(0xc);
   vfunc55();
   if (data->b7c && SimGame::get()->getManager(SimGame::SERVER) != manager)
      vfunc56();
   b481 = false;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      addToSet("MissionCleanupGroup");
      if (b428)
         ForceScopeHandler::find(manager)->addSquadMember((Vehicle *) this);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && data->f80 > 0.0f && projDetail)
   {
      b3a8 = true;
      addToSet(0xe);
   }
   SimContainer *none = 0;
   SimContainer *c = findObject(manager, 7, none);
   c->addObject(this);
   if (b428 && shooter)
   {
      const Point3F *mp = &getTransform().p;
      const Point3F *sp = &((SimMovement *) shooter)->getTransform().p;
      Point3F d = *mp;
      d -= *sp;
      float dist = d.len();
      f430 = 0.1f * dist;
      if (v42c)
         v42c->aiArtilleryFired(id);
   }
   return true;
}
