// Reconstruction (part 2 of the Vehicle file A event handlers, Starsiege-only; retail 1.000 0x46ab2c-0x46b474: baseMessageEvent, the handler of the SimMessageEvent (type 0x401) messages 0..0x18;
// matcher vehw14, 2026-12-05). The name baseMessageEvent is the survey's GUESS (0.2); Herc::onSimMessageEvent (0x49be10) is the derived class's twin. Messages (read off the retail jump table): 0 sets mode 2;
// 2..4 setMode(msg); 5 and 6 find the terrain; 7, 9..0x10 play a sound; 8 and 0x15 kill/respawn; 0x11..0x14, 0x17 call the Artillery* scripts (itoa of the id of the object at +0x604); 0x16 onSPClientInit; 0x18 clearAmmo.
// Own literals 0x6c5cbf-0x6c5d50 ("ArtilleryMissed" ... "focusClient();", "TargetDestroyed" (0x6c5d40, used by 0x46b6f8 too: belongs to whichever part holds both)).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_w14_p.h"
#include "soundFX.h"
#include "console.h"
#include "simTagDictionary.h"
#include "PlayerManager.h"
#include "actionCoordinator.h"
#include "simTerrain.h"
#include <stdlib.h>
#include <m_mat3.h>

// Vehicle members that vehicle_p.h has no name for (a pad region), seen through this view until the header names them (REQUEST: ints at +0x5f4 and +0x640; GUESS 0.2:
// cases 5/6 store the terrain also at +0x5f4 and deleteNotify it, case 0x17 reads a pending value at +0x640)
struct VehPadView { char pad00[0x5f4]; void *f5f4; char pad5f8[0x640 - 0x5f8]; int f640; char pad644[0x904 - 0x644]; Timer t904; };   // t904: the Timer at +0x904 (cases 5: getElapsed 0x55dd14, reset 0x55dcf4), in the pad before timer91c

// 0x4625e8 is the virtual Damage::damage(Component *, DamageSource *, float amount, int kind, int count) (slot 2, esDamage.h): vehicle_p.h's Damage view has no such member (REQUEST), so a free
// stand-in here (the retail call is virtual through the vtable of +0x234 with the arguments pushed left to right: this is not byte-faithful until the member exists)
void sub_4625e8(Obj234 *d, unsigned char *part, int src, float amount, int kind, int count);

