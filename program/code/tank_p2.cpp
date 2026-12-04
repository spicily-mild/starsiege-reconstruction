// Reconstruction (Starsiege-only; draft of the middle of the 1999 Tank sources, retail 1.000 0x430918-0x432b00; the exact runs are swapped as
// partial files tank_p2a.cpp ...). All names are GUESSES, see tank_p.h.
#include "tank_p.h"
#include "soundFX.h"   // Sfx::Manager (was the stand-in EffectManager of the headers)
#include "code/vehicleCollImg_q.h"   // VehicleCollisionImage::setup 0x46d460 (was Sub518::sub_46d460, stand-in, 2026-12-04)
#include <string.h>
#include <m_mul.h>
#include "console.h"

extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)
// was extern void sub_61ac10(TS::ShapeInstance::NodeInstance *n);  (stand-in, 2026-12-04: TS::ShapeInstance::NodeInstance::animateThis)
//                           // 0x61ac10 (GUESS 0.1)

// 0x430918 (vtable slot 69)
void Tank::updateAimVector()
{
   aimBlock.a = aimVec;
}

// 0x430940 (vtable slot 70)
void Tank::setAimFromVector(const Point3F *v)
{
   unkCb0 = v->x;
   unkCb4 = unkC88 + v->z;
   while (unkCb4 > 3.14159265358979323846)
      unkCb4 -= 6.2831855f;
   while (unkCb4 < -3.14159265358979323846)
      unkCb4 = 6.2831855f + unkCb4;
   flagCac = 1;
}

// 0x430cc4 (vtable slot 72, scripting-table name getEyePosition): the second row of the vehicle transform turned by the turret angle
Point3F Tank::getEyePosition()
{
   TMat3F tm = xform;
   tm.preRotateZ(unkC88);
   return Point3F(tm.m[1][0], tm.m[1][1], tm.m[1][2]);
}

// 0x430df4 (vtable slot 62, scripting-table name getEyeTransform): the eye transform: the aim rotation at the eye offset, times the
// node transform, times the vehicle transform
void Tank::getEyeTransform(TMat3F *out)
{
   obj594->setDetailLevel(0);
   obj594->updateDetail();
   TMat3F node;
   node = obj594->xformAt(nodeIndex);
   TMat3F rm(*(EulerF *)&aimBlock, eyePos);
   TMat3F tmp;
   m_mul(rm, node, &tmp);
   m_mul(tmp, xform, out);
}

// 0x430eac (GUESS 0.2): the turn that eases the turret back when the turn control is released (the degree-size test ends the easing)
float Tank::sub_430eac()
{
   if ((unkC88 > 0.0f ? unkC88 : -unkC88) < 0.017453292f)
   {
      flagC3c = 0;
      return 0.0f;
   }
   float rate = -unkC88 / stepDelta;
   float lim = def->aimRate;
   if ((rate > 0.0f ? rate : -rate) > lim)
   {
      if (unkC88 > 0.0f)
         return -lim * stepDelta;
      return lim * stepDelta;
   }
   return -unkC88;
}

// 0x430f70 (GUESS 0.2): the turret controls: the pitch target from the pitch axis, the turn target from the turn axis (wrapped to +-pi)
void Tank::sub_430f70()
{
   Axis *a = axisD;
   unkCb0 = a->get() * a->scale * v450.x;
   Axis *b = axisC;
   float d = b->get() * b->scale;
   if (flagC3c)
   {
      if (d == unkC44)
         d = sub_430eac();
      else
         flagC3c = 0;
   }
   if (d != 0.0f)
   {
      axisC->clear();
      float c = unkC88 + d;
      if (c > 3.14159265358979323846)
         c -= 6.2831855f;
      else if (c < -3.14159265358979323846)
         c = 6.2831855f + c;
      unkCb4 = c;
      flagCac = 1;
   }
}

