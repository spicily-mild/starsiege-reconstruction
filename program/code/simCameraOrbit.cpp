// Reconstruction (Starsiege-only; draft of the SimCameraOrbit source, retail 1.000 0x404460-0x408800; every name is a GUESS, see simCameraOrbit.h).
// The exact functions are in the partial files simCameraOrbit_p1..p7.cpp (see below); this file holds the rest (not swapped).
//
// File bounds (evidence, camorb 2026-11-22). Start 0x404460: a copy of the helper set (Axis::get 0x404460 = refresh + load of +0x44, then the small inline probes
// 0x404470/0x404488/0x4044b0/0x4044cb/0x4044f4 and the Timer::reset/getElapsed callers 0x404524/0x404530), exactly as the vehicle files B/C open: NOT written, the delinker
// keeps it from retail; CamAxis::get (0x404460) is declared and called from updateAxes. The first function written is the constructor 0x40454c (first user of the vtable
// 0x6b5214, SimCollideable::SimCollideable 0x680aac + SimCollisionSphereImage 0x584710 + three Axis constructors 0x4839fc). End 0x408800: the type-descriptor/end block
// (0x4079a0 .. 0x4087a8: the two deleting destructors of the TaggedClass objects, the descriptors SimCameraOrbit/SimCollideable/SimCollisionSphereImage at 0x408150..0x4085b4,
// the SimCollisionImage deleting destructors 0x4087a8/0x4087d0) and the next file (SimCameraEasy, vtable 0x6b5494) starts at 0x408800 with the same helper set.
// Literals (data from 0x6b503c): the three default-argument literals .dtb .dtf .sae (grdBlock.h, grdFile.h, simAction.h: C38), then the format strings of drawHud
// ("%s %s", "%s %s (%s %s)", "%s %s (%s)" ...), "lockOrbit", "Camera", "SimCameraOrbit::maxDist", "%s", "", "cameraOrbit.sae", "GhostGroup",
// "focusCamera(\"orbitCamera\");", "orbitCamera", then the two "%8d %s\n" of the TaggedClass dump functions; data 0x6b4efc-0x6b4f98 are the two registration objects.
//
// Status (camorb, 2026-11-22). Written, exact (partial files, swapped): resetView 0x404968 (p1), onRemove 0x405090 + onDeleteNotify 0x4050c4 (p2), sub_4053d4 + initAxes
// 0x4053d4/0x405418 (p3), onSimObjectTransformQuery 0x4055c8 + clampSymmetric 0x4055e0 (p4), clampAround 0x4064c0 (p5), terrainHeight 0x406a30 (p6), findObject 0x407854 (p7).
// Exact but NOT swappable (here): the destructor 0x404988 (key virtual: its part emits the vtable, the slots reach functions not written), onAdd 0x404fd0 and onSimActionEvent
// 0x405174 (their literals "SimCameraOrbit::maxDist" at 0x6b508d and "%s"/"" are not dword-aligned in retail's pooled data), the event functions 0x407264-0x4074fc
// (SimCameraOrbitEvent getClass/ctor/pack and SimCameraOrbitKilledByEvent getClass/ctor/pack/unpack are exact; their classes' other slots, the vtables and the registration
// objects' static initialiser 0x407540 are the same part). Near misses (DIFF): ctor 80.7% (retail keeps this+0x1cc and this+0x3e8 in [esp]/[esp+4] around the member
// constructors; three Axis copies with the AxisRec copy order match), processEvent 98.3% (retail loads the address 0x509350 into ebx and calls through it: 5 bytes more per call,
// no declaration form found: __cdecl/__saveregs/pointer tried), restoreTarget identical (lead 2026-11-23: the agent's 6.28318530717959 is ...2d1c; spelled in full, 6.283185307179586, BC5 gives retail's ...2d18; not swapped: its dynamic_cast<Vehicle*> pulls the type-descriptor communals that broke p7),
// processQuery 97.7% (the inline copy of the transform: retail loads edi before esi), onSimCameraQuery 88.5% (retail keeps manager in edi), nextTarget 90.8% (the loop
// increments at its end and enters at the increment), vehicleAttachCamera 97.0% (the double bool conversion of isGhost() == true is in; the rest is register choice),
// loadSae 95.9%, onSimCameraOrbitEvent 98.4%, updateAxes 95.2% (retail keeps `this` in ebx and the axis pointer in esi), SimCameraOrbitEvent::unpack 76.7%
// (retail copies &p.x into ecx through eax), sub_40741c 93.3%, sub_406504 56% (retail's Point3F comparison is nested one-by-one), sub_40682c 72%, sub_406a6c not written.
// Not written (what they do, from the decompilation; the retail bytes are in the exe): drawHud 0x4049e0 (736 B: sets the HUD status lines 0 and 1 of the camera: texts from the
// tag dictionary (tags 0x2002f-0x20035) formatted with sprintf, depending on mode/disabled of the target and the scene state 0x88), update 0x40565c (2,712 B: the per-frame step: the
// axes (updateAxes), the target's transform (query 0x401 on the target), the speeds (axis values times the gains) into accelerations, the orbit matrix 0x4060f4, a terrain/ground
// test of the camera position (terrainHeight, groundHeight 0x406a6c: a downward line-of-sight query on the container with mask 0x2000), the collision of the camera sphere with
// SimCollideable::setPosition (0x680d48) in a SimCollisionInfoList (the Vector instances 0x40776c/0x40779c/0x4077b8 belong to it), the distance pulled in when the camera is blocked),
// orbitMatrix 0x4060f4 (972 B: dist/azimuth/elevation advance by the accelerations times dt, dist limited to minDist..maxDist, elevation to 1.0476 rad; the matrix is the eye offset
// rotated about X by -elevation and about Z by azimuth (plus the target's heading unless the variable lockOrbit is false), then moved by the target's position),
// groundHeight 0x406a6c (392 B), the Vector<SimCollisionInfo> instances 0x40776c-0x4077b8, the typed finder's type descriptors 0x4075e8-0x40776c and 0x407888-0x4079a0,
// the end block 0x407540-0x4075cc (static initialiser/destructor of the two registration objects), 0x4079a0-0x407a2c (deleting destructors), 0x407a60-0x407ff4 (16 type
// descriptors, the members of Vehicle), 0x407ff4-0x408138 (TaggedClass create/dump/initFields), 0x408150-0x4087a8 (type descriptors) and 0x4087a8-0x408800 (inline destructors).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
// the real classes the camera uses (W-049, 2026-11-28: were stand-ins in simCameraOrbit.h)
#include "vehicle_p.h"
#include "hudManager_p.h"
#include "PlayerManager.h"
#include "playerPacketStream_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)

