// Reconstruction (new part rg1 of weaponArray.cpp, wf_weapon_b 2026-12-03). Retail 1.000 0x498c40: the direct (flag90) shot of a Weapon (called by Weapon::fireProjectile
// 0x498b54 and Weapon::fire 0x498914). Makes an ESBeam (ctor 0x4913a8) from the mount: the beam direction (the muzzle's +y axis, or the normalised vector to the
// target point), the mount's inverse fixed transform applied to the muzzle position, and adds it to the manager. Names GUESSES 0.2.
// Stack arguments of a __fastcall are pushed left to right: charge is [ebp+8] (stored at ESBeam +0x50c), arg5 [ebp+0xc] (the ctor's last argument).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#define ESBEAM_CTOR_PART
#include "esBeamRenderImage_p.h"
#include "weaponArray_p.h"

void weaponFireDirect(Weapon *w, TMat3F *tm, Point3F *pos, int arg5, float charge)   // 0x498c40 (GUESS 0.2)
{
   Point3F dir;
   TMat3F *f = &w->mount->fixed;
   Point3F pac = *(Point3F *)&f->m[2][0];
   Point3F origin;
   if (pos)
   {
      dir = *pos;
      dir -= tm->p;
      dir.normalize();
   }
   else
      dir.x = tm->m[1][0]; dir.y = tm->m[1][1]; dir.z = tm->m[1][2];
   TMat3F inv = w->mount->fixed;
   inv.inverse();
   m_mul(tm->p, inv, &origin);
   ESBeam *beam = new ESBeam(w->data->projectileId, w->ownerId, &origin, &dir, &pac, (SimObject *)arg5);
   float c = charge;
   beam->f50c = c;
   SimManager *mg = w->getManager(); mg->addObject(beam);
}
