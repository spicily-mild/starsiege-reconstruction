// Reconstruction (Starsiege-only; draft of the SimCameraFly source, retail 1.000 0x48b5a8-0x48d53c; every name is a GUESS, see simCameraFly_p.h).
// File bounds (camfly, 2026-11-26). Start 0x48b5a8: the same helper set as the orbit/easy files (CamAxis::get 0x48b5a8 = refresh 0x484010 + load of +0x44, then the
// small inline probes 0x48b5b8..0x48b690 and the Timer callers), not written (the delinker keeps it from retail). The functions 0x48b288-0x48b5a8 before it are
// three Vector<T> ctor/dtor/resize triples (48/28/156 B, 92/28/216 B) of the previous file (esNavMarkerFp, swapped from 0x48aae8): not this file. First user of the vtable
// 0x6c6f80 is the constructor 0x48b694. The file holds the constructor, destructor, processEvent, onAdd, processQuery, the camera/transform queries, the two small
// physics helper classes (FlyLinear 0x48cea4-0x48d210 / FlyAngular), the recording functions 0x48c98c/0x48ca0c and the loader 0x48cda8. End 0x48d53c: the next file
// (simCameraWaypoint.cpp, swapped) starts with SimCameraPathRep::getClass 0x48d53c; the file's data is 0x6c6f48-0x6c7034 (two floats, the three literals
// ".dtb" ".dtf" ".sae" of the default-argument headers, "Camera", "camera.sae", the type pointer and the vtable at 0x6c6f80).
// Status (camfly, 2026-11-26): 23 functions written. Exact and swapped (partial files, moved out of this file into simCameraFly_p1..p5.cpp, gate ALL CHECKS PASSED): onSimObjectTransformQuery
// 0x48c300 (p1), clampNear 0x48c948 + sub_48c98c 0x48c98c (p2), attach 0x48cb94 (p3), FlyLinear ctor/set/step(quat)/step(matrix) 0x48cea4-0x48cf60 (p4), FlyAngular ctor/set 0x48d1c0 (p5).
// Exact here but NOT swappable: destructor 0x48be4c, processEvent 0x48bea4 (CALLS), onAdd 0x48c000, processQuery 0x48c070 (the vtable part would own _DATA from the floats 0x6c6f48 through
// the literal "camera.sae" 0x6c6f66, which loadSae 0x48cda8 (94.4%) owns, to the vtable 0x6c6f80). Near misses: ctor 99.8% (retail calls FlyLinear's ctor with the two lea only once; mine repeats them),
// onSimCameraQuery 98.8% (retail loads the manager into ebx once), updateAxes (this in esi instead of ebx; as the orbit's), sub_48ca0c 97.7% (retail tests recordOnly with cmp byte, mine mov al/test),
// FlyLinear::step 0x48cf60 99.5% (-S: edx/eax roles in the *target copy), FlyAngular::step 0x48d238 98.5% (retail copies the final Point3F twice), onSimActionEvent 0x48cbf8 67% (retail keeps this in ebx,
// switch value in eax), update 0x48c3bc 78% (collision loop; retail binds the surface list to a reference, uses an inline nearZero(float) for dt*dt < 1e-12 and a local bool), loadSae 94% (retail keeps
// manager in ebp and the SimObject in edi). Helpers of the 1999 source seen: nearZero(float v) = v*v < 1e-12 (bool temp, argument copy), Point3F operators (+=, -=) and Point3F(x,y,z) argument temporaries.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient (W-049: was a stand-in in simCameraOrbit.h)
#include <string.h>
#include "simAction.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include <math.h>

// GUESS: an inline of the 1999 source (the retail code compares through a bool temp and copies the argument)
static inline bool nearZero(float v) { return v * v < 1e-12f; }

float flySpeed = 100.0f;         // 0x6c6f48
float flySpeedBoost = 1000.0f;   // 0x6c6f4c

