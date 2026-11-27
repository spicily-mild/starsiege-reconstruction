// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42f510-0x42f884: processEvent). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in hudExtra)
#include <string.h>

extern void sub_465e34(IntRef *a, TMat3F *xf, float dt);      // 0x465e34 (GUESS 0.2: the timer event's step time)
// was `extern bool hudExtra;` (stand-in for 0x74d85c): it is gSaveGame.flag16f0 (SaveGame 0x74c16c + 0x16f0, sizeof 0x16f4 so gSaveGame2 0x74d860 follows)

// 0x42f510 (vtable slot 8, a start the function list misses: inside 0x42f278): the events, by type (the Tribes SimTypeRange numbers)
bool Tank::processEvent(const SimEvent *ev)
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
      return sub_434434(ev);
   case 0x44b:
      return sub_475b18(ev);
   case 0x44a:
      if (isGhost())
      {
         const WeaponArrayMountEvent *src = (const WeaponArrayMountEvent *)ev;
         WeaponArrayMountEvent *me = new WeaponArrayMountEvent;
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
         sub_465e34(&refA04, &xform, ((const TankEvent24 *)ev)->b24);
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
            h->show(0xc);
            h->show(0xf);
            h->show(0xe);
            h->show(0xd);
            if (gSaveGame.flag16f0)
               h->show(0x10);
            if (refA04.get() != 0)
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
