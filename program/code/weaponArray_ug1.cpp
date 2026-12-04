// Reconstruction (new part ug1 of weaponArray.cpp, wg_weapon_b 2026-12-03). Retail 1.000 0x498f78: the homing (flag != direct) shot of a Weapon, the sibling of
// weaponFireDirect 0x498c40 (both called by Weapon::fireProjectile 0x498b54 and Weapon::fire 0x498914). Builds a Projectile (operator new 0x488, ctor 0x448810) from the
// mount data id, the target transform and the owner id; with a target point and the data flag +0xd6 the velocity is the normalised vector to the point scaled by
// the Weapon's projSpeed (+0x18c), else the zero velocity when the weapon's direction is not forward. Names GUESSES 0.2.
// The Projectile ctor is declared in weaponArray_ug_proj.h, a private copy of projectile_p.h with that one declaration (HEADER REQUEST in the report).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "code/weaponArray_ug_proj.h"
#include "weaponArray_p.h"

// The target object (retail reads +0x48 flags, +0x194 a Point3F, +0x204 an object whose +0x110 is a flag; GUESSES 0.2, no class known).
struct HomingTargetObj { char pad00[0x110]; bool b110; };
struct HomingTarget
{
   char pad00[0x48];
   BitSet32 flags;                     // +0x48
   char pad4c[0x194 - 0x4c];
   Point3F vel;                        // +0x194
   char pad1a0[0x204 - 0x1a0];
   HomingTargetObj *obj;               // +0x204
};

void weaponFireHoming(Weapon *w, TMat3F *tm, int target, Point3F *pos, int arg5, float charge, int arg4)   // 0x498f78 (GUESS 0.2)
{

   Point3F *tv = (Point3F *)(target + 0x194);   // HomingTarget::vel
   Projectile *proj;
   if (pos && w->data->converge && !w->flag65)
   {
      Point3F v1 = *pos;
      v1 -= tm->p;
      float len = v1.len();
      float inv = 1.0f / len;
      v1.x *= inv; v1.y *= inv; v1.z *= inv;
      float spd = w->projSpeed;
      v1.x *= spd; v1.y *= spd; v1.z *= spd;
      if (m_dot(v1, *tv) >= 0.0f)
      {
         v1 += *tv;
      }
      proj = new Projectile(w->data->projectileId, tm, tv, w->ownerId);
      if ((((HomingTarget *)target)->flags.test(0x200)) && ((HomingTarget *)target)->obj->b110)
         proj->setImpact(target);
      proj->setVelocity(&v1);
   }
   else
   {
      Point3F v2(tm->m[1][0], tm->m[1][1], tm->m[1][2]);
      if (m_dot(v2, *tv) >= 0.0f)
         proj = new Projectile(w->data->projectileId, tm, tv, w->ownerId);
      else
      {
         Point3F zero(0, 0, 0);
         proj = new Projectile(w->data->projectileId, tm, &zero, w->ownerId);
      }
      if ((((HomingTarget *)target)->flags.test(0x200)) && ((HomingTarget *)target)->obj->b110)
         proj->setImpact(target);
   }
   if (!w->data->useAmmo)
      proj->f3d8 = charge;
   if (arg5)
      proj->kill(arg5, arg4);
   SimManager *mg = w->getManager(); mg->addObject(proj);
}