// 0x48b694
SimCameraFly::SimCameraFly() : lin(inLin, inAng)
{
   netFlags.clear(0x100);
   pm = 0;
   active = false;
   boost = false;
   inLin.set(0, 0, 0);
   inAng.set(0, 0, 0);
   lin.set(flySpeed, flySpeed * 0.5f, flySpeed * 0.3);
   ang.set(1.5707964f, 0.7853982f, 0.7f);
   lin.pos.set(0, 0, 500.0f);
   ax0.sub_483a8c(false, 1.0f, 1.0f);
   ax0.sub_483bd0(true, 0, 0, 0);
   ax0.sub_483c9c(true, 0, 0, 0);
   ax0.sub_483b04(true, 0, 0, 20.0f);
   ax1 = ax0;
   ax2 = ax0;
   ax3 = ax0;
   ax4 = ax0;
   ax5 = ax0;
   collisionMask = 0x3202;
   type = 0;
   image.radius = 0.5f;
   image.center.set(0, 0, 0);
   boundingBox.fMin.set(-0.5f, -0.5f, -0.5f);
   boundingBox.fMax.set(0.5f, 0.5f, 0.5f);
}

// 0x48be4c (slot 7)
SimCameraFly::~SimCameraFly()
{
}

static inline void quatFromMat(const RMat3F &m, QuatF &q) { q.set(m); }

// 0x48bea4 (slot 8)
bool SimCameraFly::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x40b:
         return onSimActionEvent(static_cast<const SimActionEvent *>(event));
      case 0x405:
      {
         const SimObjectTransformEvent *e = static_cast<const SimObjectTransformEvent *>(event);
         quatFromMat(e->tmat, ang.q);
         const Point3F &p = e->tmat.p;
         lin.pos = p;
         lin.vel.set(0, 0, 0);
         ang.vel.set(0, 0, 0);
         break;
      }
      case 0x414:
         if (!active)
         {
            loadSae();
            lin.vel.set(0, 0, 0);
            ang.vel.set(0, 0, 0);
            attach((SimObject *)*(const int *)((const char *)event + 0x20));
            active = true;
         }
         Console->setVariable("Camera", getName());
         break;
      case 0x415:
         if (active)
         {
            if (bool(sae))
            {
               SimManager *m = manager;
               ((SimActionHandler *)m->findObject(1))->pop(this, (SimActionMap *)sae);
            }
            active = false;
         }
         break;
      default:
         return false;
   }
   return true;
}

// 0x48c000 (slot 13)
bool SimCameraFly::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(0x17);
   if (!id)
      manager->assignId(this, 0);
   lastTime = manager->getCurrentTime();
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   root->addObject(this);
   pm = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   return true;
}

// 0x48c070 (slot 9)
bool SimCameraFly::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x400:
         return onSimCameraQuery(static_cast<SimCameraQuery *>(query));
      case 0x401:
         return onSimObjectTransformQuery(static_cast<SimObjectTransformQuery *>(query));
      case 0x407:
         static_cast<SimCollisionImageQuery *>(query)->count = 1;
         static_cast<SimCollisionImageQuery *>(query)->image[0] = &image;
         image.transform = transform;
         return true;
      case 0x406:
      {
         SimImageTransformQuery *iq = static_cast<SimImageTransformQuery *>(query);
         iq->transform = transform;
         return true;
      }
   }
   return false;
}

// 0x48c0dc (GUESS name): the camera query: steps the flight by the time since the last query, then answers with the transform (re-orthonormalised) and the projection
bool SimCameraFly::onSimCameraQuery(SimCameraQuery *query)
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   lastTime = now;
   update(dt);
   query->cameraInfo.fov = 0.6f;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = worldFarPlane > 0.0f ? worldFarPlane : 1e7f;
   query->cameraInfo.tmat = transform;
   query->cameraInfo.tmat.normalize();
   ActionCoordinator::find(manager)->getFade(&query->cameraInfo);
   SimManager *m = manager;
   SimObject *fx = m->findObject(0x15);
   if (fx)
      listenerSet(fx, &query->cameraInfo.tmat, &lin.vel);
   return true;
}

