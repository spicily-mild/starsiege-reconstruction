// Reconstruction (draft, GUESS name Vehicle::placeAtNavigatorClear, retail 1.000 0x478f90, 876 B).
#include "code/vehicle_vm_p.h"
#include "staticShape_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
float tmatHeading(TMat3F *tm);   // 0x4793e0 (vehicle_p1e.cpp)
struct RadView { char pad[0x50]; float radius; float plus(float r) { return radius + r; } };

void Vehicle::placeAtNavigatorClear()
{
   float h;
   int tries;
   float z;
   TMat3F m;
   Point3F pos;
   EulerF e;
   Point3F step;
   TMat3F *x;
   nav->sub_42d800(&m, &pos);
   x = &xform;
   h = tmatHeading(&m);
   e.x = 0;
   e.y = 0;
   e.z = h;
   x->p = pos;
   e.makeMatrix(x);
   x->flags |= 2;
   tries = 0;
   if (sub_4760ac(&xform.p, &z))
      xform.p.z = z + 0.5f;
   else
      xform.p.z = m.p.z;
   collisionMask &= ~2;
   SimMovement::ImageList list;
   getImageList(xform.p, &list);
   while (list.size() && tries < 20)
   {
      SimMovement::ObjectImage *it = list.begin();
      while (it != list.end())
      {
         BitSet32 t = it->object->getType();
         if (t & 0x200)
         {
            float sum = ((RadView *)*(void **)((char *)&sub518 + 0x4c))->plus(((RadView *)*(void **)((char *)it->image + 0x4c))->radius);
            Point3F d = getTransform().p;
            d -= ((SimMovement *)it->object)->getTransform().p;
            if (m_Point3F_len(&d) - sum > 0.1f)
            {
               list.erase(it - list.begin());
               continue;
            }
         }
         it++;
      }
      if (!list.size())
         break;
      if (tries == 0)
      {
         step.x = xform.p.x - m.p.x;
         step.y = xform.p.y - m.p.y;
         step.z = 0;
         m_Point3F_normalizef(&step);
         step.x *= 10.0f; step.y *= 10.0f; step.z *= 10.0f;
      }
      xform.p.x += step.x;
      xform.p.y += step.y;
      xform.p.z += step.z;
      if (sub_4760ac(&xform.p, &z))
         xform.p.z = z + 0.5f;
      else
         xform.p.z = m.p.z;
      tries++;
      list.clear();
      getImageList(xform.p, &list);
   }
   setPosition(xform, true);   // was sub_586878 (stand-in for SimMovement::setPosition), 2026-12-04
   collisionMask |= 2;
   nav->sub_4260cc();
}