// inline in the 1999 source (GUESS): clears a vector through a reference (retail: lea + stores through the pointer)
static inline void zero3(Point3F &p) { p.x = p.y = p.z = 0.0f; }

// ---- the two events -------------------------------------------------------------------------------------------------------------------------------------


// 0x40454c
SimCameraOrbit::SimCameraOrbit()
{
   id = 0x278;
   active = false;
   dirty = false;
   target = 0;
   netFlags.clear(0x100);
   eyeOffset.set(0, 0, 4.0f);
   zero3(speed);
   zero3(speed2);
   zero3(accel);
   dist = 20.0f;
   azimuth = 3.14159274f;
   elevation = 0;
   axisA.sub_483a8c(false, 1.0f, 1.0f);
   axisA.sub_483bd0(true, 0, 0, 0);
   axisA.sub_483c9c(true, 0, 0, 0);
   axisA.sub_483b04(true, 2.0f, 0, 0);
   axisB = axisA;
   axisC = axisA;
   target2 = 0;
   unk3c8 = 0;
   collisionMask = 0x3200;
   type = 0;
   image.center.set(0, 0, 0);
   image.radius = 1.75f;
   boundingBox.fMin.set(-1.75f, -1.75f, -1.75f);
   boundingBox.fMax.set(1.75f, 1.75f, 1.75f);
   memset(&targetId, 0, 0x38);
   rightHeld = false;
   zoomOn = false;
   observer = false;
   lastMat.identity();
   killer[0] = 0;
   hasSaved = false;
   savedTarget = 0;
   zero3(savedAngles);
   pm = 0;
}

