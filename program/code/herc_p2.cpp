// Reconstruction (Starsiege-only; draft of the three 1999 Herc files after the constructor file, retail 1.000 0x4a1bfc-0x4a4d48; the exact runs are
// swapped as partial files herc_p2a.cpp ... herc_p2h.cpp). All names are GUESSES, see herc_p.h. Almost every function is a twin of a Tank function
// (tank_p2*.cpp, tank_p3*.cpp); the Tank twin address is in each comment.
// Bounds and evidence (herc2, 2026-11-20): the range holds THREE files (the same pattern as the Tank files A/B/C, but shorter):
//  * file A' (0x4a1bfc?-0x4a2d6c): getMountPosition, initFromDefinition 0x4a1c24, sub_4a298c ("Herc::friction"), slot 59, the image-transform query,
//    processQuery case 0x495, addForce (slot 53), and its end block: the static constructor 0x4a2d50 / destructor 0x4a2d5c of the global
//    Vector<int> at 0x7208e0 (initial size 5). Data: `.dtb .dtf .sae` + "Herc::friction" (0x6c7c0c-0x6c7c26), right after the Herc vtable (0x6c7ad4).
//  * file B (0x4a2d6c-0x4a3440): a copy of the helper set (Axis clear/get, Timer helpers, getters: 0x4a2d6c-0x4a2e5c, the same set as Tank's
//    0x430bd0, not written), getEyeTransform 0x4a2e60, the eye transform for the camera 0x4a2f4c, the image-flag test 0x4a3354 and initShapeNodes
//    0x4a33c0 (cam/camera). Data 0x6c7c28-0x6c7c78: `.dtb .dtf .sae`, "orbitCamera", "focusCamera(\"orbitCamera\");", "cam", "camera", "cam", "camera".
//  * file C (0x4a3440-0x4a4d48): a second copy of the helper set (0x4a3440-0x4a3534, new function starts 0x4a3440, 0x4a3448, 0x4a3458, 0x4a3470,
//    0x4a3498, 0x4a34b3, 0x4a34dc, 0x4a34f7, 0x4a350c, 0x4a3518), the net-state update 0x4a3534, packUpdate 0x4a3920 (the list wrongly has it inside
//    0x4a3534), unpackUpdate 0x4a3c1c, writePacketControlled 0x4a464c (slot 73, inside 0x4a3c1c in the list), readPacketControlled 0x4a4730,
//    getClass 0x4a47f8 (slot 5, inside 0x4a4730 in the list), read, write, setVehicleType, processArguments, the recorded controls, and the end block
//    0x4a4c4c-0x4a4d48 (Herc::t static initialiser 0x4a4c4c, destructor 0x4a4c94, descriptor 0x4a4ca4, create 0x4a4d0c, dump 0x4a4d2c).
//    Data: the TaggedClass<Herc> object Herc::t at 0x6c7c78 (0x98 B, tag 'HERC' 0x43524548, 0x101), `.dtb .dtf .sae`, "Herc: one argment required
//    (base tag)", "%8d %s\n" (0x6c7d14-0x6c7d58), the vtable 0x6c7d5c.
// Retail facts that differ from Tank (kept as comments at the functions): getMountPosition nodes -1/-7/-8; vfunc59 uses (0, 0xc, 2) and the
// parts 2/3/0xc; Herc reaches the console through the global (`Console->`) where Tank calls getLocked(); the aim uses x and z (Tank: x and the
// turret angle).
#include "grdBlock.h"
#include "grdFile.h"
#include "herc_p.h"
#include "code/vehicleCollImg_q.h"   // VehicleCollisionImage::setup 0x46d460 (was Sub518::sub_46d460, stand-in, 2026-12-04)
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

Vector<int> hercDamageLists;   // retail 0x7208e0 (static constructor 0x4a2d50 with initial size 5, destructor 0x4a2d5c)

// 0x4a1bfc (vtable slot 71, scripting-table name getMountPosition): the mounts 0, 1, 2 are the shape nodes -7, -8, -1 (Tank: -16, -18, -15)
void Herc::getMountPosition(int mount, Point3F *out)
{
   switch (mount)
   {
   case 2:
      mount = -1;
      break;
   case 0:
      mount = -7;
      break;
   case 1:
      mount = -8;
      break;
   }
   Vehicle::getMountPosition(mount, out);
}

