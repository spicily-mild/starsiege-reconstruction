// Reconstruction (Starsiege-only, draft: first functions of the 1999 Projectile file, retail 1.000 0x4486cc-0x44f340).
// File bounds (evidence): see recon/notes/reports/proj_2026-11-24.md. All names are GUESSES (confidence 0.2-0.4), see projectile_p.h.
#include "projectile_p.h"

// the compare in arm() is an inline function in the 1999 source (retail keeps the bool in edx; a plain local gives eax)
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x4487dc: the definition with this id (the global list, ids compared at +0); 0 when absent
ProjDef *Projectile::findDef(int id)
{
   for (int i = 0; i < projDefs.size(); ++i)
      if (id == projDefs[i]->id)
         return projDefs[i];
   return 0;
}

// 0x449710 (vtable slot 58, guess): thrust along the forward axis while the speed along it is within data->f64
bool Projectile::accelerate(int a, int b, float dt)
{
   const TMat3F &t = getTransform();
   const Point3F &v = getLinearVelocity();
   Point3F d;
   d.x = t.m[1][0];
   d.y = t.m[1][1];
   d.z = t.m[1][2];
   if (m_dot(d, v) > data->f64)
   {
      b3d5 = true;
      return false;
   }
   float acc = data->f5c * dt;
   float k = 0.5f * acc;
   d.x = k * d.x;
   d.y = k * d.y;
   d.z = k * d.z;
   Point3F *th = &p3ac;
   th->x = d.x + th->x;
   th->y = d.y + th->y;
   th->z = d.z + th->z;
   d.x = v.x + d.x;
   d.y = v.y + d.y;
   d.z = v.z + d.z;
   setLinearVelocity(d);
   return true;
}

// 0x44a5d0
void Projectile::startFade()
{
   const TMat3F *t = &getTransform();
   if (data->b138)
   {
      float a = 0.5f;
      float b = t->p.z - f418;
      float *pf = &a;
      if (a <= b)
         pf = &b;
      f410 = *pf;
   }
   else
      f410 = t->p.z;
   b40c = true;
}

// 0x44bc0c: detonates at the current position (the y axis row of the transform and the position) unless already done
void Projectile::detonate(int arg)
{
   if (!b484)
   {
      const TMat3F &t = getTransform();
      Point3F dir;
      dir.x = t.m[1][0];
      dir.y = t.m[1][1];
      dir.z = t.m[1][2];
      void *p = (char *)data + 0x44;
      explode(&dir, (Point3F *)&getTransform().p, p, 0, arg);
   }
}

// 0x44ee04 (guess; a member that does not use this): the part of a that is not along b, squared, over |a|^2; *forward = a.b > 0
float Projectile::perpRatio(Point3F &a, Point3F &b, bool *forward)
{
   float d = m_dot(a, b);
   *forward = d > 0.0f;
   float k = d;
   Point3F e;
   e.x = b.x * k;
   e.y = b.y * k;
   e.z = b.z * k;
   Point3F f = e;
   Point3F r;
   r.x = a.x - f.x;
   r.y = a.y - f.y;
   r.z = a.z - f.z;
   Point3F g1 = r;
   Point3F g = g1;
   float rr = m_dot(g, g);
   return rr / m_dot(a, a);
}