// 0x48c300 (GUESS name)
bool SimCameraFly::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   TMat3F &tm = query->tmat;
   QuatF *qp = &ang.q;
   const Point3F *pp = &lin.pos;
   tm.p = *pp;
   qp->makeMatrix(&tm);
   tm.flags |= 2;
   return true;
}

// 0x48c330 (GUESS name 0.3): the six axis values (times their scale) become the inputs: three of the linear, three of the angular part
void SimCameraFly::updateAxes()
{
   CamAxis *a = &ax0;
   inLin.x = a->get() * a->scale;
   a = &ax1;
   inLin.y = a->get() * a->scale;
   a = &ax2;
   inLin.z = a->get() * a->scale;
   a = &ax3;
   inAng.x = a->get() * a->scale;
   a = &ax4;
   inAng.y = a->get() * a->scale;
   a = &ax5;
   inAng.z = a->get() * a->scale;
}

// 0x48c3bc (GUESS name 0.3): one flight step of dt seconds; the new position is tried up to three times against the collision container (the sphere slides along what it hits)
void SimCameraFly::update(float dt)
{
   if (nearZero(dt))
      return;
   bool rec;
   if (pm != 0)
   {
      if (pm->isRecording())
      {
         rec = true;
         goto have;
      }
   }
   rec = false;
have:
   if (!rec || recordOnly)
      updateAxes();
   FlyLinear savedLin = lin;
   FlyAngular savedAng = ang;
   ang.step(&inAng, dt);
   lin.step(&inLin, &ang.q, dt);
   int tries = 0;
   for (;;)
   {
      tries++;
      if (tries > 3)
      {
         lin = savedLin;
         ang = savedAng;
         return;
      }
      bool hit = false;
      SimCollisionInfoList list;
      TMat3F tm;
      tm.p = lin.pos;
      ang.q.makeMatrix(&tm);
      tm.flags |= 2;
      if (setPosition(tm, &list, false))
         return;
      Point3F v = lin.vel;
      Point3F sum(0, 0, 0);
      for (int i = 0; i < list.size(); i++)
      {
         SimCollisionInfo &info = list[i];
         CollisionSurfaceList &sl = info.surfaces;
         for (int j = 0; j < sl.size(); j++)
         {
            CollisionSurface &cs = sl[j];
            RMat3F rm = sl.tWorld;
            Point3F n;
            m_mul(cs.normal, rm, &n);
            float dd = m_dot(n, v);
            if (dd < 0.0f)
            {
               sum.x += n.x;
               sum.y += n.y;
               sum.z += n.z;
               hit = true;
            }
         }
      }
      if (!hit)
      {
         setPosition(tm, &list, true);
         return;
      }
      sum.normalize(1.0f);
      float d = m_dot(sum, v);
      if (d < 0.0f)
      {
         lin = savedLin;
         float k = -1.5f * d;
         sum.x = k * sum.x;
         sum.y = k * sum.y;
         sum.z = k * sum.z;
         lin.vel.x = sum.x + v.x;
         lin.vel.y = sum.y + v.y;
         lin.vel.z = sum.z + v.z;
         v = lin.vel;
         Point3F zero(0, 0, 0);
         lin.step(&zero, &ang.q, dt);
      }
   }
}

// 0x48c948 (GUESS name 0.3): keeps *v within range of center
void clampNear(float *v, float center, float range)
{
   if (*v > center)
   {
      if (*v - center > range)
         *v = center + range;
   }
   else if (*v - center < -range)
      *v = center - range;
}

// 0x48c98c (GUESS name 0.3, as playerPacketStream_p.h: a free function): records the flight state
void sub_48c98c(SimObject *cam, StreamIO *s)
{
   SimCameraFly *c = (SimCameraFly *)cam;
   c->updateAxes();
   s->write(0xc, &c->inLin);
   s->write(0xc, &c->inAng);
   s->write(0xc, &c->lin.pos);
   s->write(0xc, &c->lin.vel);
   s->write(0x10, &c->ang.q);
   s->write(0xc, &c->ang.vel);
}

