// Reconstruction (part c of the middle of the Vehicle file A, Starsiege-only; retail 1.000 0x475dc0-0x4760ac: the sphere damage sub_475dc0 and its two constants; a copy of the
// function of vehicle_p0.cpp; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>

// 0x475dc0 (GUESS name 0.2): damage to this vehicle from an explosion or a hit at *pos (the radius of the sphere and the damage as arguments): a SimDamageEvent of type 1 whose
// collision info is filled by testing a sphere at pos against the images of this vehicle (the first is replaced by the vehicle's own image); every image that is hit
// gets its own event, the damage of the first one is divided by the number of surfaces it was hit at
void Vehicle::sub_475dc0(const Point3F *pos, int id, float radius, float dmg)
{
   SimObject *target = manager->findObject(id);
   SimDamageEvent ev;
   ev.origin = id;
   ev.mv = getTransform().p;
   ev.mv -= *pos;
   ev.damageValue = dmg;
   ev.damageType = 1;
   ev.collisionInfo = new SimCollisionInfo;
   ev.collisionInfo->object = target;
   ev.collisionInfo->image = 0;
   Vehicle *tv = dynamic_cast<Vehicle *>(target);
   if (tv)
      ev.team = tv->unk428;
   SimCollisionSphereImage sphere;
   Vehicle *self = this;
   sphere.center = *pos;
   sphere.radius = radius;
   sphere.transform.identity();
   int saved = sub518.f44;
   SimCollisionImageQuery q;
   q.detail = SimCollisionImageQuery::High;
   processQuery(&q);
   CollImg *own = sub518.img48;
   own->xf10 = q.image[0]->transform;
   own->flag44 = 0;
   q.image[0] = (SimCollisionImage *)own;
   int i;
   SimCollisionImage **ip;
   for (i = 0, ip = q.image; i < q.count; ev.collisionInfo->surfaces.clear(), i++, ip++)
   {
      if (SimCollisionImage::test(&sphere, *ip, &ev.collisionInfo->surfaces))
      {
         ev.collisionInfo->imageIndex = i;
         if (i == 0 && ev.collisionInfo->surfaces.size() != 0)
            ev.damageValue = ev.damageValue / (float)ev.collisionInfo->surfaces.size();
         if (i != 0 && ev.collisionInfo->surfaces.size() != 0)
            ev.collisionInfo->surfaces.setSize(1);
         if (ev.collisionInfo->surfaces.size() != 0)
            sub_471854(&ev);
      }
   }
   sub518.img48->flag44 = 1;
   sub518.f44 = saved;
   delete ev.collisionInfo;
}

