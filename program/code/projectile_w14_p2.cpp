// Reconstruction (part 2 of projectile_w14, Starsiege-only): retail 1.000 0x44c83c Projectile::spawnExplosion (vtable slot 60, 916 B). Names are GUESSES.
// Same shape as ESBeam::sub_492f58 (esBeamRenderImage_p11.cpp): explosion + debris on the side that may show it, else the cached sound.
#include "code/projectile_w14_vf.h"
#include <SimExplosion.h>
#include <SimDebris.h>
#include <SimExplosionTable.h>
#include <soundFX.h>

// 0x44c83c (guess 0.3 name spawnExplosion, from the declaration of explode 0x44bc0c): *def is the explosion id, a4 the id of the shooter object,
// arg selects the debris cloud. Server: remembers the explosion for the clients (b440 ...); client: SimExplosion (+ SimDebrisCloud); others: the sound.
void Projectile::spawnExplosion(Point3F *dir, Point3F *pos, int a4, int *def, char arg)
{
   int ok;
   if (*def > 0 && SimGame::get()->getManager(SimGame::SERVER) != manager && !b428 && !sub_44c720(manager, pos, a4))
      ok = false;
   else
      ok = true;
   if (*def > 0 && ok)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         b440 = true;
         p44c = *pos;
         p458 = *dir;
         i444 = *def;
         b441 = arg;
         ProjOwnerView *o = (ProjOwnerView *)manager->findObject(a4);
         if ((o->flags() & 0x200 | 0x4000) != 0)
            i448 = o->i314;
      }
      else
      {
         SimExplosion *ex = new SimExplosion(*def, -1);
         ex->setPosition(*pos);
         ex->setAxis(*dir, false);
         SimDebrisCloud *cloud;
         if (arg)
            cloud = new SimDebrisCloud(120.0f, 1, *pos, 0.0f, Point3F(0, 0, 0), 100.0f, *dir, 1.0471976f, Point3F(0, 0, 0), 10.0f);
         manager->addObject(ex);
         if (arg)
            manager->addObject(cloud);
      }
   }
   else
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && *def > 0)
      {
         int *snd = 0;
         ProjDefSnd *d = (ProjDefSnd *)data;
         if (d)
         {
            if (d->expId44 == *def)
               snd = &d->snd50;
            else if (*def == d->expId4c)
               snd = &d->snd58;
            else if (*def == d->expId48)
               snd = &d->snd54;
         }
         if (!snd)
         {
            int id = SimExplosionTable::lookup(*def, manager)->soundID;
            if (id > 0)
            {
               SimManager *m = manager;
               EulerF e(0, 0, 0);
               TMat3F tm;
               tm.p = *pos;
               e.makeMatrix(&tm);
               tm.flags |= TMat3F::Matrix_HasTranslation;
               Point3F vel(0, 0, 0);
               Sfx::Manager *fx = static_cast<Sfx::Manager *>(m->findObject(SimSoundFXObjectId));
               if (fx)
                  fx->playAt(id, tm, vel);
            }
         }
         else
         {
            if (*snd < 0)
               *snd = SimExplosionTable::lookup(*def, manager)->soundID;
            if (*snd > 0)
            {
               SimManager *m = manager;
               EulerF e(0, 0, 0);
               TMat3F tm;
               tm.p = *pos;
               e.makeMatrix(&tm);
               tm.flags |= TMat3F::Matrix_HasTranslation;
               Point3F vel(0, 0, 0);
               Sfx::Manager *fx = static_cast<Sfx::Manager *>(m->findObject(SimSoundFXObjectId));
               if (fx)
                  fx->playAt(*snd, tm, vel);
            }
         }
      }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      leaveSet();
}
