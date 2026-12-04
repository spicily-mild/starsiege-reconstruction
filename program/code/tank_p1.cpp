// Reconstruction (Starsiege-only; draft of the head of a 1999 Tank source, retail 1.000 0x42dafc-0x430918; the exact runs are swapped as
// partial files tank_p1a.cpp ... tank_p1f.cpp). All names are GUESSES, see tank_p.h. The twin of the Herc file head (herc_p1*.cpp, same Vehicle base).
//
// File bounds (evidence). Start: 0x42dafc, the first function whose only caller is a Tank function (0x42df24, vtable slot 46, calls 0x42dafc
// through its chain; 0x42dafc itself is called only from 0x42df24). Before it, 0x42d988-0x42d9ec holds the type descriptor of
// TaggedClass<LocalNavigationArrivedEvent> (the string at 0x42d9b8) and 0x42d9ec-0x42dafc eight tiny inline virtuals nothing references:
// the end block of the previous file (the Herc file is closed by the same kind of block). 0x42d800-0x42d988 are Vehicle-collision helpers
// called from Vehicle code (0x478ec6), not Tank. The Tank file runs on past 0x430918 (a later run): its data starts with the literals
// "orbitCamera" (0x6b90c7, used by initialize 0x42f884) and "Herc.sae" and holds the vtables/type descriptors of WeaponArrayMountEvent
// (0x6b90dc/0x6b90e8) and Tank (0x6b911c); SimGui::HudManager's type descriptor (0x4309e0) is emitted by this file's dynamic_cast.
// 0x42e890-0x42e930 is the Vector<CollisionSurface> (0x2c-byte elements) constructor, destructor, setSize and helper that Tank was the first
// to instantiate (Projectile 0x44b91f and SimContainer 0x57a6ea call the same copy): not written.
//
// Written (retail address order): findDef 0x42ea54, reset 0x42ea8c, the two constructors, the destructor, stepGate, onSimTimerEvent,
// stepIfDue, tick, aimStep, processEvent (slot 8, a start the function list misses), initialize, soundStart/Stop/Update, setPowered, onAdd,
// onDeleteNotify, onRemove, inspectRead, inspectWrite, onSimActionEvent, onSimMessageEvent, processQuery (slot 9, also a missed start),
// onSimCameraQuery, loadSoundAnimEvents (slot 66, a missed start), onSimObjectTransformQuery. Not written: 0x42dafc (1060 B), 0x42e070,
// 0x42e15c, 0x42e37c (floating-point physics helpers of the hull collision), 0x430330 (onSimRenderQueryImage, 836 B), the slot 46 thunk 0x42df24.
//
// Stop rule reached: findDef (retail does not strength-reduce the index loop, as in Herc), the constructors (retail keeps the `lea` of the
// empty-constructor member at +0xb68, as in Herc), reset (the two byte-copy loops: retail increments the counter before the store, ours
// after; 93.6%), initialize (one instruction: retail stores the navigator flag through eax, ours through the bool register),
// soundStart/soundStop/soundUpdate (retail loads `manager` into a register before findObject(0x15); a `SimManager *m` local changes the
// byte tests), inspectRead (the Herc difference: euler/position copy order), onSimActionEvent (the clamp: retail keeps two pointers in
// esi/edi, ours folds them; 93%), onSimCameraQuery (as in Herc; retail overwrites ebx with the camera effect object), loadSoundAnimEvents.
// Not swappable now: processEvent is identical after normalisation but its dynamic_cast<SimGui::HudManager*> and the inline constructor of
// WeaponArrayMountEvent reference descriptors the delinker finds twice in retail (@$xt$9SimObject, @$bdele$qpv): needs communal pins.
#include "tank_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include "soundFX.h"   // Sfx::Manager (was the stand-in EffectManager of the headers)
#include <string.h>
#include "simAction.h"   // SimActionHandler::push/pop 0x58b24c/0x58b2f8

