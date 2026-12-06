// Reconstruction (partial file w2 of projectile, Starsiege-only): retail 1.000 0x44c720.
// 2026-12-06 (190th): restored from recon history (9d66598^:program/code/projectile_w2.cpp). The 183rd spelling round wrote hitTarget 0x44c5e4 over
// this draft in projectile_w2.cpp; tables/functional.csv kept its row with a file that no longer held the function (found by draft_classes.py --functional).
#include <simBase.h>
#include <simGame.h>
#include <m_point.h>
#include <m_dot.h>
#include "vehicle_p.h"
#include "playerPacketStream_p.h"

// SimExplosionCloud::detailScale (retail 0x716108; Tribes simExplosion.h declares it static)
extern float explosionDetailScale;

// 0x44c720 (guess 0.3; ESBeam::sub_492cf8 and Projectile::spawnExplosion call it as a free function): is an explosion at pos worth
// making for the player? true when no controlled vehicle; false when the vehicle is the object (id arg) and detail is low;
// else compares the squared distance to the vehicle with a detail-scaled limit squared.
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 88.8%: only the choice of registers differs from retail.
bool sub_44c720(SimManager *mgr, const Point3F *pos, int arg)
{
   Point3F d;
   PlayerPacketStreamClient *client = (PlayerPacketStreamClient *)mgr->findObject(0x27c);
   Vehicle *v = (Vehicle *)client->controlObject;
   if (!v || !v->controlled)
      return true;
   float *scale = &explosionDetailScale;
   if (arg == v->getId() && *scale < 0.75f)
      return false;
   v->getEyePosition();
   const Point3F &vp = v->getTransform().p;
   d.x = pos->x - vp.x;
   d.y = pos->y - vp.y;
   d.z = pos->z - vp.z;
   Point3F e = d;
   if (m_dot(d, d) < 0.0f)
      return false;
   float lim = *scale * 800.0f + (1.0f - *scale) * 200.0f;
   return m_dot(e, e) < lim * lim;
}