// 0x404988 (slot 7)
SimCameraOrbit::~SimCameraOrbit()
{
}

// 0x404cc0 (GUESS name 0.3): attach to another target and take over its angles; with the console variable lockOrbit set the azimuth is relative to the target's heading
void SimCameraOrbit::restoreTarget(SimObject *to, float d, float azim, float elev)
{
   vehicleAttachCamera(this, (Vehicle *)to);
   dist = d;
   azimuth = azim;
   elevation = elev;
   SimMovement *v = dynamic_cast<SimMovement *>(to);   // retail: the descriptor of SimMovement (0x4075e8), not Vehicle (lead 2026-11-23)
   if (v && Console->getBoolVariable("lockOrbit", true))
      azimuth = azimuth - tmatHeading((TMat3F *)&v->getTransform());
   if (azimuth > 3.141592653589793)
      azimuth = azimuth - 6.283185307179586;
   else if (azimuth < -3.141592653589793)
      azimuth = azimuth + 6.283185307179586;
   zero3(speed);
   zero3(accel);
   zero3(speed);
   dirty = true;
}

// 0x404dec (slot 8)
bool SimCameraOrbit::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x40b:   // SimActionEventType
         return onSimActionEvent(static_cast<const SimActionEvent *>(event));
      case SimCameraOrbitEventType:
         return onSimCameraOrbitEvent(static_cast<const SimCameraOrbitEvent *>(event));
      case SimCameraOrbitKilledByEventType:
         strcpy(killer, (const char *)event + 0x20);
         break;
      case 0x414:   // SimCameraMountEventType
         if (!target)
            vehicleAttachCamera(this, 0);
         if (!active)
         {
            initAxes();
            loadSae();
            active = true;
         }
         if (!target)
            vehicleAttachCamera(this, 0);
         Console->setVariable("Camera", getName());
         if (!hudExtra)
         {
            SimGui::hudSub5093b8();
            SimGui::hudSetMode(true, true);
         }
         else if (!observer)
         {
            SimGui::hudSub5093b8();
            SimGui::hudSetMode(true, false);
         }
         return true;
      case 0x415:   // SimCameraUnmountEventType
         if (active)
         {
            if (bool(sae))
               ((SimActionHandler *)manager->findObject(1))->pop(this, (SimActionMap *)sae)   /* was soundAnimUnregister */;
            active = false;
            SimGui::HudManager *hud = SimGui::hudSub5093b8();
            hud->setStatusVisible(0, false);
            hud->setStatusVisible(1, false);
         }
         if (hasSaved)
         {
            clearNotify(savedTarget);
            restoreTarget(savedTarget, savedAngles.x, savedAngles.y, savedAngles.z);
            hasSaved = false;
            savedTarget = 0;
         }
         return true;
   }
   return false;
}

// 0x404fd0 (slot 13)
bool SimCameraOrbit::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(0x17);
   if (!id)
      manager->assignId(this, 0);
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   root->addObject(this);
   lastTime = manager->getCurrentTime();
   maxDist = Console->getFloatVariable("SimCameraOrbit::maxDist", 200.0f);
   minDist = 0;
   pm = manager->findObject(0x27c);
   if (pm)
      observer = ((PlayerPacketStreamClient *)pm)->isPlayback();
   return true;
}