// 0x42ea54: the vehicle definition with this id (the global list, entries compared at +4); 0 when absent
VehicleDef *Tank::findDef(int id)
{
   for (int i = 0; i < tankDefs.size(); ++i)
   {
      VehicleDef *d = tankDefs[i];
      if (d->id == id)
         return tankDefs[i];
   }
   return 0;
}

// was extern void axisReset(Axis *axis, float a, float b);          // 0x4843b0 (GUESS 0.2)   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)

// 0x42ea8c: clear the state (GUESS name; called by both constructors; the last step is recalcMass)
void Tank::reset()
{
   unkC88 = 0;
   v450.set(1.3066f, 0, 0);
   aimBlock.b.set(1.3066f, 0, 0);
   unkCb4 = 0;
   unkCb0 = 0;
   flagCac = 0;
   unk4f0 = unk4f4 = unkC98 = unk500 = unk9b4 = 0.0f;
   unkC8c = unk4f8 = 0.0f;
   if (axisB)
      ((CamAxis *)axisB)->sub_4843b0(0.0f, 0.25f);
   if (axisA)
      ((CamAxis *)axisA)->sub_4843b0(0.0f, 0.25f);
   unkCa4 = 0;
   unk504 = 0;
   memset(&flagC3c, 0, 0x18);
   memset(&unkCb8, 0, 0x38);
   memset(zoneBec, 0, 0x40);
   memset(zoneB34, 0, sizeof(zoneB34));
   memset(&emptyB68, 0, 0x54);
   memset(zone220, 0, sizeof(zone220));
   memset(&stepDelta, 0, 0x10);
   memset(zoneC54, 0, sizeof(zoneC54));
   sndHandle = 0;
   sndPlaying = false;
   sndStopped = false;
   part69c = 0;
   unk4f0 = 0;
   unkC94 = 0;
   unk4f4 = 0;
   TMat3F tm;
   tm.identity();
   setTransform(tm);   // 0x586508 SimMovement::setTransform (was the stand-in setTransformMat(&tm), 2026-12-04)
   unkC98 = unk500 = unk9b4 = unkCa4 = 0.0f;
   unkC9c = unkCa0 = unkC90 = 0.0f;
   unk9b0 = unk9ac = 1.0f;
   weapons = new WeaponArray;
   if (def)
   {
      WeaponList wl;
      wl.count = def->numBytes;
      unsigned char *d;
      unsigned char *sp;
      int i;
      for (i = 0, d = wl.ids, sp = def->bytes; i < wl.count; i++, d++, sp++)
         *d = *sp;
      weapons->setSelection(&wl);
      short *q = slotCopy;
      for (int i = 0; i < def->numSlots; i++)
         *q++ = def->slots[i];
   }
   watchA.reset();
   watchB.reset();
   unk604 = 0;
   unkC78 = 0;
   recalcMass();
}

// 0x42ed88: default constructor (vehicle type -1)
Tank::Tank()
{
   vehicleId = -1;
   reset();
}

// 0x42edd4: constructor with a vehicle type and a control type
Tank::Tank(int type, int control)
{
   vehicleId = type;
   vehicleId = 1;
   for (int i = 0; i < tankDefs.size(); i++)
      if (type == tankDefs[i]->id)
      {
         vehicleId = type;
         break;
      }
   def = findDef(vehicleId);
   controlType = control;
   reset();
}

// 0x42ee70: destructor (the retail destructor frees the object at +0x594 through its virtual destructor, unlocks the resource at +0xb30)
Tank::~Tank()
{
   if (obj594)
      delete obj594;
}

// 0x42eed4: true when `interval` seconds have passed since the last step; remembers the step times
bool Tank::stepGate(float interval)
{
   float now = manager->getCurrentTime();
   float d = now - lastStep;
   if (d >= interval)
   {
      prevStep = lastStep;
      stepDelta = now - lastStep;
      lastStep = now;
      return true;
   }
   return false;
}

// 0x42ef30: one step at a fixed 1/30 s
void Tank::onSimTimerEvent()
{
   if (stepGate(0.033333335f))
      tick();
}

