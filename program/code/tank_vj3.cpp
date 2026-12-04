// Reconstruction (Starsiege-only, draft; retail 1.000 0x434434-0x434784, 848 B): Tank::sub_434434, the transform event (processEvent case 0x405; the
// twin of Flyer::sub_43d630, flyer_vh3.cpp, adapted: Tank lifts the position until the box around it is free (no ground ray, no step limit), then
// clears the controls it has). A client-controlled Tank only stores the eye offset. Names GUESSES (0.2). tank_p.h lacks a float at +0xb68
// (a memset EmptyMember there): seen through a local view (REQUEST: tank_p.h names +0xb68 `float netB68`; Flyer fB78 is the twin).
#include "tank_p.h"
#include "simEv.h"
#include "simCollideable.h"

struct CamAxis { void sub_4843b0(float a, float b); };   // 0x4843b0: the name the swapped taggedClassESDestroyEvent.cpp defines (taggedClassESDestroyEvent_p.h:56); STAND-IN declaration, lead 161st
struct TankB68V { char pad[0xb68]; float b68; };

bool Tank::sub_434434(const SimEvent *ev)
{
   const SimObjectTransformEvent *e = (const SimObjectTransformEvent *)ev;
   TMat3F t = e->tmat;
   if (manager && manager == SimGame::get()->getManager(SimGame::SERVER))
   {
      float r = def->unk54;
      Point3F half(r, r, r);
      half *= 2.0f;
      SimContainer *root = static_cast<SimContainer *>(manager->findObject(7));
      SimContainerQuery query;
      query.id = getId();
      query.type = -1;
      query.mask = 0x4200;
      query.detail = 0;
      int i = 0;   // retail compares a register counter with 100 that is never incremented (GUESS: a loop bound left without its step)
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
   if (controlled)
      eyePos = e->tmat.p;
   else
   {
      setPosition(t, true);   // 0x586878 SimMovement::setPosition (swapped simMovement.obj; as tank_p4b.cpp; lead 161st)
      xform = getTransform();
      unk4f0 = unk4f4 = unkC98 = unk500 = unk9b4 = 0.0f;
      unkC8c = unk4f8 = 0.0f;
      if (axisB)
         ((CamAxis *) axisB)->sub_4843b0(0.0f, 0.25f);
      if (axisA)
         ((CamAxis *) axisA)->sub_4843b0(0.0f, 0.25f);
      unkCa4 = 0.0f;
      unk504 = 0.0f;
      vCbc.set(0, 0, 0);
      setLinearVelocity(Point3F(0, 0, 0));
      if (manager && manager == SimGame::get()->getManager(SimGame::SERVER))
      {
         ((TankB68V *)this)->b68 = lastStep - 1.0f;
         sub_43579c();
         setMaskBits(0x800);
      }
   }
   return false;
}