// 0x405174 (GUESS name): the action events (input bindings) of the orbit camera: the axes, the target cycling, zoom
bool SimCameraOrbit::onSimActionEvent(const SimActionEvent *event)
{
   if (hasSaved)
      return false;
   switch (event->action)
   {
      case 0x7a12e:
      case 0x7a134:
         if (!rightHeld)
            axisSet(&axisA, event->device, event->fValue);
         break;
      case 0x7a131:
         if (event->fValue > 0.05f || event->fValue < -0.05f)
            zoomOn = false;
         if (!zoomOn)
            axisSet(&axisB, event->device, event->fValue);
         break;
      case 0x7a132:
         if (event->fValue > 0.05f || event->fValue < -0.05f)
            zoomOn = true;
         if (zoomOn)
            axisSet(&axisB, event->device, event->fValue);
         break;
      case 0x7a130:
         if (rightHeld)
            axisSet(&axisA, event->device, -event->fValue);
         else
            axisSet(&axisC, event->device, event->fValue);
         break;
      case 0x7a12a:
      case 0x7a12b:
      {
         PlayerManager *pmgr = (PlayerManager *)manager->findObject(0x273);
         Vehicle *v = dynamic_cast<Vehicle *>(target);
         if (pmgr && v)
         {
            PlayerManager::PlayerRep *rep = pmgr->findClient(*(int *)((char *)v + 0x314));
            if (rep)
               Console->printf("%s", rep->name);
            else
               Console->printf("");
         }
         break;
      }
      case 0x7a169:
         nextTarget(-1);
         break;
      case 0x7a168:
         nextTarget(1);
         break;
      case 0x7a1a4:
         if (event->fValue == 0.0f)
         {
            rightHeld = false;
            axisA.sub_4843b0(0, 0.25f);
         }
         else
         {
            rightHeld = true;
            axisC.sub_4843b0(0, 0.25f);
         }
         break;
      default:
         return false;
   }
   return true;
}

// 0x4054ac (slot 9)
bool SimCameraOrbit::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x400:   // SimCameraQueryType
         return onSimCameraQuery(static_cast<SimCameraQuery *>(query));
      case 0x401:   // SimObjectTransformQueryType
         return onSimObjectTransformQuery(static_cast<SimObjectTransformQuery *>(query));
      case 0x407:   // SimCollisionImageQueryType
         static_cast<SimCollisionImageQuery *>(query)->count = 1;
         static_cast<SimCollisionImageQuery *>(query)->image[0] = &image;
         image.transform = transform;
         return true;
      case 0x406:   // SimImageTransformQueryType
         static_cast<SimImageTransformQuery *>(query)->transform = transform;
         return true;
   }
   return false;
}

// 0x405518
bool SimCameraOrbit::onSimCameraQuery(SimCameraQuery *query)
{
   drawHud();
   update();
   query->cameraInfo.fov = 0.8f;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = worldFarPlane > 0.0f ? worldFarPlane : 1e7f;
   query->cameraInfo.tmat = transform;
   SimManager *m = manager;
   ActionCoordinator::find(m)->getFade(&query->cameraInfo);
   SimObject *fx = m->findObject(0x15);
   if (fx)
   {
      Point3F zero(0, 0, 0);
      listenerSet(fx, &query->cameraInfo.tmat, &zero);
   }
   return true;
}

// 0x405610 (GUESS name 0.3): the three axis values (times their gains) become the speeds
void SimCameraOrbit::updateAxes()
{
   CamAxis *a = &axisA;
   speed.x = a->get() * a->scale;
   a = &axisB;
   speed.y = a->get() * a->scale;
   a = &axisC;
   speed.z = a->get() * a->scale;
}

