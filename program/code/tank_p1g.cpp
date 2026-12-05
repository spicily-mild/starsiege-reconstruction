// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42f510-0x42fa44: processEvent, initialize (181st)). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "grdBlock.h"   // C38 (181st): first, so its ".dtb" default-argument literal leads the _DATA as in retail (0x6b90b8: .dtb .dtf .sae)
#include "grdFile.h"    // C38: ".dtf"
#include "tank_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, cameraState (W-052)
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

extern void vehicleBaseInit(Vehicle *v);                    // 0x468078 (Vehicle::initialize base part, GUESS 0.2)
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...);   // 0x47868c (vehicleOrders.h / vehicle_p1d.cpp)
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void vehicleServerInit(Vehicle *v);                  // 0x46cdc0 (GUESS 0.2)

// 181st: retail stores the navigator flag as `mov eax,ebx / mov edx,[esi+0x2f4] / mov [edx+0x195],al`: the value is a by-value
// parameter of an inline taken BEFORE the navigator. A plain `nav->flag195 = b` (and (char)b, (int)b, b?1:0, !!b, an int b, an inline
// (nav, b)) gives 95-98%; this (value, object) inline gives strict SAME-SHAPE (try_func). Name and form a GUESS 0.2 (no source names it).
static inline void setNavFlag(bool v, Navigator *n) { n->flag195 = v; }

// 0x42f884 (vtable slot 67, retail name Vehicle::initialize / Tank::Vehicle_vfunc_67): the vehicle is in the world; set it up
void Tank::initialize()
{
   type = 0x230200;
   vehicleBaseInit(this);
   if (nav)
   {
      bool b = !def->noSim && vehicleId != 0x1f && vehicleId != 0x20;
      nav->sub_42a0f4(this, b, def->unk54);   // was navInit(nav, this, b, def->unk54) (stand-in; the member takes float x since the 181st)
      setNavFlag(b, nav);
   }
   initShapeNodes();
   unk4f0 = unk4f4 = unkC98 = unk500 = unk9b4 = 0.0f;
   unkC8c = unk4f8 = 0.0f;
   if (axisB)
      ((CamAxis *)axisB)->sub_4843b0(0.0f, 0.25f);
   if (axisA)
      ((CamAxis *)axisA)->sub_4843b0(0.0f, 0.25f);
   unkCa4 = 0;
   unk504 = 0;
   sub_432790();
   lastStep = manager->getCurrentTime();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (unk42c != -1)
         vehicleServerInit(this);
      sub_43579c();
      executeVehicleScript(this, 2, (char **)(scriptA), idString);
      executeVehicleScript(this, 2, (char **)(scriptB), idString);
   }
   else if (isFlagged())
   {
      SimObject *cam = manager->findObject("orbitCamera");
      if (cam)
         vehicleAttachCamera(cam, this);
      sub_46ff84();
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      sub_435478();
      soundStart();
   }
   ready = true;
}