// 0x4a298c (GUESS 0.3; Tank twin 0x432790; the string "Herc::friction" names it): set up the physics of the vehicle from its definition:
// bounding box from the shape's sphere, movement flags, the friction from the console variable "Herc::friction" (default 2.0), the mass,
// the collision mask (none on a ghost); the vehicle enters the container of the manager
extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (GUESS 0.2: a container of the manager, by id)
void Herc::sub_4a298c()
{
   VehicleDef *d = def;
   ((VehicleCollisionImage *)&sub518)->setup(obj594, SimGame::get()->getManager(SimGame::SERVER) == manager, d->pos48, d->unk54);
   float r = obj594->getShape().fRadius;
   Point3F c = obj594->getShape().fCenter;
   boundingBox.fMin.set(-r, -r, -r);
   boundingBox.fMin += c;
   boundingBox.fMax.set(r, r, r);
   boundingBox.fMax += c;
   flag300 = 0;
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
   coefficient.friction = Console->getFloatVariable("Herc::friction", 2.0f);
   coefficient.mass = def->unk58;
   SimContainer *z = 0;
   findObject(manager, 7, z)->addObject(this);
   unkCf4 = 0;
   vCf8.set();
   unkD04.set(0, 0, 1.0f);
}

// 0x4a2b88 (vtable slot 59, GUESS 0.3; Tank twin 0x43296c): build the damage lookup of the vehicle; the entries of three parts are cleared,
// and the global list is filled once with one entry per slot
void Herc::vfunc59()
{
   buildDamageLookup(0, 0xc, 2);
   unk67c[2 - unk660] = 0;
   unk67c[3 - unk660] = 0;
   unk67c[0xc - unk660] = 0;
   unk668 = &hercDamageLists;
   if (hercDamageLists.empty())
   {
      for (int i = 0; i < unk664; i++)
      {
         int z = 0;
         hercDamageLists.push_back(z);
      }
   }
}

// 0x4a2c48 (GUESS 0.1; nothing calls it; Tank twin 0x432a58): hand out the vehicle transform, lifted by the definition's height
bool Herc::sub_4a2c48(SimImageTransformQuery *q)
{
   q->transform = xform;
   q->transform.p.z += def->pos48.z;
   return true;
}

struct Query495                          // the reply of processQuery case 0x495 (GUESS 0.2: a position at +0x50)
{
   char    pad[0x50];
   Point3F pos;
};

// 0x4a2c70 (processQuery case 0x495, GUESS 0.3): let the base answer, then hand out the position of the eye node of the shape
// instance when the vehicle is in state 3 and the nodes exist, else the query's height is kept (+0.0)
bool Herc::sub_4a2c70(SimQuery *qq)
{
   sub_46cd58(qq);
   if (unkC54 == 3 && nodeA != -1 && nodeB != -1)
   {
      obj594->animateDetail(nodeB);
      ((Query495 *)qq)->pos = obj594->xformAt(nodeA).p;
   }
   else
      ((Query495 *)qq)->pos.z = 0.0f + ((Query495 *)qq)->pos.z;
   return true;
}

// 0x4a2cf4 (SimMovement vtable slot 53, addForce; Tank twin 0x432a88): forces of kind 1 are strengthened by 2.5
bool Herc::addForce(int ftype, const Point3F &vector, bool ignoreMass)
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

// 0x4a2e60 (vtable slot 62, scripting-table name getEyeTransform; Tank twin 0x430df4): the eye transform: the aim rotation at the eye offset,
// times the node transform (the eye node, else the vehicle's own node), times the vehicle transform
void Herc::getEyeTransform(TMat3F *out)
{
   if (nodeB != -1)
      obj594->animateDetail(nodeB);
   TMat3F node;
   if (nodeA != -1)
      node = obj594->xformAt(nodeA);
   else
      node = obj594->xformAt(nodeIndex);
   TMat3F rm(*(EulerF *)&aimBlock, eyePos);
   TMat3F tmp;
   m_mul(rm, node, &tmp);
   m_mul(tmp, xform, out);
}

extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)

// 0x4a2f4c (GUESS 0.2; Tank twin 0x431064): build the eye transform for the camera: mode 1 follows the part's transform (or hands the
// camera to the orbit camera), otherwise the eye node's transform (y translation cleared) or the vehicle's own node is used; then the aim
// rotation times it times the vehicle transform, with the columns made orthonormal
void Herc::sub_4a2f4c()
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
   else if (nodeA != -1 && nodeB != -1)
   {
      obj594->animateDetail(nodeB);
      base = obj594->xformAt(nodeA);
      base.p.y = 0;
   }
   else
      base = obj594->xformAt(nodeIndex);
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}

// 0x4a3354 (GUESS 0.2; Tank twin 0x431414): the image flag at +0x224 is set while a point (the camera?) is within 1 unit (squared distance
// < 1.0) of the eye
void Herc::sub_4a3354(ShapeHdr2 *o)
{
   Point3F *p = &o->p4->pos98;
   Point3F *q = &xform2.p;
   if ((p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y) + (p->z - q->z) * (p->z - q->z) < 1.0f)
      image->flag224 = 1;
   else
      image->flag224 = 0;
}

// 0x4a33c0 (vtable slot 60, retail name Vehicle::initShapeNodes): find the camera node ("cam", else "camera") and the camera detail level
// of the vehicle's shape
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 82.4%: only the choice of registers differs from retail.
void Herc::initShapeNodes()
{
   Vehicle::initShapeNodes();
   int n;
   nodeA = n = hdr590->findNode("cam");
   if (n < 0)
      nodeA = hdr590->findNode("camera");
   int d;
   nodeB = d = hdr590->findDetail("cam");
   if (d < 0)
      nodeB = hdr590->findDetail("camera");
}

// 0x4a3534 (GUESS name updateNetState 0.4; Tank twin 0x43579c): when the step time has moved on by 1/60 s the controlled values are quantised and
// compared with the values last sent; the changed groups are collected in a mask for the net layer (0x20 aim, setMaskBits at once;
// 0x400/0x800 position code, 0x1000 heading, 0x2000 velocity, 0x8000 throttle, 0x10000 the +0x4f4 bits)
void Herc::sub_4a3534()
{
   if (lastStep - unkB6c.v >= 0.0167f)
   {
      unkB6c.v = lastStep;
      DWORD mask = 0;
      curTime = (int)(lastStep * 256.0f);
      float f1 = (tmatHeading(&xform) + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curHeading = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curVelZ = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      if (curHeading != sentHeading || curVelZ != sentVelZ)
      {
         sentHeading = curHeading;
         mask |= 0x1000;
         sentVelZ = curVelZ;
      }
      curB4 = (int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f);
      if (curB4 != sentB8c)
      {
         sentB8c = curB4;
         mask |= 0x10000;
      }
      curAim.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 30.0f + 0.5f);
      curAim.y = (int)((aimVec.z + v450.z) / (2.0f * v450.z) * 30.0f + 0.5f);
      if (curAim != sentAim)
      {
         sentAim = curAim;
         mask |= 0x20;
      }
      char moved, zoneChanged;
      pos5dc.sub_49045c(&xform.p, &moved, &zoneChanged);
      if (moved)
      {
         mask |= 0x400;
         if (zoneChanged)
            mask |= 0x800;
      }
      curVel.x = (int)((lVelocity.x + 64.0f) * 32.0f);
      curVel.y = (int)((lVelocity.y + 64.0f) * 32.0f);
      curVel.z = (int)((lVelocity.z + 64.0f) * 32.0f);
      if (curVel != sentVel)
      {
         sentVel = curVel;
         mask |= 0x2000;
      }
      curThrottle = (int)((1.0f + unkCd4) * 0.5f * 62.0f + 0.5f);
      if (curThrottle != sentThrottle)
      {
         sentThrottle = curThrottle;
         mask |= 0x8000;
      }
      mask |= 0x8000;
      setMaskBits(mask);
   }
}

