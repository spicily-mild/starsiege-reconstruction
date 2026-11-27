// Reconstruction (partial file p11 of esBeamRenderImage.cpp, retail 1.000 0x492f58: ESBeam explosion at a hit). Pass 3 (beam3, 2026-11-27e).
// File bounds: see esBeamRenderImage.cpp. Names are GUESSES (0.3). Shape: server side (or when 0x44c720 accepts) makes a SimExplosion for the
// explosion id (position, axis) and, when `debris` is set, a SimDebrisCloud; the client's other branch plays the cached sound of the record.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"
#include <SimExplosion.h>
#include <SimDebris.h>
#include <SimExplosionTable.h>
#include <soundFX.h>

extern bool sub_44c720(SimManager *mgr, const Point3F *pos, int arg);   // 0x44c720 (delinked, Projectile region; GUESS: a visibility/scope test)

void ESBeam::sub_492f58(BeamHit *hit, int expId, int arg, bool debris)
{
   bool ok = expId <= 0 || SimGame::get()->getManager(SimGame::SERVER) == manager || sub_44c720(manager, &hit->pos, arg);
   if (expId > 0 && ok)
   {
      SimDebrisCloud *cloud;
      SimExplosion *ex = new SimExplosion(expId, -1);
      ex->setPosition(hit->pos);
      ex->setAxis(hit->axis, false);
      if (debris)
      {
         cloud = new SimDebrisCloud(120.0f, 1, hit->pos, 0.0f, Point3F(0, 0, 0), 100.0f, hit->axis, 1.0471976f, Point3F(0, 0, 0), 10.0f);
      }
      manager->addObject(ex);
      if (debris)
         manager->addObject(cloud);
   }
   else if (SimGame::get()->getManager(SimGame::SERVER) != manager && expId > 0)
   {
      int *snd = 0;
      if (expId == data->expId44)
         snd = &data->snd50;
      else if (expId == data->expId4c)
         snd = &data->snd58;
      else if (expId == data->expId48)
         snd = &data->snd54;
      if (snd)
      {
         if (*snd <= 0)
            *snd = SimExplosionTable::lookup(expId, manager)->soundID;
         if (*snd > 0)
         {
            expId = *snd;
            EulerF e(0, 0, 0);
            SimManager *m = manager;
            TMat3F tm;
            const Point3F *pp = &hit->pos;
            tm.p = *pp;
            e.makeMatrix(&tm);
            tm.flags |= TMat3F::Matrix_HasTranslation;
            Point3F vel(0, 0, 0);
            Sfx::Manager *fx = static_cast<Sfx::Manager *>(m->findObject(SimSoundFXObjectId));
            if (fx)
               fx->playAt(expId, tm, vel);
         }
      }
   }
}