// 0x42ef4c: the same with a 0.01 s interval, 1e-6 s when the flag at +0x2fd is set (GUESS: no wait)
void Tank::stepIfDue()
{
   float dt = flag2fd ? 0.000001 : 0.01;
   if (stepGate(dt))
      tick();
}

extern bool hercSimpleMode;                      // 0x6c9a1c (GUESS 0.2; the same flag Herc::tick reads)
extern bool timerStep(void *timer, float dt);    // 0x54cbf0 (GUESS 0.2)
extern void vehicleClientStep(Vehicle *v, float dt);       // 0x47b56c (GUESS 0.2)
extern void sub_468e78(Vehicle *v);                  // 0x468e78 (GUESS 0.2)
extern void vehicleFinishStep(Vehicle *v, float dt);       // 0x469938 (GUESS 0.2)

// 0x42ef94: the per-step update of the vehicle (GUESS name; the twin of Herc::tick 0x49afbc)
void Tank::tick()
{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagBed)
            sub_434bf0();
         else
            sub_434788();
      }
      else
         sub_43579c();
   }
   else
   {
      if (watchB.getElapsed() > 7.0f)
      {
         watchB.reset();
         setMaskBits(0x1bdec);
      }
      type.set(0x40000, weapons && weapons->getCount());
      type.set(0x30000, isMode0());
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || isFlagged())
         if (timerStep(timer9c8, stepDelta) && controlType != 0x800)
            setMaskBits(0x40);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager && !def->noSim)
         vehicleClientStep(this, stepDelta);
      if (isPlayable())
         sub_432cd8();
      if (isGhost() && !def->noSim)
         sub_468e78(this);
      if (!def->noSim && (isGhost() || flagCac || (weapons && weapons->firedMask)))
      {
         if (isFlagged())
            if (!flags5d8.test(0x10) && !flag2fd)
            sub_430f70();
         aimStep();
         weapons->aimAll((float *)&aimBlock, &xform, SimGame::get()->getManager(SimGame::SERVER) == manager && !isFlagged());
      }
      vehicleFinishStep(this, stepDelta);
   }
}


// 0x42f278 (GUESS name 0.3): ease the two aim angles towards their targets by at most aimRate per second, write the turn angle into the
// matrix at +0xc84, then let the virtual at slot 69 update the aim vector
void Tank::aimStep()
{
   flagCac = 0;
   bool r = isFlagged() || (weapons && weapons->firedMask);
   if (isFlagged())
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || (!flags5d8.test(0x10) && !flag2fd))
      {
         if (def->smooth != 0)
         {
            float k = 1.0f / stepDelta;
            float rate = def->aimRate;
            flagCac = 1;
            float d = (unkCb0 - aimVec.x) * k;
            if (d > rate)
               aimVec.x = stepDelta * rate + aimVec.x;
            else if (-rate > d)
               aimVec.x = -stepDelta * rate + aimVec.x;
            else if (aimVec.x == unkCb0)
            {
               flagCac = 0;
               r = false;
            }
            else
               aimVec.x = unkCb0;
            float a = aimVec.x;
            float lim = v450.x;
            aimVec.x = a >= lim ? lim : (-lim >= a ? -lim : a);
            float d2 = (unkCb4 - unkC88) * k;
            if (d2 > rate)
               unkC88 = stepDelta * rate + unkC88;
            else if (-rate > d2)
               unkC88 = -stepDelta * rate + unkC88;
            else if (unkC88 == unkCb0)
            {
               flagCac = 0;
               r = false;
            }
            else
               unkC88 = unkCb4;
         }
         else
         {
            unkC88 = unkCb4;
            aimVec.x = unkCb0;
         }
      }
   }
   EulerF e(0, 0, unkC88);
   e.makeMatrix(turretMat);
   if (r)
   {
      obj594->clearThreadOptimizations();   // +0x44 fThreadList.forceListDirty = 1 (esShapeInstance.h)
      obj594->updateDetail();
   }
   updateAimVector();
}

