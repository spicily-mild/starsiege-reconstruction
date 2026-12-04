// Reconstruction (Starsiege-only; draft of the head of a 1999 Herc source, retail 1.000 0x49aacc-0x49c4c4; the exact runs are swapped as
// partial files herc_p1a.cpp ... if any). All names are GUESSES, see herc_p.h.
//
// File bounds (evidence). Start: 0x49aacc is the first function whose only callers are Herc functions (0x49adf4 constructor, 0x49a4920
// setVehicleType, 0x4a4a58 processArguments); what lies before it (0x49a830-0x49aac4: the type descriptors of Weapon (0x49a830, destructor
// 0x4982f4) and ESPluginInstance (0x49a898), ESPluginInstance's destructor 0x49a8f4 and render 0x49a95c, TaggedClass<WeaponArrayMountEvent>'s
// destructor 0x49a9b0 (named by the descriptor at 0x49a764) and eleven tiny functions that nothing references, 0x49a9d8-0x49aac4) is the
// tail of the Weapon file, not Herc: the descriptors name Weapon's own classes and the vtables of Weapon (0x6c793c) and ESPluginInstance
// (0x6c79ac) follow each other in the data. End: the static constructor/destructor pair of the global Vector at 0x7208d0 (0x49c3ec,
// 0x49c3fc), Herc's type descriptor (0x49c40c) and four inline virtuals (0x49c46c-0x49c490) are the file-end block; ESPluginInstance's
// constructors begin at 0x49c5b0, so 0x49c4c4 onwards is another 1999 file (the Herc functions after it are a different file).
//
// Data: the file's own literals are ".dtb .dtf .sae" (the simAction.h default arguments), "orbitCamera" (0x6c7ab3) and "Herc.sae" (0x6c7abf):
// 0x6c7aa4-0x6c7ac8, dword aligned, followed by Herc's descriptor pointer and the vtable 0x6c7ad4; the literals at 0x6c7c0c on belong to the
// Herc file after this one. So the whole file is 0x49aacc-0x49c4c4 and a part may only hold functions without strings (initialize and
// loadSoundAnimEvents own the two literals, so they cannot be swapped alone). Swapped parts: herc_p1a (stepGate, onSimTimerEvent,
// stepIfDue), herc_p1b (onRemove, onAdd, onDeleteNotify), herc_p1c (inspectWrite), herc_p1d (onSimMessageEvent), herc_p1e (processQuery),
// herc_p1f (onSimObjectTransformQuery). Not written: 0x49ab04 (reset, 668 B), 0x49b26c (processEvent, 896 B), 0x49bae0 (onSimActionEvent,
// 816 B), 0x49be28 (onSimRenderQueryImage, 800 B), the static destructor 0x49c3fc (retail passes edx=0, bcc passes 2).
// Stop rule reached: findDef 0x49aacc (retail indexes without strength reduction: shl/add of the array base each iteration, also in the
// constructor 0x49adf4; five spellings give the reduced loop), tick 0x49afbc (98.8%: retail tests flags5d8 bit 1 and bit 0x10 with two
// memory byte tests, ours loads the dword once), inspectRead 0x49b884 (90%), onSimCameraQuery 0x49c204 (retail tests +0x4ec with cmp
// byte ptr, ours with mov/test; the listener zero vector is built in other registers), the constructors (retail takes the address of an
// empty-constructor member at +0xb6c; ours drops it), loadSoundAnimEvents 0x49c2e0 (98.8%: ours keeps `manager` in a register in the tail).
#include "herc_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include <string.h>

// 0x49aacc: the vehicle definition with this id (the global list, entries compared at +4); 0 when absent
VehicleDef *Herc::findDef(int id)
{
   for (int i = 0; i < hercDefs.size(); ++i)
   {
      VehicleDef *d = hercDefs[i];
      if (d->id == id)
         return hercDefs[i];
   }
   return 0;
}

// 0x49ada0: default constructor (vehicle type -1)
Herc::Herc()
{
   unkB34 = 0;
   vehicleId = -1;
   reset();
}

// 0x49adf4: constructor with a vehicle type and a control type
Herc::Herc(int type, int control)
{
   vehicleId = type;
   unkB34 = 0;
   vehicleId = 1;
   for (int i = 0; i < hercDefs.size(); i++)
      if (type == hercDefs[i]->id)
      {
         vehicleId = type;
         break;
      }
   def = findDef(vehicleId);
   controlType = control;
   reset();
}

// 0x49ae98: destructor
Herc::~Herc()
{
   delete obj594;
}

// 0x49aefc: true when `interval` seconds have passed since the last step; remembers the step times
bool Herc::stepGate(float interval)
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

// 0x49af58 (retail name Herc::onSimTimerEvent): one step at a fixed 1/30 s
void Herc::onSimTimerEvent()
{
   if (stepGate(0.033333335f))
      tick();
}