// 0x431064 (GUESS 0.2): build the eye transform for the camera: mode 1 follows the part's transform (or hands the camera to the orbit camera),
// otherwise the node's matrix is used; then the aim rotation times it times the vehicle transform, with the columns made orthonormal
void Tank::sub_431064()
{
   TMat3F base;
   TMat3F rm;
   TMat3F t1;
   if (mode == 1)
   {
      if (part69c)
      {
         base = xform6a0;
         xform = part69c->xf94;
         Point3F v = part69c->vel194;
         float t = manager->getCurrentTime() - part69c->t308;
         v.x = t * v.x;
         v.y = t * v.y;
         v.z = t * v.z;
         xform.p += v;
      }
      else
      {
         SimObject *cam = manager->findObject("orbitCamera");
         if (cam)
         {
            vehicleAttachCamera(cam, this);
            Console->evaluate("focusCamera(\"orbitCamera\");");
            sub_4053d4(cam);
         }
         return;
      }
   }
   else
   {
      int i = nodeIndex;
      TS::ShapeInstance::NodeInstance *n = obj594->getNode(i);   // was (ShapeNode *) obj594->getNode(i), a stand-in for NodeInstance (W-014)
      n->animateThis((TS::ShapeInstance *)obj594);   // was sub_61ac10(n) (stand-in), 2026-12-04
      base = *n->fpTransform;
   }
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}

// 0x431414 (GUESS 0.2): the image flag at +0x224 is set while a point (the camera?) is within 1 unit (squared distance < 1.0) of the eye
void Tank::sub_431414(ShapeHdr2 *o)
{
   Point3F *p = &o->p4->pos98;
   Point3F *q = &xform2.p;
   if ((p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y) + (p->z - q->z) * (p->z - q->z) < 1.0f)
      image->flag224 = 1;
   else
      image->flag224 = 0;
}

// 0x431480 (vtable slot 60, retail name Vehicle::initShapeNodes): set up the shape nodes of the vehicle: the head node's matrix becomes the
// turret matrix at +0xc84 and every node named "head", "head0", "head1", ... shares it (the literal "head " is patched in place, as retail does)
void Tank::initShapeNodes()
{
   if (!def->noSim)
   {
      Vehicle::initShapeNodes();
      obj594->fRootDeltaTransform.identity();
      for (int i = 0; i < hdr590->fDetails.size(); i++)
      {
         obj594->setDetailLevel(i);
         obj594->updateDetail();
      }
      int idx = obj594->getShape().findNode("head0");
      TS::ShapeInstance::NodeInstance *n = obj594->getNode(idx);
      turretMat = n->fpTransform;
      n->fActive = 0;
      char *name = "head ";
      name[4] = 0;
      for (;;)
      {
         idx = obj594->getShape().findNode(name);
         if (idx == -1)
            break;
         n = obj594->getNode(idx);
         n->fpTransform = turretMat;
         n->fActive = 0;
         for (TS::ShapeInstance::NodeInstance *c = n->fpChild; c; c = c->fpNext)
            c->fpParentTransform = turretMat;
         if (name[4] == 0)
            name[4] = '0';
         else
            name[4]++;
      }
   }
}

// 0x432328 (vtable slot 55, GUESS 0.3): the vehicle's mode changes: the velocity is cleared (unless the new mode is 4) and, on a ghost, a
// correction is pushed and the effects of modes 2 and 3 are started
void Tank::setMode(int newMode)
{
   if (newMode != 4)
      lVelocity.set();
   unkC90 = 0;
   unk4f0 = 0;
   unk500 = 0;
   float zero = 0;
   lVelocity.z = min(zero, lVelocity.z);
   vCbc.set();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (flags714.test(0x800000))
         unkCd8 = manager->getCurrentTime();
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      if (manager->getCurrentTime() - unkCd8 > 1.5f)
      {
         unkCd8 = manager->getCurrentTime();
         Point3F v = lVelocity;
         v.x = -v.x;
         v.y = -v.y;
         v.z = -v.z;
         vfunc58(&v);
         switch (newMode)
         {
         case 2:
         case 3:
            {
               Point3F p;
               p.set();
               Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
               if (fx)
                  fx->playAt(0x706d8, xform, p);
            }
            break;
         case 4:
            {
               Point3F p;
               p.set();
               Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
               if (fx)
                  fx->playAt(0x706d7, xform, p);
            }
            break;
         }
      }
   }
   Vehicle::setMode(newMode);
}

