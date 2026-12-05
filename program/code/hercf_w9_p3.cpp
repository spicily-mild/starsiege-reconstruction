// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49ded4, 856 B). Tank twin 0x434434 (tank_vj3.cpp, swapped), adapted. Names GUESSES (0.2).
// Processed event 0x405 (SimObjectTransformEvent), called from Herc::processEvent as the extern sub_49ded4 (herc_qa.cpp keeps that name).
// On the server the position is lifted (z += 10, no ground ray) until the box around it is free; a controlled Herc only stores the eye offset;
// otherwise the transform is set and the controls cleared.
#include "hercf_w9_p.h"
#include "simEv.h"
#include "simCollideable.h"

bool sub_49ded4(Herc *self, const SimEvent *ev)
{
   HercF9 *h = (HercF9 *)self;
   const SimObjectTransformEvent *e = (const SimObjectTransformEvent *)ev;
   TMat3F t = e->tmat;
   if (h->mgr() && h->mgr() == SimGame::get()->getManager(SimGame::SERVER))
   {
      float r = h->def->unk54;
      Point3F half(r, r, r);
      half *= 2.0f;
      SimContainer *root = static_cast<SimContainer *>(h->mgr()->findObject(7));
      SimContainerQuery query;
      query.id = h->getId();
      query.type = -1;
      query.mask = 0x4200;
      query.detail = 0;
      int i = 0;   // retail compares a register counter with 100 that is never incremented (as the Tank twin)
      while (i < 100)
      {
         query.box.fMin = t.p;
         query.box.fMin -= half;
         query.box.fMax = t.p;
         query.box.fMax += half;
         SimContainerList list;
         root->findIntersections(query, &list);
         if (list.size() == 0)
            break;
         t.p.z += 10.0f;
      }
   }
   if (h->controlled)
      h->eyePos = e->tmat.p;
   else
   {
      h->setPosition(t, true);
      h->xform = h->getTransform();
      h->unk4f0 = h->unk4f4 = h->unkCd8 = h->unk500 = h->unk9b4 = 0.0f;
      h->unkCcc = h->unk4f8 = 0.0f;
      h->unkCc4 = 0;
      if (h->axisB)
         ((CamAxis *) h->axisB)->sub_4843b0(0.0f, 0.25f);
      if (h->axisA)
         ((CamAxis *) h->axisA)->sub_4843b0(0.0f, 0.25f);
      h->unkCe4 = 0;
      h->unk504 = 0.0f;
      h->vCf8.set(0, 0, 0);
      h->setLinearVelocity(Point3F(0, 0, 0));
      if (h->mgr() && h->mgr() == SimGame::get()->getManager(SimGame::SERVER))
      {
         h->wv()->b6c = h->lastStep - 1.0f;
         h->sub_4a3534();
         h->setMaskBits(0x800);
      }
   }
   return false;
}