// 0x4a3920 (vtable slot 25, retail name packUpdate; Tank twin 0x435b7c): the base part, the state block when bit 1 is set, then the quantised
// values the step function above collected (the groups are in the order of the mask bits it sets)
DWORD Herc::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   DWORD ret = Vehicle::packUpdate(gm, mask, stream);
   if (mask & 1)
   {
      *(AnimBlock *)blockC34 = sub_49f33c();   // H-060 (was sub_49f33c(blockC34), void with a char * parameter)
      ((StreamIO *)stream)->write(0x1c, blockC34);
      if (isFlag4())
         stream->writeInt(curHeading, 16);
   }
   if (isFlag4())
   {
      bool fa4 = false;
      if (nav->unkA4)
         fa4 = true;
      if (stream->writeFlag(fa4))
      {
         if (stream->writeFlag((mask & 0x1000) != 0))
         {
            stream->writeInt(curHeading, 16);
            stream->writeInt(curVelZ, 16);
         }
         if (stream->writeFlag((mask & 0x10000) != 0))
            stream->writeInt(curB4, 6);
      }
      if (stream->writeFlag(isFlag10()) && stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curAim.x, 5);
         stream->writeInt(curAim.y, 5);
      }
   }
   else
   {
      if (stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curAim.x, 5);
         stream->writeInt(curAim.y, 5);
      }
      if (stream->writeFlag((mask & 0x1000) != 0))
      {
         stream->writeInt(curHeading, 16);
         stream->writeInt(curVelZ, 16);
      }
      if (stream->writeFlag((mask & 0x10000) != 0))
         stream->writeInt(curB4, 6);
   }
   stream->writeFlag(contact);
   if (stream->writeFlag((mask & 0x400) != 0))
      pos5dc.sub_490564(stream, (mask & 0x801) != 0);
   if (stream->writeFlag((mask & 0x2000) != 0))
   {
      stream->writeInt(curVel.x, 12);
      stream->writeInt(curVel.y, 12);
      stream->writeInt(curVel.z, 12);
   }
   stream->writeInt(curTime, 10);
   if (stream->writeFlag((mask & 0x8000) != 0))
      stream->writeInt(curThrottle, 6);
   stream->writeInt(mode, 2);
   flags5d8.clear(2);
   flags5d8.clear(4);
   return ret;
}

// 0x4a464c (vtable slot 73, GUESS name 0.4; Tank twin 0x436804): writes the controlled-vehicle packet data: after the Vehicle part the aim
// (x and z) is quantised to 10 bits each; a flag says whether it differs from the values sent last
void Herc::writePacketControlled(BitStream *stream)
{
   Vehicle::writePacketControlled(stream);
   IntPair p;
   p.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 1022.0f + 0.5f);
   p.y = (int)((aimVec.z + v450.z) / (2.0f * v450.z) * 1022.0f + 0.5f);
   if (stream->writeFlag(!(p.x == ctl.lastAim.x && p.y == ctl.lastAim.y)))
   {
      ctl.lastAim = p;
      stream->writeInt(p.x, 10);
      stream->writeInt(p.y, 10);
   }
}

// 0x4a4730 (vtable slot 74, retail name Herc::readPacketControlled; Tank twin 0x436914): the reader of the packet above
void Herc::readPacketControlled(BitStream *stream)
{
   Vehicle::readPacketControlled(stream);
   if (stream->readFlag())
   {
      int i = stream->readInt(10);
      aimVec.x = (float)(i * (1.0L / 1022.0L) * 2.0f * v450.x - v450.x);
      i = stream->readInt(10);
      aimVec.z = (float)(i * (1.0L / 1022.0L) * 2.0f * v450.z - v450.z);
   }
}

// 0x4a47f8 (slot 5, getClass): the macro IMPLEMENT_PERSISTENT_TAGS(Herc, ...) defines it and the object Herc::t; here the object is in the last
// part (the block 0x4a4a58-t below)
Persistent::AbstractTaggedClass *Herc::getClass()
{
   return &Herc::t;
}