// 0x4324f0 (vtable slot 58, GUESS 0.2): turn a world-space vector into the turret's frame: rotate it by the inverse vehicle rotation, then by
// the inverse of the turret turn, and keep the result at +0x648 (normalised); the net object is marked for an update
void Tank::vfunc58(const Point3F *v)
{
   Point3F out;
   float a = unkC88;
   EulerF e;
   e.x = 0;
   e.y = 0;
   e.z = a;
   RMat3F rm;
   e.makeMatrix(&rm);
   rm.inverse();
   m_mul(*v, RMat3F(getInvRotation()), &out);
   m_mul(out, rm, &v648);
   v648.normalizef();
   setMaskBits(0x20000);
}

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (GUESS 0.2: a container of the manager, by id)

// 0x432790 (GUESS 0.3): set up the physics of the vehicle from its definition: bounding box from the shape's sphere, movement flags, mass,
// the collision mask (none on a ghost); the vehicle enters the container of the manager
void Tank::sub_432790()
{
   VehicleDef *d = def;
   ((VehicleCollisionImage *)&sub518)->setup(obj594, SimGame::get()->getManager(SimGame::SERVER) == manager, d->pos48, d->unk54);
   float r = obj594->getShape().fRadius;
   Point3F c = obj594->getShape().fCenter;
   boundingBox.fMin.set(-r, -r, -r);
   boundingBox.fMin += c;
   boundingBox.fMax.set(r, r, r);
   boundingBox.fMax += c;
   flags.set(1);
   flags.clear(4);
   flags.set(2);
   flags.set(0x10);
   coefficient.drag = 1.0f;
   if (isGhost())
      collisionMask = 0;
   else
   {
      collisionMask = 0x3a16;
      forceMask |= 1;
   }
   setMass(def->unk58);
   findObject(manager, 7, 0)->addObject(this);
   vCbc.set();
   unkCe0 = -1000.0f;
   vCc8.set(0, 0, 1.0f);
}

// a global list in the Tank file (0x71e494; its static constructor and destructor are at 0x432ae0 and 0x432af0); GUESS name and element type
Vector<int> tankDamageLists;

// 0x43296c (vtable slot 59, GUESS 0.3): build the damage lookup of the vehicle; three of its entries are cleared, and the global list is
// filled once with one entry per slot
void Tank::vfunc59()
{
   buildDamageLookup(0xd, 0x23, true);
   unk67c[0x15 - unk660] = 0;
   unk67c[0x1a - unk660] = 0;
   unk67c[0x1b - unk660] = 0;
   unk668 = &tankDamageLists;
   if (tankDamageLists.empty())
   {
      for (int i = 0; i < unk664; i++)
      {
         int z = 0;
         tankDamageLists.push_back(z);
      }
   }
}

// 0x432a30 (vtable slot 71, scripting-table name getMountPosition): the three weapon mounts 0, 1, 2 are the shape nodes -16, -18, -15
void Tank::getMountPosition(int mount, Point3F *out)
{
   switch (mount)
   {
   case 2:
      mount = -15;
      break;
   case 0:
      mount = -16;
      break;
   case 1:
      mount = -18;
      break;
   }
   Vehicle::getMountPosition(mount, out);
}

// 0x432a58 (GUESS 0.1; nothing calls it): hand out the vehicle transform, lifted by the definition's height
bool Tank::sub_432a58(SimImageTransformQuery *q)
{
   q->transform = xform;
   q->transform.p.z += def->pos48.z;
   return true;
}

// 0x432a80 (processQuery case 0x495)
bool Tank::sub_432a80(SimQuery *q)
{
   sub_46cd58(q);
   return true;
}

// 0x432a88 (SimMovement vtable slot 53, addForce): forces of kind 1 are strengthened by 2.5
bool Tank::addForce(int ftype, const Point3F &vector, bool ignoreMass)
{
   Point3F v = vector;
   if (ftype == 1)
   {
      v.x = 2.5f * v.x;
      v.y = 2.5f * v.y;
      v.z = 2.5f * v.z;
   }
   return SimMovement::addForce(ftype, v, ignoreMass);
}