// 0x48ca0c (GUESS name 0.3, as playerPacketStream_p.h): reads a recorded flight state; outside the recorded-playback mode it takes it over (position clamped to 2 units around the recorded one)
void sub_48ca0c(SimObject *cam, StreamIO *s)
{
   SimCameraFly *c = (SimCameraFly *)cam;
   Point3F pos, vel;
   QuatF q;
   Point3F avel;
   if (recordOnly == false)
   {
      s->read(0xc, &c->inLin);
      s->read(0xc, &c->inAng);
   }
   else
   {
      s->read(0xc, &c->inLin);
      s->read(0xc, &c->inAng);
   }
   s->read(0xc, &pos);
   s->read(0xc, &vel);
   s->read(0x10, &q);
   s->read(0xc, &avel);
   if (!recordOnly)
   {
      c->lin.vel = vel;
      c->ang.vel = avel;
      clampNear(&c->lin.pos.x, pos.x, 2.0f);
      clampNear(&c->lin.pos.y, pos.y, 2.0f);
      clampNear(&c->lin.pos.z, pos.z, 2.0f);
      QuatF *aq = &c->ang.q;
      float dot = q.x * aq->x + q.y * aq->y + q.z * aq->z + q.w * aq->w;
      if (fabs(dot) > 0.03490658503988659)
         c->ang.q = q;
   }
}

// 0x48cb94 (GUESS name 0.3): takes over the position and orientation of a target
void SimCameraFly::attach(SimObject *target)
{
   if (target)
   {
      SimObjectTransformQuery q;
      if (target->processQuery(&q))
      {
         lin.pos = q.tmat.p;
         ang.q.set(q.tmat);
      }
   }
   lastTime = manager->getCurrentTime();
}

// 0x48cbf8 (GUESS name 0.3): the input actions: the six axes, the reset of the motion and the speed toggle
bool SimCameraFly::onSimActionEvent(const SimActionEvent *event)
{
   switch (event->action)
   {
      case 0x7a12e:
      case 0x7a134:
         axisSet(&ax1, event->device, event->fValue);
         break;
      case 0x7a12d:
         axisSet(&ax0, event->device, event->fValue);
         break;
      case 0x7a12f:
         axisSet(&ax2, event->device, event->fValue);
         break;
      case 0x7a130:
         axisSet(&ax3, event->device, event->fValue);
         break;
      case 0x7a131:
         axisSet(&ax5, event->device, event->fValue);
         break;
      case 0x7a132:
         axisSet(&ax4, event->device, event->fValue);
         break;
      case 0x7a133:
      {
         lin.vel.set(0, 0, 0);
         ang.vel.set(0, 0, 0);
         EulerF e(0, 0, 0);
         ang.q.set(e);
         break;
      }
      case 0x7a135:
         boost = !boost;
         if (boost)
            lin.set(flySpeedBoost, flySpeedBoost * 0.5f, flySpeedBoost * 0.3);
         else
            lin.set(flySpeed, flySpeed * 0.5f, flySpeed * 0.3);
         break;
      default:
         return false;
   }
   return true;
}

// 0x48cda8 (GUESS name 0.3): loads camera.sae and registers it with the action handler (not while the recorded playback runs the camera)
void SimCameraFly::loadSae()
{
   if (!hudExtra)
   {
      if (!pm)
         return;
      if (pm->isPlayback())
         return;
   }
   if (!bool(sae))
   {
      Resource<SimActionMap> &r = sae;
      SimManager *m = manager;
      SimObject *o = m->findObject(2);
      ResourceManager *rm = o ? ((ResHolder *)o)->rm : 0;
      r = rm->load("camera.sae", true);
   }
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae);
   }
}