// 0x49af74: the same with a 0.01 s interval, 1e-6 s when the flag at +0x2fd is set (GUESS: no wait)
void Herc::stepIfDue()
{
   float dt = flag2fd ? 0.000001 : 0.01;
   if (stepGate(dt))
      tick();
}

// was extern int weaponsAny(WeaponArray *w);   // 0x495b28 (stand-in, 2026-12-04; unused, real name WeaponArray::getCount)
extern bool hercSimpleMode;                      // 0x6c9a1c (GUESS 0.2)
extern bool timerStep(void *timer, float dt);    // 0x54cbf0 (GUESS 0.2)
extern void vehicleClientStep(Vehicle *v, float dt);       // 0x47b56c (GUESS 0.2)
extern void sub_468e78(Vehicle *v);                  // 0x468e78 (GUESS 0.2; the one name of vehicle_m5b.cpp and the Tank files since 2026-11-21, was vehicleGhostStep)
extern void vehicleAimStep(Vehicle *v);                    // 0x470894 (GUESS 0.2)
// was extern void weaponsUpdate(WeaponArray *w, AimData *aim, TMat3F *xf, bool remote);   // 0x496128 (stand-in, 2026-12-04; unused, real name WeaponArray::aimAll)
extern void vehicleFinishStep(Vehicle *v, float dt);       // 0x469938 (GUESS 0.2)

// 0x49afbc: the per-step update of the vehicle (GUESS name)
void Herc::tick()
{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagBf1)
            sub_49eb08();
         else
            sub_49e6b4();
      }
      else
         sub_4a3534();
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
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         vehicleClientStep(this, stepDelta);
      if (isPlayable())
         sub_49c5b0();
      if (isGhost())
         sub_468e78(this);
      if (isGhost() || (weapons && weapons->firedMask))
      {
         if (isFlagged())
            if (!isFlag10() && !flag2fd)                     // nested form found by cpp_permuter (join_if), 2026-11-21: exact
                  vehicleAimStep(this);
         updateAimVector();
         weapons->aimAll((float *)&aimBlock, &xform, SimGame::get()->getManager(SimGame::SERVER) == manager && !isFlagged());
      }
      vehicleFinishStep(this, stepDelta);
   }
}

extern void vehicleBaseInit(Vehicle *v);                    // 0x468078 (Vehicle::initialize base part, GUESS 0.2)
extern void navInit(void *nav, Vehicle *v, int a, float b);   // 0x42a0f4 (Navigator::sub_42a0f4, GUESS 0.2; KEPT as a stand-in 2026-12-04: the real member takes (bool, int x) and retail pushes def->unk54 from memory, the int cast loads it into a register first, 388 B vs 387 B. REQUEST: Navigator::sub_42a0f4 third parameter float, if aiManeuver_p23 allows)
// was extern void axisReset(void *axis, float a, float b);          // 0x4843b0 (GUESS 0.2)   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)
// was extern void __cdecl vehicleEvent(Vehicle *v, int kind, const char *a, const char *b);   // 0x47868c (vehicleEvent__executeScript), cdecl in retail   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...);   // 0x47868c (the real name and signature, vehicleOrders.h / vehicle_p1d.cpp; was the stand-in vehicleEvent, 2026-12-04)
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
// was extern void vehicleGhostInit(Vehicle *v);   // 0x46ff84 (GUESS 0.2)   // (stand-in, now Vehicle::sub_46ff84, callers1b 2026-12-04)
extern void vehicleServerInit(Vehicle *v);                  // 0x46cdc0 (GUESS 0.2)

// 0x49b5ec (vtable slot 67, retail name Vehicle::initialize / Herc::Vehicle_vfunc_67): the vehicle is in the world; set it up
void Herc::initialize()
{
   type = 0x38200;
   vehicleBaseInit(this);
   if (nav)
      navInit(nav, this, 0, def->unk54);
   initShapeNodes();
   unkC50 = unkC54 = unkC58 = 2;
   sub_4a02c4();
   unk4f0 = unk4f4 = unkCd8 = unk500 = unk9b4 = 0.0f;
   unkCcc = unk4f8 = 0.0f;
   unkCc4 = 0;
   if (axisB)
      ((CamAxis *)axisB)->sub_4843b0(0.0f, 0.25f);
   if (axisA)
      ((CamAxis *)axisA)->sub_4843b0(0.0f, 0.25f);
   unkCe4 = 0;
   unk504 = 0;
   sub_4a298c();
   lastStep = manager->getCurrentTime();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (unk42c != -1)
         vehicleServerInit(this);
      sub_4a3534();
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
   ready = true;
}

// 0x49b774 (vtable slot 14; a function start the function list misses, inside 0x49b5ec): the object at +0xb34 goes with the vehicle
void Herc::onRemove()
{
   Vehicle::onRemove();
   if (unkB34)
   {
      manager->deleteObject(unkB34);
      unkB34 = 0;
   }
}

// 0x49b79c (vtable slot 13): the base adds the object; on a client it gets its collision record
bool Herc::onAdd()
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

