// Reconstruction (partial file p26 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): moveToObject 0x426310 (retail 0x426310-0x42659c; the
// float literals 0x42658c-0x42659c are its constants: 1e-12 IsEqual epsilon, 25.0, 0.0, 1.0).
// Read aiManeuver.cpp for the file bounds. All names GUESSES. Evidence: the SimObject flags test (+0x10 & 3 = isRemoved), the type word (+0x48)
// masks 0x801200 (objects whose position is followed), 0x200 Vehicle / 0x801000 shape-like (radius chain), and for any other object the
// SimObjectTransformQuery (type 0x401, vtable slot 9 = processQuery) whose transform maps the offset to a world point for moveToPoint.
// The zero test is Tribes' Point3F::operator== (IsEqual per component: d*d < 1e-12).
#include "aiManeuver_p.h"

// 0x426310
void Navigator::moveToObject(SimObject *obj, Point3F *offset, int id)
{
   if (obj->isRemoved() == false)
   {
      if (tgt.target)
         self.vehicle->clearNotify(tgt.target);
      tgt.unk9e = false;
      if (obj->getType() & 0x801200)
      {
         tgt.target = obj;
         tgt.unk9e = (tgt.target->getType() & 0x200000) != 0;
         self.vehicle->deleteNotify(tgt.target);
         tgt.unk8c = 0;
         tgt.pos80 = *offset;
         goal.unk54 = 3;
         goal.unk6c = 0;
         goal.unk70 = 0;
         st170.unk178 = id;
         avoid.unkAc = 2;
         sub_425db4();
         if (tgt.pos80 == Point3F(0, 0, 0))
         {
            BitSet32 t1 = tgt.target->getType();
            if (t1 & 0x200)
               tgt.unk90 = 25.0f + ((NavShapeObj *)tgt.target)->node594->size->radius;
            else
            {
               BitSet32 t2 = tgt.target->getType();
               if (t2 & 0x801000)
                  tgt.unk90 = 25.0f + ((NavShapeObj *)tgt.target)->node5fc->size->radius;
               else
                  tgt.unk90 = 25.0f;
            }
         }
      }
      else
      {
         SimObjectTransformQuery q;
         q.tmat.identity();
         if (obj->processQuery(&q))
         {
            Point3F p;
            m_mul(*offset, q.tmat, &p);
            moveToPoint(&p, id);
         }
      }
      fl194.unk194 = true;
   }
}