extern void sub_465e34(IntRef *a, TMat3F *xf, float dt);      // 0x465e34 (GUESS 0.2: the timer event's step time)
extern bool hudExtra;                                         // 0x74d85c (GUESS 0.2)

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
            if (hudExtra)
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
extern void navInit(Navigator *nav, Vehicle *v, bool a, float b);   // 0x42a0f4 (Navigator::sub_42a0f4, GUESS 0.2; KEPT as a stand-in 2026-12-04: the real member takes int x and the cast costs a register load, see herc_p1.cpp)
// was extern void __cdecl vehicleEvent(Vehicle *v, int kind, const char *a, const char *b);   // 0x47868c (vehicleEvent__executeScript), cdecl in retail   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...);   // 0x47868c (the real name and signature, vehicleOrders.h / vehicle_p1d.cpp; was the stand-in vehicleEvent, 2026-12-04)
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
// was extern void vehicleGhostInit(Vehicle *v);   // 0x46ff84 (GUESS 0.2)   // (stand-in, now Vehicle::sub_46ff84, callers1b 2026-12-04)
extern void vehicleServerInit(Vehicle *v);                  // 0x46cdc0 (GUESS 0.2)

// 0x42f884 (vtable slot 67, retail name Vehicle::initialize / Tank::Vehicle_vfunc_67): the vehicle is in the world; set it up
void Tank::initialize()
{
   type = 0x230200;
   vehicleBaseInit(this);
   if (nav)
   {
      bool b = !def->noSim && vehicleId != 0x1f && vehicleId != 0x20;
      navInit(nav, this, b, def->unk54);
      nav->flag195 = (b);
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

// 0x42fa44 (GUESS names 0.3): start the vehicle's looping sound when it has one and none is playing
void Tank::soundStart()
{
   sndStopped = false;
   if (!sndPlaying && !disabled && def->soundId != -1)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
      if (fx)
      {
         int h = (int) fx->playAt(def->soundId, getTransform(), Point3F(0, 0, 0));
         if (fx->selectHandle((SFX_HANDLE) h))
         {
            sndHandle = h;
            sndPlaying = true;
         }
      }
   }
}

// 0x42fadc: stop it
void Tank::soundStop()
{
   sndStopped = true;
   if (sndPlaying)
   {
      sndPlaying = false;
      if (sndHandle)
      {
         Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
         if (fx)
         {
            fx->selectHandle((SFX_HANDLE) sndHandle);
            fx->stop();
            fx->release();
         }
         sndHandle = 0;
      }
   }
}

// 0x42fb3c: keep the sound at the vehicle (start it again when it is missing)
void Tank::soundUpdate(TMat3F *tm, const Point3F &vel)
{
   if (!sndPlaying && !sndStopped)
      soundStart();
   if (sndPlaying && sndHandle)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
      if (fx)
      {
         if (!fx->selectHandle((SFX_HANDLE) sndHandle))
            soundStop();
         else
            fx->setTransform(*tm, vel);
      }
   }
}

// 0x42fbb4 (vtable slot 57, retail name Tank::setPowered)
void Tank::setPowered(bool on)
{
   Vehicle::setPowered(on);
   if (manager)
   {
      if (manager != SimGame::get()->getManager(SimGame::SERVER))
      {
         if (on)
            soundStart();
         else
            soundStop();
      }
   }
}

// 0x42fbfc (vtable slot 13): the base adds the object; on a client it gets its collision record
bool Tank::onAdd()
{
   if (!Vehicle::onAdd())
      return false;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && image == 0)
   {
      image = new HercImage;
      image->xform.identity();
      image->unk234 = 0;
   }
   if (vehicleId > 0)
      setVehicleType(vehicleId);
   return true;
}

// 0x42fccc (vtable slot 18)
void Tank::onDeleteNotify(SimObject *obj)
{
   Vehicle::onDeleteNotify(obj);
}

