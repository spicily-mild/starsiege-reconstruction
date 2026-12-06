// Reconstruction (Weapon_w14.cpp, weaponw14 run 2026-12-05; Starsiege-only; retail 1.000 0x499204-0x499ff4). Names are GUESSES.
#include "Weapon_w14_p.h"

bool weaponBallisticAim(Weapon *w, Vehicle *v, Obj604 *target, Point3F *out)   // 0x499b0c
{
   Point3F dir;
   const Point3F *pv = &v->getTransform().p;
   const Point3F *pt = &target->getTransform().p;
   float g;
   SimTerrain *terr = (SimTerrain *)w->getManager()->findObject(8);
   g = terr->getContainerProperties().gravity.z;
   float dz = pt->z - pv->z;
   float d2 = (pt->x - pv->x) * (pt->x - pv->x) + (pt->y - pv->y) * (pt->y - pv->y);
   float v2 = w->projSpeed * w->projSpeed;
   float disc = (dz * g + v2) * (dz * g + v2) - ((dz * dz / d2 + 1.0f) * g * g * d2);
   if (disc < 0.0f)
      return false;
   float s = 1.0f;
   float t = (sqrt(disc) * s + (dz * g + v2)) / ((dz * dz / d2 + 1.0f) * 2.0f);
   if (t < 0.0f)
   {
      dir = *pt - *pv;
      dir.normalize();
   }
   else
   {
      float vz = sqrt(v2 - t);
      t = sqrt(t);
      float r = sqrt(d2) / t;
      float a = 0.5f * g * r * r + r * vz - dz;
      float b = 0.5f * g * r * r - r * vz - dz;
      if (abs((int)b) < abs((int)a))
         vz = -1.0f * vz;
      Point3F h = *pt - *pv;
      h.z = 0.0f;
      h.normalize();
      Point3F up(0.0f, 0.0f, 1.0f);
      dir = h * t + up * vz;
      dir.normalize();
   }
   *out = dir;
   out->x = 1000.0f * out->x;
   out->y = 1000.0f * out->y;
   out->z = 1000.0f * out->z;
   out->x = pv->x + out->x;
   out->y = pv->y + out->y;
   out->z = pv->z + out->z;
   return true;
}

// 0x499204 (GUESS name aimPoint 0.3): the point to aim at so that a shot of speed projSpeed hits a target that moves (the first positive root of the
// intercept quadratic a t^2 + b t + c = 0 over the relative position and velocity; `time` is a lead time added to the target's motion).
bool Weapon::sub_499204(Vehicle *v, Obj604 *target, Point3F *out, float time, int part)
{
   if (target == 0)
      return false;
   BitSet32 vflags = v->getType();
   if ((vflags & 0x200) && v->def->smooth)
      return weaponBallisticAim(this, v, target, out);
   if (effects)
      effects->update();
   Point3F rel;
   Point3F vel;
   BitSet32 tflags = target->getType();
   if ((tflags & 0x200))
   {
      Point3F mp;
      ((Vehicle *)target)->getMountPosition(part, &mp);
      m_mul(mp, target->getTransform(), &rel);
      vel = target->getLinearVelocity();
   }
   else
   {
      AimQuery495 q;
      if (!target->processQuery(&q))
         return false;
      m_mul(q.pointAt50, q.tmat, &rel);
      vel = q.point;
   }
   float speed = vel.lenf();
   float scale = 1.0f;
   if (speed < 10.0f)
      scale = 0.1L * speed;
   float proj = projSpeed < 1e8f ? projSpeed : 1e8f;
   rel -= v->getTransform().p;
   Point3F svel;
   if (projData->flag90)
      svel.set(0.0f, 0.0f, 0.0f);
   else
   {
      svel = v->getLinearVelocity();
      vel -= svel;
   }
   if (effects)
   {
      float l = rel.lenf();
      if (l > 300.0f)
         l = 300.0f;
      float ef = scale * (rel.lenf() * 5.0f * 0.01f);
      rel.x = effects->jitter[1] * ef + rel.x;
      rel.y = effects->jitter[2] * ef + rel.y;
      rel.z = effects->jitter[3] * ef + rel.z;
   }
   float a = m_dot(vel, vel) - proj * proj;
   float b;
   float c;
   if (time * time < 1e-12f)
   {
      b = m_dot(rel, vel) * 2.0f;
      c = m_dot(rel, rel);
   }
   else if (svel == Point3F(0.0f, 0.0f, 0.0f))
   {
      b = (m_dot(rel, vel) + m_dot(vel, vel) * time) * 2.0f;
      c = (m_dot(rel, rel) + m_dot(vel, vel) * (time * time)) + m_dot(rel, vel) * (2.0f * time);
   }
   else
   {
      b = ((m_dot(vel, vel) - m_dot(vel, svel)) * time + m_dot(rel, vel)) * 2.0f;
      float c1 = (m_dot(vel, vel) - m_dot(vel, svel) * 2.0f + m_dot(svel, svel)) * (time * time) + m_dot(rel, rel);
      c = (m_dot(rel, vel) - m_dot(rel, svel)) * (2.0f * time) + c1;
   }
   float disc = b * b - 4.0f * a * c;
   if (disc < 0.0f || a == 0.0f)
      return false;
   float root = m_sqrt(disc);
   float inv = 0.5f / a;
   float tt = 1e20f;
   float t1 = (-b + root) * inv;
   if (t1 >= 0.0f)
      tt = t1;
   float t2 = (-b - root) * inv;
   if (t2 >= 0.0f && t2 < tt)
      tt = t2;
   if (tt > 1e10f)
      return false;
   if (effects)
      tt = effects->jitter[0] + tt;
   *out = vel;
   *out *= tt;
   out->x = rel.x + out->x;
   out->y = rel.y + out->y;
   out->z = rel.z + out->z;
   out->x = v->getTransform().p.x + out->x;
   out->y = v->getTransform().p.y + out->y;
   out->z = v->getTransform().p.z + out->z;
   if (flag190)
   {
      Point2F wp(v->getTransform().p.x, v->getTransform().p.y);
      Point2F op(out->x, out->y);
      wp -= op;
      float dd = wp.x * wp.x + wp.y * wp.y;
      float f = m_sqrt(dd) / projSpeed;
      SimTerrain *terr = (SimTerrain *)getManager()->findObject(8);
      float g = terr->getContainerProperties().gravity.z;
      out->z = -0.5f * g * f * f + out->z;
   }
   return true;
}
