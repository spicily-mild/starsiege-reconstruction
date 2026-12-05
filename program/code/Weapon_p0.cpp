// Reconstruction (partial file p0 of the 1999 Weapon/WeaponArray file, retail 1.000 0x4943d0-0x495326; Starsiege-only; names are GUESSES,
// see Weapon.h and the work file Weapon_p1.cpp for the file bounds): WeaponMount setShape, update, aim, getBaseRotation, getLocalTransform,
// getTransform, the WeaponMount constructor, setWeapon, getWeaponId, setInfo, and WeaponArray::canFire.
// Data: the file's first literals ".sae" (simAction.h default argument, C38), "", "coll0", "head0": retail 0x6c7732-0x6c7744 (the run
// ends on a dword: "Can't mount ..." of applyList, Weapon_p1b.cpp, starts the next one). 2026-12-04: canFire became exact with the
// early size test and Weapon.h's isReady written as `ready && time >= nextFireTime` (recon/program/tools_canfire/grid.py).
#include "Weapon.h"
// #include "esDamage.h"   // 2026-12-04: vehicle_p.h declares the Damage/ESDamage view; both together do not compile, nothing here needs esDamage.h
#include "vehicle_p.h"             // Vehicle (W-060: was the stub in Weapon.h)
#include "vehicleRenderImage_p.h"   // VehicleRenderImage::clearSkinned (was notifyVehicle, 2026-12-04)
#include <string.h>
#include <stdlib.h>

// was extern void detachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child);   // 0x4bc924 (GUESS 0.2)   // (stand-in, 2026-12-04; real name above)
// was extern void attachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child, const TMat3F &tm);   // 0x4bc858 (GUESS 0.2)   // (stand-in, 2026-12-04; real name above)

// was extern void animateDetail0(TSShapeInstance *s);   // 0x61e5b8 (TS::ShapeInstance::animateDetail)   // (stand-in, 2026-12-04; real name above)
extern WeaponData *findWeaponData(int id);        // 0x49839c (below)
// 0x462f20 is Damage::addProfile (esDamage.h; was the stand-in free function hudSetShape(void *hud, int slot, TSShapeInstance *s), 151st)
extern void hudAdd(void *hud, WeaponHudItem *item);                   // 0x463460 (GUESS 0.2)
extern void hudRemove(void *hud, int slot);                           // 0x463164 (GUESS 0.2)
extern void flushWeaponEffects();
// was extern void notifyVehicle(void *unk598);                              // 0x482b60 (GUESS 0.1)   // (stand-in, 2026-12-04; real name above)

// 0x4943d0
void WeaponMount::setShape(TSShapeInstance *s)
{
   node = s->getShape().findNode(name);
   shapeInst = s;
}

// 0x4943ec
void WeaponMount::update()
{
   if (node != -1 && weapon)
      weapon->update();
}

// 0x494408: points the mount: copies the vehicle transform, clamps the two angles to the hard point's ranges and rotates aimMat
// by them in the order the hard point's type gives; the result goes to the weapon's shape instance, and the weapon is ready only
// when no angle was clamped or the caller forces it.
void WeaponMount::aim(float *angles, TMat3F *base, char force)
{
   if (node != -1 && weapon)
   {
      fixed = *base;
      bool inRange = true;
      aimMat.identity();
      if (!weapon->flag65)
      {
         float a = angles[0];
         if (a > info->maxAngleA)
         {
            a = info->maxAngleA;
            inRange = false;
         }
         else if (a < info->minAngleA)
         {
            a = info->minAngleA;
            inRange = false;
         }
         float b = angles[2];
         if (b > info->maxAngleB)
         {
            b = info->maxAngleB;
            inRange = false;
         }
         else if (b < info->minAngleB)
         {
            b = info->minAngleB;
            inRange = false;
         }
         switch (info->type)
         {
            case 0:
            case 4:
               aimMat.postRotateX(a);
               aimMat.postRotateZ(b);
               break;
            case 1:
               aimMat.postRotateX(-a);
               aimMat.postRotateZ(-b);
               break;
            case 2:
               aimMat.postRotateZ(-a);
               aimMat.postRotateX(b);
               break;
            case 3:
               aimMat.postRotateZ(a);
               aimMat.postRotateX(-b);
               break;
         }
      }
      if (!weapon->noShape)
      {
         TMat3F m = aimMat;
         weapon->shapeInst->offset = m;
      }
      bool r = inRange || force;
      weapon->ready = r;
      dirty = true;
      weapon->update();
   }
}

