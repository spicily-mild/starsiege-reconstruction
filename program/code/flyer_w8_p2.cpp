// Reconstruction (flyerw8 run, part 2; Flyer, Starsiege-only; retail 1.000 0x43bd18). Names are GUESSES (see flyer_w8_p.h).
// File bounds (evidence, flyerw8): the 1999 Flyer file starts at 0x43b080 (helper set 0x43b0a0, thread helpers 0x43b204/0x43b24c) and runs past 0x43e59c;
// swapped neighbours 0x43b4f4, 0x43c3cc, 0x43d630 sit inside it. The ray test is the pattern of esNavMarker.cpp (findLOS in container 7, mask 6).
#include <grdBlock.h>
#include <grdFile.h>
#include "code/flyer_w8_p.h"
#include "simGame.h"
#include "PlayerManager_p.h"
#include <m_mul.h>

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854

// 0x43bd18 (GUESS 0.2: the per-tick step of a Flyer: find the ground below (ray 32000 m down, kept in spinC90 as height above it), refresh the hull frame;
// on the server run the controls and the motion step, the vehicle script (once) and remember the acceleration; on a ghost run the ghost step)
void Flyer::sub_43bd18()
{
   SimContainerQuery query;
   query.box.fMin = (query.box.fMax = getTransform().p);
   query.box.fMax.z -= 32000.0f;
   query.mask = 6;
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   SimCollisionInfo info;
   if (root->findLOS(query, &info, 3)) {
      Point3F hit;
      m_mul(info.surfaces[0].position, info.surfaces.tWorld, &hit);
      spinC90 = getTransform().p.z - hit.z - halfExtent.z;
   } else
      spinC90 = 32000.0f;
   sub_43b53c();
   if (SimGame::get()->getManager(SimGame::SERVER) != manager) {
      if (isFlagged())
         sub_43bb64();
      else
         sub_43bc88();
      return;
   }
   {
      sub_43b290();
      Point3F oldVel = getLinearVelocity();
      if (notifyCE4.active04 && (!missionStarted || unk6c5b04))
         resetControls();
      else if (mode == 0) {
         if (notifyCE4.active04) {
            sub_43fa3c();
            sub_43c410(vD40.x, vD40.y, vD40.z);
            sub_43c7d4(fD4c);
         } else
            sub_43c7d4(unk4f0);
         sub_43bfec();
      }
      if (flagC8d && flagC8c && !flagC8e) {
         executeVehicleScript(this, 2, (char **)((const char *) &scr348), idString);
         flagC8e = 1;
      }
      sub_43b204();
      sub_4404ac();
      const Point3F &lv = getLinearVelocity();
      oldVel.x -= lv.x;
      oldVel.y -= lv.y;
      oldVel.z -= lv.z;
      float f = 1.0f / stepDelta;
      oldVel.x *= f;
      oldVel.y *= f;
      oldVel.z *= f;
      accelC94 = oldVel;
   }
}