// 0x48cea4 (GUESS): the two pointers are not used
FlyLinear::FlyLinear(Point3F &a, Point3F &b)
{
   c0c = 0;
   c10 = 0;
   c18 = 0;
   c1c = 0;
   c14 = 0;
   vel.set(0, 0, 0);
   pos.set(0, 0, 0);
}

// 0x48cee0
void FlyLinear::set(float a, float b, float c)
{
   c0c = a;
   c10 = b;
   c18 = c;
   c14 = c10 / (c0c * c0c);
}

// 0x48cf08
void FlyLinear::step(const Point3F *target, const QuatF *q, float dt)
{
   Point3F t;
   m_mul(*target, *q, &t);
   step(&t, dt);
}

// 0x48cf30
void FlyLinear::step(const Point3F *target, const RMat3F *m, float dt)
{
   Point3F t;
   m_mul(*target, *m, &t);
   step(&t, dt);
}

// 0x48cf60 (GUESS name 0.3): one integration step towards the target acceleration, with a speed-dependent drag
void FlyLinear::step(const Point3F *target, float dt)
{
   Point3F t = *target;
   float k = c10;
   t.x = k * t.x;
   t.y = k * t.y;
   t.z = k * t.z;
   Point3F d = t;
   d -= vel;
   float r = c18 / c0c;
   d.x = r * d.x;
   d.y = r * d.y;
   d.z = r * d.z;
   t += d;
   t.z -= c1c;
   pos += Point3F(vel.x * dt + 0.5f * t.x * dt * dt, vel.y * dt + 0.5f * t.y * dt * dt, vel.z * dt + 0.5f * t.z * dt * dt);
   vel.x += t.x * dt;
   vel.y += t.y * dt;
   vel.z += t.z * dt;
   Point3F v = vel;
   if (nearZero(v.x) && nearZero(v.y) && nearZero(v.z))
      return;
   v.normalize(1.0f);
   v.x = vel.x * vel.x * c14 * dt * v.x;
   v.y = vel.y * vel.y * c14 * dt * v.y;
   v.z = vel.z * vel.z * c14 * dt * v.z;
   vel -= v;
}

// 0x48d1c0
FlyAngular::FlyAngular()
{
   EulerF e(0, 0, 0);
   q.set(e);
   c10 = 0;
   c14 = 0;
   Point3F *v = &vel;
   c1c = 0;
   c18 = 0;
   v->set(0, 0, 0);
}

// 0x48d210
void FlyAngular::set(float a, float b, float c)
{
   c10 = a;
   c14 = b;
   c1c = c;
   c18 = c14 / (c10 * c10);
}

// 0x48d238 (GUESS name 0.3): as FlyLinear::step, the position change becomes a rotation (an EulerF turned into a quaternion and multiplied onto q)
void FlyAngular::step(const Point3F *target, float dt)
{
   Point3F t(target->x, target->y, target->z);
   float k = c14;
   t.x = k * t.x;
   t.y = k * t.y;
   t.z = k * t.z;
   Point3F d = t;
   d -= vel;
   float r = c1c / c10;
   d.x = r * d.x;
   d.y = r * d.y;
   d.z = r * d.z;
   t += d;
   EulerF e(vel.x * dt + 0.5f * t.x * dt * dt, vel.y * dt + 0.5f * t.y * dt * dt, vel.z * dt + 0.5f * t.z * dt * dt);
   QuatF dq(e);
   QuatF tmp;
   q = m_mul(dq, q, &tmp);
   vel.x += t.x * dt;
   vel.y += t.y * dt;
   vel.z += t.z * dt;
   Point3F w(vel.x, vel.y, vel.z);
   if (nearZero(w.x) && nearZero(w.y) && nearZero(w.z))
      return;
   w.normalize(1.0f);
   w.x = vel.x * vel.x * c18 * dt * w.x;
   w.y = vel.y * vel.y * c18 * dt * w.y;
   w.z = vel.z * vel.z * c18 * dt * w.z;
   vel -= Point3F(w);
}