bool Vehicle::baseMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 0:
      mode = 2;
      break;
   case 2:
   case 3:
   case 4:
      setMode(ev->message);
      break;
   case 5:
      if (mode == 0 && ((VehPadView *)this)->t904.getElapsed() > 5.0f)
      {
         ((VehPadView *)this)->t904.reset();
         announce(0x72bf9, 0);
      }
   case 6:
      if (terrain == 0)
      {
         terrain = dynamic_cast<SimTerrain *>(manager->findObject(8));
         if (terrain)
         {
            ((VehPadView *)this)->f5f4 = terrain;
            deleteNotify(terrain);
         }
         else
            SimMessageEvent::post(this, manager->getCurrentTime() + 0.5f, 6);
      }
      break;
   case 7:
      Sfx::Manager::Play(manager, (DWORD) 0x706ec);
      break;
   case 8:
      {
         if (manager != SimGame::get()->getManager(SimGame::SERVER) && (flags5d8 & 1))
         {
            ActionCoordinator *ac = ActionCoordinator::find(manager);
            ac->fade.color = Point3F(0.3f, 0.0f, 0.01f);
            ac->fade.mode = 1;
            ac->fade.duration = 0.1f;
            ac->fade.start = 0;
            dynamic_cast<PlayerManager *>(manager->findObject(0x273))->showPriorityMessage(SimTagDictionary::getString(manager, 0x20057));
            return true;
         }
      }

      if (mode == 0)
      {
         unsigned char *part;
         if (!(type & 0x2000000))
         {
            if (!(type & 0x200000))
               part = obj234.getPart(0);
            else if (obj234.hasPart(0xd))
               part = obj234.getPart(0xd);
            else
               part = obj234.getPart(0xe);
         }
         else if (obj234.hasPart(0x24))
            part = obj234.getPart(0x24);
         else
            part = obj234.getPart(0x25);
         obj234.destroyed.clear();
         sub_4625e8(&obj234, part, 0, 9.999999848243207e+30f, 0, 1);
         sub_4740c8(0);
      }
      break;
   case 0x15:
      if (manager != SimGame::get()->getManager(SimGame::SERVER))
      {
         announce(0x72c1f, 0);
         return true;
      }
      if (mode == 0)
      {
         unsigned char *part;
         if (!(type & 0x2000000))
         {
            if (!(type & 0x200000))
               part = obj234.getPart(0);
            else if (obj234.hasPart(0xd))
               part = obj234.getPart(0xd);
            else
               part = obj234.getPart(0xe);
         }
         else if (obj234.hasPart(0x24))
            part = obj234.getPart(0x24);
         else
            part = obj234.getPart(0x25);
         if (ev->message == 0x15)
         {
            bool ok = unk604 == 0 || ((SysStatus20 *)&obj9c8)->ok();
            if (ok)
               flags5d8 |= 0x800;
         }
         obj234.destroyed.clear();
         sub_4625e8(&obj234, part, 0, 9.999999848243207e+30f, 0, 1);
         sub_4740c8(0);
      }
      break;
   case 9:
      Sfx::Manager::Play(manager, (DWORD) 0x706e4);
      break;
   case 10:
      ((VehPadView *)this)->f5f4 = 0;
      Sfx::Manager::Play(manager, (DWORD) 0x706e5);
      break;
   case 0xb:
      Sfx::Manager::Play(manager, (DWORD) 0x706e6);
      break;
   case 0xc:
      Sfx::Manager::Play(manager, (DWORD) 0x706e7);
      break;
   case 0xd:
      ((VehPadView *)this)->f640 = 0;
      Sfx::Manager::Play(manager, (DWORD) 0x706e8);
      break;
   case 0xe:
      Sfx::Manager::Play(manager, (DWORD) 0x706e9);
      break;
   case 0xf:
      Sfx::Manager::Play(manager, (DWORD) 0x706f2);
      break;
   case 0x10:
      Sfx::Manager::Play(manager, (DWORD) 0x706f0);
      break;
   case 0x11:
      if (unk604)
      {
         char buf[0x10];
         itoa(unk604->getId(), buf, 10);
         executeVehicleScript(this, 4, &scr36c, idString, "ArtilleryMissed", buf);
      }
      break;
   case 0x12:
      if (unk604)
      {
         char buf[0x10];
         itoa(unk604->getId(), buf, 10);
         executeVehicleScript(this, 4, &scr36c, idString, "ArtilleryHit", buf);
         flags5d0 &= ~0x10000;
      }
      break;
   case 0x13:
      if (unk604)
      {
         char buf[0x10];
         itoa(unk604->getId(), buf, 10);
         executeVehicleScript(this, 4, &scr36c, idString, "ArtilleryOutOfRange", buf);
         if (getPrimaryRange() == 0.0f)
         {
            IssueOrderEvent oe;
            oe.playSound = true;
            oe.order = 2;
            oe.targetId = 0;
            oe.param = 0;
            oe.speed = 0;
            processEvent(&oe);
         }
      }
      break;
   case 0x14:
      if (unk604)
      {
         char buf[0x10];
         itoa(unk604->getId(), buf, 10);
         executeVehicleScript(this, 4, &scr36c, idString, "ArtilleryInRange", buf);
      }
      break;
   case 0x16:
      if (!flag2fd && Console->isFunction("onSPClientInit"))
      {
         Console->evaluate("focusServer();", true, 0, 0);
         Console->evaluate("onSPClientInit();", true, 0, 0);
         Console->evaluate("focusClient();", true, 0, 0);
      }
      break;
   case 0x17:
      if (((VehPadView *)this)->f640 != 0)
      {
         char buf[0x10];
         itoa(((VehPadView *)this)->f640, buf, 10);
         executeVehicleScript(this, 4, &scr36c, idString, "TargetDestroyed", buf);
         ((VehPadView *)this)->f640 = 0;
      }
      break;
   case 0x18:
      flags5d0 &= ~0x80;
      clearAmmo();
      break;
   default:
      return false;
   }
   return true;
}