// 0x406504 (GUESS name 0.3; playerPacketStream calls it by this name as a free function): records the camera state: a mask byte of the parts that changed since the last
// call (target ghost index, position, speed, acceleration, angles), then those parts
void sub_406504(SimObject *cam, StreamIO *sio)
{
   SimCameraOrbit *c = (SimCameraOrbit *)cam;
   c->updateAxes();
   unsigned char mask = 0;
   int id = c->target ? ((SimNetObject *)c->target)->getNetIndex() : 0;
   if (id != c->targetId && id != -1)
   {
      mask = 1;
      c->targetId = id;
   }
   float dx = c->eyeOffset.x - c->sentPos.x;
   float dy = c->eyeOffset.y - c->sentPos.y;
   float dz = c->eyeOffset.z - c->sentPos.z;
   if (!(dx * dx < 1e-6f && dy * dy < 1e-6f && dz * dz < 1e-6f))
   {
      mask |= 2;
      c->sentPos = c->eyeOffset;
   }
   Point3F sent = c->sentSpeed;
   if (!(c->speed == sent))
   {
      mask |= 4;
      c->sentSpeed = c->speed;
   }
   sent = c->sentAccel;
   if (!(c->accel == sent))
   {
      mask |= 8;
      c->sentAccel = c->accel;
   }
   sent = c->sentAngles;
   if (c->dist != sent.x || c->azimuth != sent.y || c->elevation != sent.z)
   {
      mask |= 0x10;
      c->sentAngles.x = c->dist;
      c->sentAngles.y = c->azimuth;
      c->sentAngles.z = c->elevation;
   }
   sio->write(1, &mask);
   if (mask & 1)
   {
      int v = id;
      sio->write(4, &v);
   }
   if (mask & 2)
      sio->write(0xc, &c->eyeOffset);
   if (mask & 4)
      sio->write(0xc, &c->speed);
   if (mask & 8)
      sio->write(0xc, &c->accel);
   if (mask & 0x10)
      sio->write(0xc, &c->dist);
}

// 0x40682c (GUESS name 0.3; playerPacketStream calls it by this name): reads what sub_406504 wrote. In the recorded-only mode (a global flag) the values are only stored
// (recorded = true) and applied by the next call in the normal mode, the angles are then limited to a small step around the recorded ones
void sub_40682c(SimObject *cam, StreamIO *sio)
{
   SimCameraOrbit *c = (SimCameraOrbit *)cam;
   unsigned char mask;
   sio->read(1, &mask);
   if (!recordOnly)
   {
      if (c->recorded)
      {
         Net::GhostManager *gm = (Net::GhostManager *)c->getMgr()->findObject(0x25);
         vehicleAttachCamera(c, (Vehicle *)gm->resolveGhost(c->targetId));
         c->dist = c->sentAngles.x;
         c->azimuth = c->sentAngles.y;
         c->elevation = c->sentAngles.z;
      }
      c->recorded = false;
      if (mask & 1)
      {
         int id;
         sio->read(4, &id);
         if (id < 1 || id > 0x3ff)
            vehicleAttachCamera(c, 0);
         else
         {
            Net::GhostManager *gm = (Net::GhostManager *)c->getMgr()->findObject(0x25);
            vehicleAttachCamera(c, (Vehicle *)gm->resolveGhost(id));
         }
      }
      if (mask & 2)
         sio->read(0xc, &c->eyeOffset);
      if (mask & 4)
         sio->read(0xc, &c->speed);
      if (mask & 8)
         sio->read(0xc, &c->accel);
      if (mask & 0x10)
      {
         Point3F angles;
         sio->read(0xc, &angles);
         clampAround(&c->dist, angles.x, 5.0f);
         clampAround(&c->azimuth, angles.y, 0.0872665f);
         clampAround(&c->elevation, angles.z, 0.0872665f);
      }
   }
   else
   {
      c->recorded = true;
      if (mask & 1)
         sio->read(4, &c->targetId);
      if (mask & 2)
         sio->read(0xc, &c->sentPos);
      if (mask & 4)
         sio->read(0xc, &c->sentSpeed);
      if (mask & 8)
         sio->read(0xc, &c->sentAccel);
      if (mask & 0x10)
         sio->read(0xc, &c->sentAngles);
   }
}

// 0x406bf4 (GUESS name 0.3): loads cameraOrbit.sae and registers it with the manager's object 1; the scene state gets the value 1
void SimCameraOrbit::loadSae()
{
   if (!bool(sae))
   {
      SimManager *m = manager;
      SimObject *o = m->findObject(2);
      ResourceManager *rm = o ? ((ResHolder *)o)->rm : 0;
      sae = rm->load("cameraOrbit.sae", true);
   }
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae)   /* was soundAnimRegister */;
   }
   ActionCoordinator::find(manager)->cameraState = 1;
}

