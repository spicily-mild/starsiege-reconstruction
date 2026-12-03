// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x437b6c: processEvent, vtable slot 8). Names are GUESSES (see flyer_rb.h).
// Twin of Tank::processEvent (tank_p1g.cpp); differences: 0x454/0x464 go to the tracker handlers, 0x44b is not handled here.
#include "code/flyer_rb.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c
#include "hudManager_p.h"              // SimGui::HudManager

extern void sub_465e34(IntRef *a, TMat3F *xf, float dt);      // 0x465e34 (stand-in as tank_p1g.cpp: ShieldState::tick)
struct FlyerEvent24 : public SimEvent { int a20; float b24; };   // the timer event: step time at +0x24 (as TankEvent24)

// 0x437b6c
bool Flyer::processEvent(const SimEvent *ev)
{
   if (isRemoved())
      return false;
   switch (ev->type)
   {
   case 0x433:
      return sub_471854(ev);
   case 0x401:
      return onSimMessageEvent((const SimMessageEvent *)ev);
   case 0x40b:
      return onSimActionEvent((const SimActionEvent *)ev);
   case 0x405:
      return sub_43d630(ev);
   case 0x44b:
      return sub_475b18(ev);
   case 0x454:
      return sub_44006c(ev);
   case 0x464:
      return sub_4400a0(ev);
   case 0x44a:
      if (isGhost())
      {
         const WeaponArrayMountEvent *src = (const WeaponArrayMountEvent *)ev;
         WeaponArrayMountEvent *me = new WeaponArrayMountEvent;
         me->type = 0x44a;
         me->flags.set(1);
         me->flags.set(8);
         me->mount = src->mount;
         me->weaponType = src->weaponType;
         me->address.set(0x800, 0x800);
         manager->postCurrentEvent(me);
         return true;
      }
      else
      {
         setMaskBits(0x80);
         return weapons->processEvent(ev);
      }
   case 0x40a:
      onSimTimerEvent();
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || isFlagged())
         sub_465e34(&sub0a04.ref, &xform, ((const FlyerEvent24 *)ev)->b24);
      return true;
   case 0x403:
      if (mode == 0)
         Vehicle::processEvent(ev);
      break;
   case 0x414:
      controlled = true;
      {
         SimGui::HudManager *h = dynamic_cast<SimGui::HudManager *>(manager->findObject(0x28b));
         if (h)
         {
            h->setVehicle(this);
            h->show(2);
            h->show(1);
            h->show(3);
            h->show(6);
            h->show(7);
            h->show(0xf);
            h->show(0xe);
            h->show(0xd);
            if (sub0a04.ref.get() != 0)
               h->show(5);
         }
      }
      aimVec.set(0, 0, 0);
      Vehicle::processEvent(ev);
      break;
   case 0x415:
      {
         SimGui::HudManager *h = dynamic_cast<SimGui::HudManager *>(manager->findObject(0x28b));
         if (h)
            h->setVehicle(0);
      }
      controlled = false;
      break;
   default:
      return Vehicle::processEvent(ev);
   }
   return true;
}