// 0x42fcd4 (vtable slot 14)
void Tank::onRemove()
{
   Vehicle::onRemove();
   soundStop();
}

// 0x42fce8 (vtable slot 11): the inspector changed name, id, position or heading: move the vehicle there
void Tank::inspectRead(Inspect *insp)
{
   char name[Inspect::MAX_STRING_LEN + 1];
   Int32 id;
   Point3F pos(0, 0, 0);
   RealF heading;
   insp->read(0x61a84, name);
   insp->read(0x61a85, id);
   insp->read(0x61a86, pos);
   insp->read(0x61a87, heading);
   Vehicle::inspectRead(insp);
   SimObjectTransformEvent ev(TMat3F(EulerF(0, 0, heading), pos));
   processEvent(&ev);
}

// 0x42fe64 (vtable slot 12): name, id, position and heading for the inspector
void Tank::inspectWrite(Inspect *insp)
{
   insp->write(0x61a84, (Inspect::IString)getName());
   insp->write(0x61a85, (Int32)getId());
   insp->write(0x61a86, xform.p);
   insp->write(0x61a87, (RealF)tmatHeading(&xform));
   Vehicle::inspectWrite(insp);
}




extern void axisSet(Axis *axis, int device, float value);   // 0x483d68 (GUESS 0.2)
// was extern void axisSetClamped(Axis *axis, float value);   // 0x483fa4 (GUESS 0.2)   // (stand-in, now CamAxis::sub_483fa4, callers1b 2026-12-04)
// was extern void axisClear(Axis *axis);                          // 0x484428 (GUESS 0.2)   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)
// was extern void axisFade(Axis *axis, float a, float b);   // 0x4843e0 (GUESS 0.2)   // (stand-in, now CamAxis::sub_4843e0, callers1b 2026-12-04)
extern bool throttleReverse;                                // 0x6c5b10 (GUESS 0.2)

// 0x42ff44 (processEvent case 0x40b; GUESS 0.4: the actions 0x7a121.. are the vehicle controls)
bool Tank::onSimActionEvent(const SimActionEvent *ev)
{
   if (mode == 2 && ev->action == 999)
      return true;
   bool isC = ev->action == 0x7a12a || ev->action == 0x7a12b || ev->action == 0x7a12c;
   if (mode != 0 && !isC)
      return false;
   if (ptrB04 && ptrB04->f20)
      return false;
   switch (ev->action)
   {
   case 0x7a131:
      {
         float v = ev->fValue;
         if (powered)
         {
            if (throttleReverse && axisB->value < 0.0f)
               v = -v;
            axisSet(axisA, ev->device, v);
         }
         else
            ((CamAxis *)axisA)->sub_484428();
      }
      break;
   case 0x7a12e:
   case 0x7a134:
      if (powered)
         axisSet(axisB, ev->device, ev->fValue);
      break;
   case 0x7a133:
      if (powered)
      {
         ((CamAxis *)axisB)->sub_484428();
         ((CamAxis *)axisA)->sub_484428();
      }
      break;
   case 0x7a12a:
      if (ev->device - 1 == 0)
      {
         const float *a = &ev->fValue;
         float one = 1.0f;
         const float *p = (*a < one) ? a : &one;
         float neg = -1.0f;
         if (!(*p > neg))
            p = &neg;
         ((CamAxis *)axisC)->sub_483fa4(*p * 300.0f);
      }
      else
         axisSet(axisC, ev->device, ev->fValue);
      break;
   case 0x7a12b:
      if (ev->device - 1 == 0)
      {
         const float *a = &ev->fValue;
         float one = 1.0f;
         const float *p = (*a < one) ? a : &one;
         float neg = -1.0f;
         if (!(*p > neg))
            p = &neg;
         ((CamAxis *)axisD)->sub_483fa4(*p * 300.0f);
      }
      else
         axisSet(axisD, ev->device, ev->fValue);
      break;
   case 0x7a12c:
      ((CamAxis *)axisC)->sub_4843e0(0.0f, 0.25f);
      ((CamAxis *)axisD)->sub_4843e0(0.0f, 0.25f);
      break;
   case 0x7a121:
      if (ev->fValue > 0.0f)
         flags5d4 |= 1;
      else
         flags5d4 &= ~1;
      break;
   case 0x7a17d:
      unk4fc = -1.0f * unk4fc;
      break;
   case 0x7a180:
      flagC48 = 0;
      flagC3c = 1;
      unkC4c = axisC->value;
      break;
   case 0x7a181:
      flagC3c = 0;
      flagC48 = 1;
      unkC44 = axisA->value;
      unkC50 = unkC88 + tmatHeading(&xform);
      if (unkC50 > 3.141592653589793)
         unkC50 = unkC50 - 6.2831855f;
      else if (unkC50 < -3.141592653589793)
         unkC50 = 6.2831855f + unkC50;
      break;
   default:
      return baseActionEvent(ev);
   }
   return true;
}

