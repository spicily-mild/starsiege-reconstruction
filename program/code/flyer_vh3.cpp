// Reconstruction (partial file of the Flyer; retail 1.000 0x43d630). Names are GUESSES (see flyer_rc.h / flyer_vh.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_vh.h"
#include "simEv.h"

// 0x43d630 (GUESS 0.2: processEvent case 0x405, the transform event: a ghost only stores the eye offset; otherwise the transform is
// taken, on the server lifted above the ground (a short ray test of up to 100 steps), the position set, the controls reset)
bool Flyer::sub_43d630(const SimEvent *ev)
{
   if (controlled) {
      eyePos = ((const SimObjectTransformEvent *)ev)->tmat.p;
      return false;
   }
   xform = ((const SimObjectTransformEvent *)ev)->tmat;
   if (manager && manager == SimGame::get()->getManager(SimGame::SERVER)) {
      float z;
      if (sub_4760ac(&xform.p, &z) && xform.p.z - z < fD58)
         xform.p.z = z + fD58;
      float r = ((FlyerDef *)def)->f20c;
      Point3F half(r, r, r);
      half *= 2.0f;
      SimContainer *root = static_cast<SimContainer *>(manager->findObject(7));
      SimContainerQuery query;
      query.id = getId();
      query.type = -1;
      query.mask = 0x4200;
      query.detail = 0;
      int i = 0;
      while (i++ < 100) {
         query.box.fMin = xform.p;
         query.box.fMin -= half;
         query.box.fMax = xform.p;
         query.box.fMax += half;
         SimContainerList list;
         root->findIntersections(query, &list);
         if (list.size() == 0)
            break;
         xform.p.z += 10.0f;
      }
   }
   setPosition(xform, true);   // 0x586878 SimMovement::setPosition (swapped simMovement.obj; as tank_p4b.cpp; lead 161st)
   resetControls();
   setLinearVelocity(Point3F(0, 0, 0));
   if (manager && manager == SimGame::get()->getManager(SimGame::SERVER)) {
      fB78 = lastStep - 1.0f;
      sub_4404ac();
      setMaskBits(0x800);
   }
   return false;
}
