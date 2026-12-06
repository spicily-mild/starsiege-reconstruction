// Reconstruction (part 2 of projectile_w15, Starsiege-only): retail 1.000 0x449b70 (2232 B), Projectile::move (vtable slot 59; name GUESS 0.3):
// the guidance step of a (homing) shot. It turns the shot's orientation towards a target direction with a bounded turn rate, keeps the
// nose (row 1 of the transform) along the velocity and feeds the difference back as velocity and as accumulated thrust (p3ac).
// Names of locals and of the members it touches are GUESSES. Constants (retail 0x44a3fc-0x44a424): 0.5, 0.01, 0, 1e-12, 2, 0.1, -6, -1, 1, 6, 0.9.
#include "projectile_w15_p.h"
#include <m_euler.h>

static inline bool nearZero(float a, float b)   // 0x449cec: (a - b)^2 < 1e-12 (inline; the parameter and the difference are frame temporaries)
{
   float d = a - b;
   return d * d < 1.0e-12f;
}

void Projectile::move(float dt)
{
   const TMat3F *tm = &getTransform();
   Point3F *vel = &lVelocity;
   Point3F a, b, c;
   a.x = tm->m[0][0]; a.y = tm->m[0][1]; a.z = tm->m[0][2];
   b.x = tm->m[1][0]; b.y = tm->m[1][1]; b.z = tm->m[1][2];
   c.x = tm->m[2][0]; c.y = tm->m[2][1]; c.z = tm->m[2][2];
   float speed = vel->len();
   Point3F dv;
   if (b47d)
   {
      dv = p464;
      dv -= tm->p;
      Point3F v = *vel;
      if (speed < data->f64)
      {
         float k = (0.5f * data->f5c + speed) / (0.01f + speed);
         v.x *= k;
         v.y *= k;
         v.z *= k;
      }
      float d = m_dot(v, v) - m_dot(p470, v);
      if (!nearZero(d, 0.0f))
      {
         d = m_dot(dv, v) / d;
         if (d > 0.0f)
         {
            dv.x += d * p470.x;
            dv.y += d * p470.y;
            dv.z += d * p470.z;
         }
      }
   }
   else
      dv = *vel;
   if (b40c && !b414)
   {
      if (!data->b138)
         dv.z = f410;
      else
      {
         Point3F nrm = p41c;
         float k = m_dot(p41c, dv);
         nrm.x *= k;
         nrm.y *= k;
         nrm.z *= k;
         dv -= nrm;
         float h = (f418 + f410) - tm->p.z;
         dv.z += 0.5f * h * dv.lenf();
         if (-(2.0f * f410) > h)
         {
            if (data->b137)
            {
               b40b = false;
               b3d5 = false;
               armFuse();
            }
         }
      }
   }
   float s0 = m_dot(a, dv);
   float s1 = (float)fabs(m_dot(b, dv));
   float s2 = m_dot(c, dv);
   float yaw, pitch;
   if (s1 > 0.1f)
   {
      yaw = -6.0f * s0 / s1;
      if (yaw < -1.0f)
         yaw = -1.0f;
      if (yaw > 1.0f)
         yaw = 1.0f;
      pitch = 6.0f * s2 / s1;
      if (pitch < -1.0f)
         pitch = -1.0f;
      if (pitch > 1.0f)
         pitch = 1.0f;
   }
   else
   {
      yaw = 0.0f;
      pitch = 0.0f;
   }
   float rate = b3d4 ? data->f110 : data->f10c;
   yaw = rate * dt * yaw;
   pitch = rate * dt * pitch;
   RMat3F turn;
   EulerF(pitch, 0.0f, yaw).makeMatrix(&turn);
   TMat3F out;
   m_mul(turn, *tm, &out);
   if (data->b114)
   {
      Point3F &n = p41c;
      b = *(Point3F *)out.m[1];
      if (fabs(m_dot(b, n)) < 0.9f)
      {
         if (m_dot(b, dv) < 0.0f)
         {
            m_cross(b, n, &a);
            a *= 1.0f / a.len();
            m_cross(n, a, &b);
            *(Point3F *)out.m[0] = a;
            *(Point3F *)out.m[1] = b;
            *(Point3F *)out.m[2] = n;
            b40a = true;
         }
         else
         {
            a = *(Point3F *)out.m[0];
            a.z = 0.0f;
            m_cross(a, b, &c);
            c *= 1.0f / c.len();
            m_cross(b, c, &a);
            *(Point3F *)out.m[0] = a;
            *(Point3F *)out.m[1] = b;
            *(Point3F *)out.m[2] = c;
            b40a = false;
         }
      }
   }
   setPosition(out, true);
   Point3F u = *(Point3F *)out.m[1];
   u *= speed;
   u -= *vel;
   u *= 0.5f;
   p3ac += u;
   u += *vel;
   setLinearVelocity(u);
}
