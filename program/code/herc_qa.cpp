// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49b26c-0x49b5ec: processEvent, slot 8). Adapted from the matched Tank::processEvent
// (tank_p1g.cpp, 0x42f510); Herc has no 0x44b-style difference except the tail of case 0x40a (notifies the unkB34 trail object, retail 0x489c3c). All names GUESSES.
// herc_p.h does not declare the Vehicle members sub_471854 / sub_475b18 / the Herc 0x49ded4, so they are called here through free fastcall
// functions with the object first (same register convention as a member call). REQUEST to the lead: declare them as members in herc_p.h (as tank_p.h does).
#include "herc_p.h"
#include "SaveGame.h"
#include "hudManager_p.h"
extern void sub_489c3c(SimObject *self);   // 0x489c3c (Footprints::updateContainer, GUESS 0.3; esNavMarker_p.h clashes with herc_p.h)
#include <string.h>

// The class as in tank_p.h (Weapon.h cannot be included with herc_p.h: WeaponList/WeaponArray clash; REQUEST: herc_p.h should include it as tank_p.h does)
// retail 1.000 (vtable 0x6b90e8, 2026-11-22): the class overrides getClass, read, write, pack and unpack (the functions are in the
// Weapon file, 0x49a00c-0x49a1b4), so the 1999 declaration had DECLARE_PERSISTENT and the four out of line, as ESDestroyEvent.
class WeaponArrayMountEvent : public SimEvent
{
public:
   int   mount;                          // +0x20
   int   weaponType;                     // +0x24
   WeaponArrayMountEvent() { type = 0x44a; flags.set(1); flags.set(8); }
   DECLARE_PERSISTENT(WeaponArrayMountEvent);                             // slot 5 getClass, retail 0x49a00c
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, retail 0x49a014
   Persistent::Base::Error write(StreamIO &sio, int version, int user);   // slot 1, retail 0x49a070
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);     // slot 6, retail 0x49a170
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);   // slot 7, retail 0x49a0d8
};
extern bool sub_471854(Herc *self, const SimEvent *ev);   // 0x471854 (Vehicle member in retail)
extern bool sub_475b18(Herc *self, const SimEvent *ev);   // 0x475b18 (Vehicle member in retail)
extern bool sub_49ded4(Herc *self, const SimEvent *ev);   // 0x49ded4 (Herc member in retail, camera-mount event handler; GUESS)
extern void sub_465e34(IntRef *a, TMat3F *xf, float dt);      // 0x465e34 (GUESS 0.2: the timer event's step time)
struct HercEvent24 : public SimEvent { int a20; float b24; };

bool Herc::processEvent(const SimEvent *ev)
{
   if (isRemoved())
      return false;
   switch (ev->type)
   {
   case 0x433:
      return sub_471854(this, ev);
   case 0x401:
      return onSimMessageEvent((const SimMessageEvent *)ev);
   case 0x40b:
      return onSimActionEvent((const SimActionEvent *)ev);
   case 0x405:
      return sub_49ded4(this, ev);
   case 0x44b:
      return sub_475b18(this, ev);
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
         sub_465e34(&refA04, &xform, ((const HercEvent24 *)ev)->b24);
      if (unkB34)
         sub_489c3c(unkB34);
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