// 0x406cc0 (GUESS name 0.2; the Vehicle/Tank/Herc files call it by this name, as a free function): follow a vehicle; without one (or a removed one) the first
// vehicle that is controlled from another machine, then any vehicle; the orbit limits come from the size of the shape
void vehicleAttachCamera(SimObject *cam, Vehicle *v)
{
   SimCameraOrbit *c = (SimCameraOrbit *)cam;
   if (v == (Vehicle *)c->target && v)
      return;
   if (c->target)
      c->clearNotify(c->target);
   if (v && !v->isRemoved())
   {
      c->deleteNotify(v);
      c->target = v;
   }
   else
   {
      c->target = 0;
      {
         SimSetIterator it(c->getMgr());
         for (; *it; ++it)
         {
            Vehicle *cand = dynamic_cast<Vehicle *>(*it);
            if (cand && !cand->isRemoved() && cand->isRemote() == true)
            {
               c->deleteNotify(c->target = cand);
               break;
            }
         }
         if (!c->target)
         {
            SimSetIterator it2(c->getMgr());
            for (; *it2; ++it2)
            {
               Vehicle *cand = dynamic_cast<Vehicle *>(*it2);
               if (cand && !cand->isRemoved())
               {
                  c->deleteNotify(c->target = cand);
                  break;
               }
            }
         }
         if (!c->target)
            return;
      }
   }
   ShapeInstQuery q;
   q.type = 0x494;
   q.flag8 = 0;
   q.unk10 = 0;
   q.unk14 = 0;
   if (c->target->processQuery(&q) && q.inst)
   {
      c->eyeOffset.z = q.inst->shape->center.z;
      c->minDist = 1.75f + q.inst->shape->radius + 0.5f;
   }
   else
   {
      c->eyeOffset.z = 5.0f;
      c->minDist = 5.0f;
   }
}

// 0x406f34 (GUESS): an empty function
void sub_406f34() {}

// 0x406f38 (GUESS name 0.3): switch to the next vehicle of the GhostGroup (the direction argument of the callers is not read): own vehicle first when there
// is none, otherwise the next one after the current target whose side is in the player's mask (in the observer mode any controlled vehicle)
void SimCameraOrbit::nextTarget(int dir)
{
   SimSet *group = (SimSet *)manager->findObject("GhostGroup");
   if (!group)
      return;
   PlayerPacketStreamClient *ppc = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (ppc->isPlayback() || !group->size())
      return;
   Vehicle *own = ppc->vehicle();
   if (!target && own)
   {
      vehicleAttachCamera(this, own);
      return;
   }
   unsigned int mask;
   if (!hudExtra)
   {
      PlayerManager *plm = (PlayerManager *)manager->findObject(0x273);
      PlayerManager::PlayerRep *rep = plm->findClient(manager->getId());
      if (!rep)
         return;
      mask = rep->team;
      if (!observerView)
      {
         if (own && own->isPlayable())
         {
            vehicleAttachCamera(this, own);
            return;
         }
         mask = 0xf;
      }
   }
   int start = 0;
   int i;
   for (i = 0; i < group->size(); i++)
      if ((*group)[i] == target)
      {
         start = i;
         break;
      }
   Vehicle *v;
   do
   {
      for (;;)
      {
         do
         {
            i++;
            if (start == i)
               return;
            if (i >= group->size())
            {
               if (start == 0)
                  return;
               i = 0;
            }
            v = (Vehicle *)(*group)[i];
         } while ((v->getType() & 0x4200) == 0);
         if (!hudExtra)
            break;
         if (v->flag20d || v->isRemote() == true)
         {
            vehicleAttachCamera(this, v);
            return;
         }
      }
   } while ((v->unk428 & mask) == 0);
   vehicleAttachCamera(this, v);
}

