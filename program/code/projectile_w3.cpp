#include "code/projectile_w.h"

float Projectile::scoreTarget(ProjScoreArg *a, int unused)
{
   Vehicle *o = a->obj;
   BitSet32 t = o->getType();
   if (!(t & 0x200))
      return 0.0f;
   bool self = o->getId() == shooterId;
   const Point3F &mp = getTransform().p;
   Point3F d1;
   d1.x = mp.x - a->pos.x;
   d1.y = mp.y - a->pos.y;
   d1.z = mp.z - a->pos.z;
   Point3F p = d1;
   const Point3F &mv = getLinearVelocity();
   const Point3F &ov = o->getLinearVelocity();
   Point3F d2;
   d2.x = mv.x - ov.x;
   d2.y = mv.y - ov.y;
   d2.z = mv.z - ov.z;
   Point3F rv = d2;
   float len = p.len();
   Point3F n = p;
   if (len > 0.1f)
   {
      float inv = 1.0f / len;
      n.x *= inv;
      n.y *= inv;
      n.z *= inv;
   }
   float c;
   if (self)
      c = 1.0f;
   else
   {
      c = -m_dot(n, rv);
      if (c < -1.0f)
         c = -1.0f;
      else if (c > 1.0f)
         c = 1.0f;
   }
   float e;
   if (self)
      e = 1.0f;
   else
   {
      float lim = a->f1c * a->f1c;
      bool fw;
      float r = perpRatio(p, a->v10, &fw);
      if (fw)
      {
         if (r < lim)
            e = 1.0f;
         else
            e = 1.0f - (r - lim) / (1.0f - lim);
      }
      else
         e = r - 1.0f;
   }
   float d = (1000.0f - len) * 0.001L;
   return (c + e + d) * 0.33f;
}
