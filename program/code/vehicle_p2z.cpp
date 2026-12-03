// Reconstruction (draft of the functions of the Vehicle file B that are not exact, Starsiege-only; NOT swapped: aiRangeScale 0x47d8cc, aiUpdateTarget 0x47d93c and canSee 0x47e648 are at the stop rule, see the comments; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include "BayesNet.h"
#include <stdlib.h>
#include "simCollision.h"
#include "simContainer.h"

// 0x47d2c8 aiSetMountInputs is written in vehicle_p2i.cpp. NOT WRITTEN (what the retail 1.000 code does; read from the decompilation, x87-heavy, about 60 callees of unknown classes; vehicle_p.h has their member declarations):
// - 0x47d2c8 (1,540 B, aiSetMountInputs, GUESS 0.3): called per mount by aiFire; fills the mount's fire-net inputs (mountAI[i]: +0x24 "Weapon Ready" = 0 first; when the
//   weapon is ready (ready flag +0x58, manager time >= nextFireTime) and the mount flag at +0x30 is set: the distance to the target (aiRangeScale) against the projectile's
//   range +0x6c / min range +0x70; a cooldown weapon adds 1 and its readiness; an ammunition weapon adds ammo/ammoPerShot; others the charge fraction (0x4983d0) and
//   the reactor energy (0x47b08c, 0x54cb44..); the angle to the target through m_dot (0x64d4c1) and acos-like 0x64adea; the hit chance weight 0x47d8bc/0x47d8b0 by hasCooldown;
//   the result / (n + 2) is stored at +0x24; artillery vehicles (def +0x110) store 1/0 from the angle test).
// - 0x47dae4 aiChooseTarget and 0x47e1ac aiChooseTargetPart are written in vehicle_p2j.cpp (vehai2, 2026-12-02; not exact, see the report recon/notes/reports/vehai2_2026-12-02.md).
// - 0x47e7a8 (2,092 B, chooseManeuver as vehicleOrders.h names it, GUESS 0.6): sets the 30 maneuver-net inputs (+0x774..+0x7e8, the maneuver net at +0x76c), evaluates it and
//   picks the maneuver (circle, flank, zigzag, snipe, ram, straffe, straightstop) with the highest output; it calls getChargeFraction (0x4983d0) and the targeting helpers.

// 0x47d8cc aiRangeScale moved to vehicle_p2i.cpp (vehai1, 2026-12-02), with aiSetMountInputs 0x47d2c8 (written there, not exact).

// 0x47d93c (GUESS name Vehicle::aiUpdateTarget): picks a target; a new one is announced to the scripts and becomes an attack order; a vehicle without
// the artillery mode that has a target and a high retreat output gets a retreat order
void Vehicle::aiUpdateTarget()
{
   Obj604 *t = aiChooseTarget();
   if (flags750.test(0x10000000))
      setTarget(t);
   else
   {
      if (t != unk604)
      {
         int id = t ? t->getId() : 0;
         if (t && unk604 == 0 && t->getType().test(0x10000))
            playOrderSound(0x1f, 1, 0.25f, 0, 0);
         char buf[12];
         itoa(id, buf, 10);
         executeVehicleScript(this, 3, scriptC, idString, buf);
         pushAttack(id);
      }
      if (def->smooth == 0 && unk604 != 0)
      {
         aiEvaluateRetreat();
         if (ai_retreat > 0.6)
         {
            pushRetreat(0, 0);
            playOrderSound(0x1c, 2, 0.25f, 3.0f, 0);
         }
      }
   }
}

// 0x47e648 (GUESS name Vehicle::canSee): a line from the vehicle's position to `to` finds the object with id `objId` first (always true for the
// artillery mode, where the vehicle does not need to see its target)
bool Vehicle::canSee(const Point3F *to, int objId)
{
   if (def->smooth)
      return true;
   SimCollisionInfo info;
   SimContainerQuery query;
   query.id = getId();
   query.type = -1;
   query.mask = -1;
   Point3F start;
   sub_4bd0d0(this, &start);
   query.box.fMin = start;
   query.box.fMax = *to;
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   return root->findLOS(query, &info, 2) && objId == info.object->getId();
}