// 0x4070d0 (GUESS name): the camera is told to look at a vehicle (posted by the server through SimCameraOrbitEvent); the previous target is kept and restored later
// when it is another one than the last; ends with the script command focusCamera("orbitCamera");
bool SimCameraOrbit::onSimCameraOrbitEvent(const SimCameraOrbitEvent *event)
{
   PlayerPacketStreamClient *ppc = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (ppc->isPlayback())
      return true;
   if (event->obj)
   {
      Vehicle *ev = dynamic_cast<Vehicle *>(event->obj);
      float heading = 0;
      if (ev)
         heading = tmatHeading((TMat3F *)&ev->getTransform());
      if (!target)
         nextTarget(1);
      bool saved = false;
      if (target && !hasSaved && target != event->obj)
      {
         hasSaved = true;
         savedTarget = target;
         saved = true;
         savedAngles.x = dist;
         savedAngles.y = azimuth;
         savedAngles.z = elevation;
         Vehicle *tv = dynamic_cast<Vehicle *>(target);
         if (tv)
            savedAngles.y = savedAngles.y + tmatHeading((TMat3F *)&tv->getTransform());
      }
      restoreTarget(event->obj, event->p.x, event->p.y + heading, event->p.z);
      if (saved)
         deleteNotify(savedTarget);
      Console->evaluate("focusCamera(\"orbitCamera\");", true, 0, 0);
   }
   return true;
}

// ---- the two events -------------------------------------------------------------------------------------------------------------------------------------

// 0x407264 (slot 5): the class object (registration object at 0x6b4efc)
Persistent::AbstractTaggedClass *SimCameraOrbitEvent::getClass() { return &t; }

// 0x40726c (the PlayerManager file calls it)
SimCameraOrbitEvent::SimCameraOrbitEvent()
{
   type = SimCameraOrbitEventType;
   obj = 0;
   p.x = p.y = p.z = 0.0f;
}

// 0x4072b8
void SimCameraOrbitEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   int gi = ps->getGhostManager()->getGhostIndex(obj);
   if (bs->writeFlag(gi != -1))
      bs->writeInt(gi, 10);
   float fx = p.x;
   bs->write(4, &fx);
   float fy = p.y;
   bs->write(4, &fy);
   float fz = p.z;
   bs->write(4, &fz);
}

// 0x407348
void SimCameraOrbitEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   if (bs->readFlag())
      obj = ps->getGhostManager()->resolveGhost(bs->readInt(10));
   bs->read(4, &p.x);
   bs->read(4, &p.y);
   bs->read(4, &p.z);
   address.set(manager->findObject("orbitCamera"));
}

// 0x407414 (slot 5)
Persistent::AbstractTaggedClass *SimCameraOrbitKilledByEvent::getClass() { return &t; }

// 0x40741c (GUESS name; the Vehicle file calls it, vehicle_m.h declares the third argument as an int): posts the name of the killer to the camera (object 0x278)
void sub_40741c(SimManager *m, int controlType, int tgt)
{
   const char *name = (const char *)tgt;
   if (strlen(name))
   {
      SimCameraOrbitKilledByEvent *ev = new SimCameraOrbitKilledByEvent;
      ev->address.set(0x278, controlType);
      strncpy(ev->name, name, 0x7f);
      ev->name[0x7f] = 0;
      m->postCurrentEvent(ev);
   }
}

// 0x407488
SimCameraOrbitKilledByEvent::SimCameraOrbitKilledByEvent()
{
   type = SimCameraOrbitKilledByEventType;
   name[0] = 0;
}

// 0x4074c0
void SimCameraOrbitKilledByEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->writeInt(strlen(name), 7);
   bs->write(strlen(name), name);
}

// 0x4074fc
void SimCameraOrbitKilledByEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   int len = bs->readInt(7);
   bs->read(len, name);
   name[len] = 0;
   address.set(0x278, 0);
}

// 0x6b4efc, 0x6b4f94: the registration objects (static initialiser 0x407540, destructor 0x4075cc)
Persistent::TaggedClass<SimCameraOrbitEvent> SimCameraOrbitEvent::t(SimCameraOrbitEventType);
Persistent::TaggedClass<SimCameraOrbitKilledByEvent> SimCameraOrbitKilledByEvent::t(SimCameraOrbitKilledByEventType);