// 0x49b86c (vtable slot 18): the object in the sound/anim slot at +0xb34 is going away
void Herc::onDeleteNotify(SimObject *obj)
{
   if (obj == unkB34)
      unkB34 = 0;
   Vehicle::onDeleteNotify(obj);
}

// 0x49b884 (vtable slot 11): the inspector changed name, id, position or heading: move the vehicle there
void Herc::inspectRead(Inspect *insp)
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
// retail differs (best state 83.8%): it zeroes the two euler floats first and reads the heading into the third, copies the read position
// before the base call and builds the matrix with the translation flag set explicitly

// 0x49ba00 (vtable slot 12, retail name Herc::inspectWrite): name, id, position and heading for the inspector
void Herc::inspectWrite(Inspect *insp)
{
   insp->write(0x61a84, (Inspect::IString)getName());
   insp->write(0x61a85, (Int32)getId());
   insp->write(0x61a86, xform.p);
   insp->write(0x61a87, (RealF)tmatHeading(&xform));
   Vehicle::inspectWrite(insp);
}

// 0x49be10 (processEvent case 0x401)
bool Herc::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 1:
      sub_49d1b8();
      break;
   default:
      return baseMessageEvent(ev);
   }
   return true;
}

// 0x49c148 (vtable slot 9, retail name Herc::processQuery); the case bodies follow the retail order
bool Herc::processQuery(SimQuery *q)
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
      return sub_4a2c70(q);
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
   return false;
}

// W-052 (2026-11-29): ActionCoordinator::find 0x45920c, getFade(SimCameraInfo *) 0x45aabc, cameraState +0x88 (were SceneState/sceneOf/cameraFill)
// was: extern void listenerSet(SimObject *fx, TMat3F *tm, Point3F *vel);   // 0x5af93c (GUESS 0.2) -> Sfx::Manager::setListenerTransform (soundFX.h; 2026-11-30)
// was: extern float worldFarPlane;   // 0x6eaa10 (GUESS 0.2) -> SimTerrain::CurrentScopeDistance (simTerrain.h, defined by the swapped simTerrain.cpp; 2026-11-30)
#include "simTerrain.h"

// 0x49c204 onSimCameraQuery: exact since 2026-11-30 (Sfx::Manager::setListenerTransform), moved to herc_p1e.cpp

// was: extern void soundAnimRegister(SimObject *snd, Herc *owner, SimActionMap *sae);   // 0x58b24c (GUESS 0.2)  -> SimActionHandler::push/pop (simAction.h; classruns 2026-11-26 actev)

// 0x49c2e0 (vtable slot 66, retail name Vehicle::loadSoundAnimEvents): load the Herc.sae events and register them
void Herc::loadSoundAnimEvents()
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
   if (manager != SimGame::get()->getManager(SimGame::SERVER))
      ActionCoordinator::find(manager)->cameraState = 0;
}

// 0x49c3d0 (processQuery case 0x401): bring the vehicle up to date, then the base answers
bool Herc::onSimObjectTransformQuery(SimQuery *q)
{
   stepIfDue();
   return Vehicle::processQuery(q);
}

// 0x49c3ec / 0x49c3fc: the static constructor and destructor of the global list
Vector<VehicleDef *> hercDefs;

// hercheadwrite 2026-12-03 (time-boxed, 10 min): NOT WRITTEN, decoded draft of Herc::reset 0x49ab04 (668 B) for the next agent.
// Compare Tank::reset (tank_p1.cpp:49). Herc differences read from retail:
//  floats (0x49ad98 = 0.0f) -> unk9b4, unk500, unkCd8, unk4f4, unk4f0 ; then unk4f8, unkCcc = 0.0f ; unkCc4 = 0
//  axisB (+0x5b4) and axisA (+0x5b0): axisReset(a, 0.0f, 0.25f) when non-null ; unkCe4 = 0 ; unk504 = 0
//  memset (+0xcec,0x30) (+0xbf0,0x40) (+0xb38,0x34) (+0xb6c,0x54) (+0x220,0x14) ; int at +0xd18 = -1 ; byte at +0xc30 = 0
//  part69c = 0 ; unk4f0 = 0 ; unkCd4 = 0 ; unk4f4 = 0 ; local TMat3F identity (flags &= ~6, ~2) ; setTransform (0x586508)
//  memset (+0xc50,0x7c) ; unkC50..C58 = 2 ; stepDelta = 0 ; unkCe4/unk9b4/unk500/unkCd8 = 0.0f ; unkCd0/unkCe0/unkCdc = 0.0f ;
//  unk9ac = unk9b0 = 1.0f (0x49ad9c) ; weapons = new WeaponArray (0x10c) ; if (def) copy def->bytes (+0x158, count at +0x128)
//  into a WeaponList and weapons->setSelection ; slotCopy[i] = def->slots[i] (+0x164, count +0x118) ; then 0x49ad75.. (watchA/watchB
//  reset, recalcMass: not decoded). Blocker: members +0xcd0, +0xcdc, +0xce0, +0xcec, +0xd18, +0xc30 have no names in herc_p.h (pads).