// 0x494dd0: the base rotation of the mount by its type (1: turned round, 2 and 3: a quarter turn to either side)
EulerF WeaponMount::getBaseRotation()
{
   switch (info->type)
   {
      case 1:
         return EulerF(0, M_PI, 0);
      case 2:
         return EulerF(0, -M_PI_2, 0);
      case 3:
         return EulerF(0, M_PI_2, 0);
   }
   return EulerF(0, 0, 0);
}

// 0x494e34
TMat3F WeaponMount::getLocalTransform()
{
   TMat3F m(getBaseRotation(), Point3F(0, 0, 0));
   m.postTranslate(info->position);
   return m;
}


// 0x494ee0: the world transform of the mount: the local transform times the vehicle node, the root delta, the fixed
// transform and the aimed rotation.
TMat3F *WeaponMount::getTransform()
{
   if (dirty)
   {
      dirty = false;
      TMat3F local(getBaseRotation(), Point3F(0, 0, 0));
      local.postTranslate(info->position);
      shapeInst->animateDetail(0);
      TMat3F t1, t2, t3;
      TMat3F nodeT = shapeInst->getTransform(node);
      m_mul(local, nodeT, &t1);
      m_mul(t1, shapeInst->fRootDeltaTransform, &t2);
      m_mul(t2, fixed, &t3);
      m_mul(aimMat, t3, &world);
      world.flags = 3;
   }
   return &world;
}

// 0x495058
WeaponMount::WeaponMount()
{
   info = 0;
   strcpy(name, "");
   dirty = true;
   weapon = 0;
   shapeInst = 0;
   fixed.identity();
   aimMat.identity();
   world.identity();
}

// 0x495174: puts a weapon on the mount (null: removes the one on it); the old weapon is returned in *old. A weapon whose level
// is higher than the hard point's is refused.
bool WeaponMount::setWeapon(Weapon *w, Weapon **old)
{
   if (w != 0 && w->data->size > info->level)
      return false;
   if (weapon)
   {
      if (shapeInst && !weapon->noShape)
         ((ESShapeInstance *)shapeInst)->RemovePluginObject(name, (ESShapeInstance *)weapon->shapeInst);   // was detachMountedShape(shapeInst, this, child) (stand-in, 2026-12-04): ESShapeInstance::RemovePluginObject 0x4bc924
      weapon->setMount(0);
   }
   *old = weapon;
   weapon = w;
   if (weapon)
      weapon->setMount(this);
   Weapon *cur = weapon;
   if (cur && !cur->noShape)
   {
      TSShapeInstance *si = shapeInst;
      if (si)
      {
         ((ESShapeInstance *)si)->AddPluginObject(name, (ESShapeInstance *)cur->shapeInst, getLocalTransform());   // was attachMountedShape(si, this, child, tm) (stand-in, 2026-12-04): ESShapeInstance::AddPluginObject 0x4bc858
      }
      image.shapeInst = weapon->shapeInst;
      image.collisionDetail = image.shapeInst->getShape().findDetail("coll0");
   }
   else
   {
      image.shapeInst = 0;
      image.collisionDetail = -1;
   }
   return true;
}

// 0x49526c
unsigned char WeaponMount::getWeaponId()
{
   if (weapon)
      return weapon->typeId;
   return 0;
}

// 0x495280: sets the hard point and the node name (a hard point without a name is the "head0" node)
void WeaponMount::setInfo(MountInfo *i)
{
   info = i;
   if (strlen(info->name) != 0)
      strcpy(name, info->name);
   else
      strcpy(name, "head0");
}


// 0x4952d4
bool WeaponArray::canFire(int i)
{
   // the size test returns at once (retail: cmp edx,[eax+0x60] / jl / xor eax,eax / ret), not through the getWeapon inline (2026-12-04)
   if (i >= mounts.size())
      return false;
   Weapon *w = mounts[i].weapon;
   return w && w->isReady();
}