// 0x430318 (processEvent case 0x401)
bool Tank::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 1:
      sub_4336e8();
      break;
   default:
      return baseMessageEvent(ev);
   }
   return true;
}

template <class T> inline const T &tmin(const T &a, const T &b) { return (a < b) ? a : b; }   // GUESS: the stdlib min/max shape
template <class T> inline const T &tmax(const T &a, const T &b) { return (a > b) ? a : b; }

// 0x430674 (vtable slot 9): the case bodies follow the retail order (0x402, 0x401, 0x495, 0x400, 0x492, 0x406)
bool Tank::processQuery(SimQuery *q)
{
   if (isRemoved())
      return false;
   switch (q->type)
   {
   case SimRenderQueryImageType:
      return onSimRenderQueryImage((SimRenderQueryImage *)q);
   case SimObjectTransformQueryType:
      return onSimObjectTransformQuery(q);
   case 0x495:
      return sub_432a80(q);
   case SimCameraQueryType:
      return onSimCameraQuery((SimCameraQuery *)q);
   case 0x492:
      setMaskBits(0x80);
      return weapons->processQuery(q);
   case SimImageTransformQueryType:
      {
         SimImageTransformQuery *iq = (SimImageTransformQuery *)q;
         iq->transform = getTransform();
      }
      break;
   default:
      return Vehicle::processQuery(q);
   }
   return true;
}

// W-052 (2026-11-29): ActionCoordinator::find 0x45920c, getFade(SimCameraInfo *) 0x45aabc, cameraState +0x88 (were SceneState/sceneOf/cameraFill)
// was: extern void listenerSet(SimObject *fx, TMat3F *tm, Point3F *vel);   // 0x5af93c (GUESS 0.2) -> Sfx::Manager::setListenerTransform (soundFX.h; 2026-11-30)
// was: extern float worldFarPlane;   // 0x6eaa10 (GUESS 0.2) -> SimTerrain::CurrentScopeDistance (simTerrain.h, defined by the swapped simTerrain.cpp; 2026-11-30)
#include "simTerrain.h"

// 0x430730 onSimCameraQuery: exact since 2026-11-30 (Sfx::Manager::setListenerTransform), moved to tank_p1e.cpp

// was: extern void soundAnimRegister(SimObject *snd, Tank *owner, SimActionMap *sae);   // 0x58b24c (GUESS 0.2)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)

// 0x43080c (vtable slot 66, retail name Vehicle::loadSoundAnimEvents; a start the function list misses): the same code as Herc's
void Tank::loadSoundAnimEvents()
{
   if (flag2fd)
      return;
   if (!bool(sae))
      sae = SimResource::get(manager)->load("Herc.sae", true);
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae)   /* was soundAnimRegister */;
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      ActionCoordinator::find(manager)->cameraState = 0;
}

// 0x4308fc (processQuery case 0x401): bring the vehicle up to date, then the base answers
bool Tank::onSimObjectTransformQuery(SimQuery *q)
{
   stepIfDue();
   return Vehicle::processQuery(q);
}