// 0x4a4800 (vtable slot 0, retail name Herc::read; Tank twin 0x4369f0): the Vehicle data goes through an LZH stream, then one byte (a version)
// and the mass
Persistent::Base::Error Herc::read(StreamIO &sio, int version, int user)
{
   LZHRStream lzh(sio);
   Persistent::Base::Error err = Vehicle::read(lzh, version, user);
   if (err)
      return err;
   unsigned char v;
   ((StreamIO *)&lzh)->read(1, &v);
   switch (v)   // an empty switch on the version byte: retail has `dec al` here (an `if` gives `cmp al,1`)
   {
   case 1:
      break;
   }
   lzh.detach();
   recalcMass();
   return sio.getStatus() == 0 ? Ok : ReadError;
}

// 0x4a4894 (vtable slot 1, retail name Herc::write; Tank twin 0x436a84)
Persistent::Base::Error Herc::write(StreamIO &sio, int version, int user)
{
   LZHWStream lzh(sio);
   Persistent::Base::Error err = Vehicle::write(lzh, version, user);
   if (err)
      return err;
   char v = 1;
   ((StreamIO *)&lzh)->write(1, &v);
   lzh.detach();
   return sio.getStatus() == 0 ? Ok : WriteError;
}

// the manager's resource manager (the same inline helper as in SaveGame.cpp: retail shows a copy of the manager pointer in a register)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x4a4920 (vtable slot 64, retail name Herc::setVehicleType; Tank twin 0x436b10): picks the vehicle definition, loads its shape and builds the
// shape instance
void Herc::setVehicleType(int id)
{
   vehicleId = id;
   def = findDef(id);
   ResourceManager *rm = getResourceManager(manager);
   hdr590 = rm->load(def->shapeName, true);
   obj594 = new ESShapeInstance(hdr590, *rm);   // W-008: the cast to Resource<TS::Shape> const & is gone (hdr590 retyped)
   if (image)
      image->unk234 = obj594;
   flag20a = true;
   weapons->sub_4964f4(&def->numBytes);
   obj234.addProfile(0, (DamageShapeOwner *)obj594);
   obj234.sub_463b08(SimGame::get()->getManager(SimGame::SERVER) == manager, flags5d8.test(1), def->list138, def->list148);
   sub_477cc0();
   initialize();
}

// 0x4a4a58-t the registration object of the class: Persistent::TaggedClass<Herc> at retail 0x6c7c78 (tag 'HERC', 0x101); its static initialiser
// and destructor, the type descriptor and the template functions create, dump and initFields are the end block 0x4a4c4c-0x4a4d48
Persistent::TaggedClass<Herc> Herc::t(FOURCC('H','E','R','C'), 0x101);

// 0x4a4a58 (retail name Herc::processArguments; Tank twin 0x436c48): one argument, the base tag (the vehicle id)
bool Herc::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      Console->printf("Herc: one argment required (base tag)");
      return false;
   }
   VehicleDef *d = findDef(atoi(argv[0]));
   WeaponList wl;
   wl.count = d->numBytes;
   unsigned char *dst = wl.ids;
   unsigned char *src = d->bytes;
   int i;
   for (i = 0; i < wl.count; i++, dst++, src++)
      *dst = *src;
   weapons->setSelection(&wl);
   short *sdst;
   short *ssrc;
   for (i = 0, sdst = slotCopy, ssrc = d->slots; i < d->numSlots; i++, sdst++, ssrc++)
      *sdst = *ssrc;
   setVehicleType(atoi(argv[0]));
   return true;
}

// 0x4a4b14 (vtable slot 75, retail name Herc::writeRecordedControls; Tank twin 0x436d04): the heading, the angular velocity, +0x4f4 and the
// two aim values
void Herc::writeRecordedControls()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char one = 1;
      s->write(1, &one);
      float heading = tmatHeading(&xform);
      s->write(4, &heading);
      float a = aVelocity.z;
      s->write(4, &a);
      float b = unk4f4;
      s->write(4, &b);
      float c = aimVec.x;
      s->write(4, &c);
      float d = aimVec.z;
      s->write(4, &d);
   }
}

// 0x4a4bd4 (vtable slot 76, retail name Herc::readRecordedControls; Tank twin 0x436dc4): reads the five floats back and marks the controls as read
void Herc::readRecordedControls(StreamIO *s)
{
   s->read(&rec3c);
   s->read(&rec40);
   s->read(&rec60);
   s->read(&rec64);
   s->read(&rec68);
   flagBf1 = true;
}
