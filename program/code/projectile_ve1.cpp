// Reconstruction (draft ve1 of projectile, Starsiege-only): retail 1.000 0x448e5c, Projectile virtual slot 55 (161st bf_proj_a).
// Names are GUESSES (0.2): the first-start setup of a projectile (called by onAdd 0x44cc60): start time, initial velocity, facing,
// collision image, the arming and a client-side light.
#include "code/projectile_ve.h"
#include <m_point.h>
#include <m_dot.h>
extern bool projDetail;     // retail 0x6c785c (GUESS), as projectile_ue2.cpp


static inline bool isTiny(float f) { return f * f < 1e-12f; }

void Projectile::vfunc55()
{
   float now = manager->getCurrentTime();
   f3ec = now;
   Point3F bmin;
   Point3F bmax;
   Point3F vel;
   Point3F dir;
   TMat3F &xf = const_cast<TMat3F &>(getTransform());   // transform is private in SimMovement here (retail: direct member access)
   if (b47f)
      vel = lVelocity;
   else
   {
      vel.x = xf.m[1][0];
      vel.y = xf.m[1][1];
      vel.z = xf.m[1][2];
      float speed = data->f60;
      vel.x = speed * vel.x;
      vel.y = speed * vel.y;
      vel.z = speed * vel.z;
      if (b47c)
         vel += aim;
      setLinearVelocity(vel);
   }
   if (data->b7b)
   {
      xf.RMat3F::identity();
      setPosition(xf, true);
   }
   else
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         dir = vel;
         float len = vel.len();
         if (len > 0.001f)
         {
            float inv = 1.0f / len;
            dir.x = inv * dir.x;
            dir.y = inv * dir.y;
            dir.z = inv * dir.z;
         }
      }
      else
      {
         getTransform().getRow(1, &dir);
      }
      float d = m_dot(dir, dir);
      if (isTiny(d))
         dir.y = 1.0f;
      rimg.faceDirection(dir);
      rimg.transform.p = xf.p;
      rimg.transform.flags |= 2;
      setPosition(rimg.transform, true);
   }
   float radius;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      f3b8 = now;
      f3bc = now + data->f74;
      if (b428)
         f3bc = 200.0f + f3bc;
      radius = 1.0f;
   }
   else
      radius = 0.15 * data->f64;
   SimCollisionSphereImage *img = new SimCollisionSphereImage;
   i204 = (int) img;
   img->radius = 1.0f;
   Point3F *c = &img->center;
   c->x = 0.0f;
   c->y = 0.0f;
   c->z = 0.0f;
   Point3F *pmin = &boundingBox.fMin;
   bmin.x = -radius;
   bmin.y = -radius;
   bmin.z = -radius;
   *pmin = bmin;
   Point3F *pmax = &boundingBox.fMax;
   bmax.x = radius;
   bmax.y = radius;
   bmax.z = radius;
   *pmax = bmax;
   b3a9 = true;
   if (data->b79 && !data->b7a)
      forceMask |= 1;
   if (data->b136)
      f418 = probeTerrain(&p41c);
   if (data->b129)
      addTime(now);
   else
   {
      b408 = true;
      arm();
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && data->f80 > 0.0f && projDetail)
   {
      light.setType((TS::Light::LightType) 2);
      light.setIntensity(*(ColorF *) data->color);
      light.setRange(data->f80);
   }
}
