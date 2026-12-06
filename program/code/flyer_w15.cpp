// Reconstruction (Starsiege-only; partial file of the Flyer sources; retail 1.000 0x4399b4-0x43ab60). Names GUESSES (see flyer_w15_p.h).
#include "flyer_w15_p.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_quat.h>
#include <math.h>
#include <string.h>
#include <m_trig.h>

// 0x4399b4 (slot 46, 624 B)
bool Flyer::processCollision(MovementInfo *info)
{
   bool any = false;
   for (int i = 0; i < info->collisionList.size(); i++)
   {
      CollisionSurfaceList &sl = info->collisionList[i].surfaces;
      SimObject *obj = info->collisionList[i].object;
      bool veh = obj && ((obj->getType() & 0x2000) || (obj->getType() & 0x1000));
      for (int j = 0; j < sl.size(); j++)
      {
         CollisionSurface &cs = sl[j];
         if (cs.distance >= 0.0f)
         {
            Point3F pos, nw;
            m_mul(cs.normal, (RMat3F &)sl.tWorld, &nw);
            if (!veh || nw.z >= 0.9f)
            {
               if (m_dot(lVelocity, nw) <= 0.0f)
               {
                  if (flagC8c)
                  {
                     *info->target = getTransform();
                     lVelocity.set(0, 0, 0);
                     aVelocity.set(0, 0, 0);
                     flagD5c = true;
                     flags.set(AtRest);
                     return true;
                  }
                  m_mul(cs.position, sl.tWorld, &pos);
                  if (sub_43a1a4(&pos, &nw, info))
                     any = true;
               }
            }
         }
      }
   }
   if (!any)
      return false;
   (RMat3F &)*info->target = (RMat3F &)*info->collision;
   info->target->p = lVelocity;
   float dt = timeSlice - info->startTime;
   info->target->p *= dt;
   info->target->p += info->transform->p;
   return true;
}

// 0x439c24 (72 B; GUESS 0.3: three-element sort of the pointers by their key, ascending)
void flyerSort3(FlyerHullAxis **a, FlyerHullAxis **b, FlyerHullAxis **c)
{
   FlyerHullAxis *p, *q;
   p = *a;
   q = *b;
   if (q->key < p->key)
   {
      *a = q;
      *b = p;
   }
   p = *b;
   q = *c;
   if (q->key < p->key)
   {
      *b = q;
      *c = p;
      p = *a;
      q = *b;
      if (q->key < p->key)
      {
         *a = q;
         *b = p;
      }
   }
}

// 0x439c6c (1336 B; GUESS 0.3)
bool FlyerHullAxis::align(const Point3F *n, RMat3F *m, float t, float d)
{
   float cs, len1, inv1, span, q, len2, inv2, angle, l1, i1, l2, i2, l3, i3;
   Point3F a, b, c, x1, x2;
   AngAxisF aa;
   RMat3F rm, cur;
   Point3F X, Y, Z;
   if (half > d || key > 0.95f)
   {
      a = *n;
      int r1 = (row + 1) % 3;
      b.x = m->m[r1][0]; b.y = m->m[r1][1]; b.z = m->m[r1][2];
      int r2 = (row + 2) % 3;
      c.x = m->m[r2][0]; c.y = m->m[r2][1]; c.z = m->m[r2][2];
      if (dotC < 0.0f)
         a.x = -1.0f * a.x; a.y = -1.0f * a.y; a.z = -1.0f * a.z;
      m_cross(a, b, &x1);
      len1 = x1.len();
      inv1 = 1.0f / len1;
      x1.x = inv1 * x1.x; x1.y = inv1 * x1.y; x1.z = inv1 * x1.z;
      if (m_dot(c, x1) < 0.0f)
         x1.x = -1.0f * x1.x; x1.y = -1.0f * x1.y; x1.z = -1.0f * x1.z;
      c = x1;
      m_cross(a, c, &x1);
      if (m_dot(b, x1) < 0.0f)
         x1.x = -1.0f * x1.x; x1.y = -1.0f * x1.y; x1.z = -1.0f * x1.z;
      b = x1;
      m->m[row][0] = a.x; m->m[row][1] = a.y; m->m[row][2] = a.z;
      r1 = (row + 1) % 3;
      m->m[r1][0] = b.x; m->m[r1][1] = b.y; m->m[r1][2] = b.z;
      r2 = (row + 2) % 3;
      m->m[r2][0] = c.x; m->m[r2][1] = c.y; m->m[r2][2] = c.z;
      return half > d;
   }
   if (dotC < 0.0f)
      axis.x = -1.0f * axis.x; axis.y = -1.0f * axis.y; axis.z = -1.0f * axis.z;
   span = (d - half) + t;
   q = t / span;
   m_cross(*n, axis, &x2);
   len2 = x2.len();
   inv2 = 1.0f / len2;
   x2.x = inv2 * x2.x; x2.y = inv2 * x2.y; x2.z = inv2 * x2.z;
   cs = 1.0f - (1.0f - m_dot(axis, *n)) * q;
   aa.axis.x = x2.x; aa.axis.y = x2.y; aa.axis.z = x2.z;
   angle = m_acos(cs);
   aa.angle = angle;
   aa.makeMatrix(&rm);
   cur.flags = m->flags;
   memcpy(cur.m, m->m, sizeof cur.m);
   m_mul(cur, rm, m);
   X.x = m->m[0][0]; X.y = m->m[1][0]; X.z = m->m[2][0];
   Y.x = m->m[0][1]; Y.y = m->m[1][1]; Y.z = m->m[2][1];
   m_cross(X, Y, &Z);
   m_cross(Z, X, &Y);
   l1 = X.len();
   i1 = 1.0f / l1;
   X.x = i1 * X.x; X.y = i1 * X.y; X.z = i1 * X.z;
   l2 = Y.len();
   i2 = 1.0f / l2;
   Y.x = i2 * Y.x; Y.y = i2 * Y.y; Y.z = i2 * Y.z;
   l3 = Z.len();
   i3 = 1.0f / l3;
   Z.x = i3 * Z.x; Z.y = i3 * Z.y; Z.z = i3 * Z.z;
   m->m[0][0] = X.x; m->m[1][0] = X.y; m->m[2][0] = X.z;
   m->m[0][1] = Y.x; m->m[1][1] = Y.y; m->m[2][1] = Y.z;
   m->m[0][2] = Z.x; m->m[1][2] = Z.y; m->m[2][2] = Z.z;
   m->flags &= ~4;
   return false;
}

// 0x43a9f0 (368 B; GUESS 0.3: after the contact response of 0x43a1a4 on the server: a hard hit damages the vehicle (0x475dc0), a glancing or dead one posts message 0x15)
void Flyer::sub_43a9f0(const Point3F *pos, float vn, float dotC)
{
   if (dotC < 0.0f || (notifyCE4.mode30 == 2 && notifyCE4.mode38 == 2))
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->message = 0x15;
      postCurrentEvent(ev);
   }
   else
   {
      float a = dotC * 15.0f + (1.0f - dotC) * 0.0f;
      float b = dotC * 1.5f + (1.0f - dotC) * 10.0f;
      vn = -vn - a;
      if (vn > 0.0f)
      {
         float dmg = vn * coefficient.mass * b;
         float radius = obj594 ? ((W15ShapeInst *)obj594)->inner->f4 : 3.0f;
         sub_475dc0(pos, id, radius, dmg);
      }
      if (notifyCE4.flag04 && notifyCE4.mode30 == 6 && notifyCE4.state2c == 3)
         notifyCE4.state2c = 2;
   }
}

// 0x43a1a4 (2124 B; GUESS 0.3): contact of the hull box with one surface (position pos, normal nrm in world space) at the end of the step
bool Flyer::sub_43a1a4(const Point3F *pos, const Point3F *nrm, MovementInfo *info)
{
   FlyerHullAxis r0, r1, r2;
   Point3F n2, pt;
   r0.axis = *(Point3F *)info->collision->m[0];
   r1.axis = *(Point3F *)info->collision->m[1];
   r2.axis = *(Point3F *)info->collision->m[2];
   if (podCountCb0 && m_dot(r2.axis, *nrm) > 0.2f)
   {
      RMat3F inv;
      inv = *(RMat3F *)info->collision;
      inv.inverse();
      Point3F tmp;
      m_mul(*nrm, inv, &n2);
      m_mul(n2, frameCb8, &tmp);
      m_mul(tmp, *(RMat3F *)info->collision, &n2);
      pt = *pos;
      pt.x = pt.x - scaleCe0 * nrm->x;
      pt.y = pt.y - scaleCe0 * nrm->y;
      pt.z = pt.z - scaleCe0 * nrm->z;
   }
   else
   {
      n2 = *nrm;
      pt = *pos;
   }
   r0.dotC = m_dot(n2, r0.axis);
   r0.key = (float)fabs(r0.dotC);
   r1.dotC = m_dot(n2, r1.axis);
   r1.key = (float)fabs(r1.dotC);
   r2.dotC = m_dot(n2, r2.axis);
   r2.key = (float)fabs(r2.dotC);
   float d1 = (float)fabs(m_dot(n2, info->collision->p - pt));
   float c = (r0.key * halfExtent.x + r1.key * halfExtent.y + r2.key * halfExtent.z) - d1;
   if (c < 0.0f)
      return false;
   r0.half = halfExtent.x;
   r0.row = 0;
   r1.half = halfExtent.y;
   r1.row = 1;
   r2.half = halfExtent.z;
   r2.row = 2;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      flagD5c = true;
   FlyerHullAxis *p0 = &r0;
   FlyerHullAxis *p1 = &r1;
   FlyerHullAxis *p2 = &r2;
   flyerSort3(&p0, &p1, &p2);
   if (!p2->align(&n2, (RMat3F *)info->collision, c, d1))
      return false;
   float vn = m_dot(lVelocity, *nrm);
   contact = true;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_43a9f0(pos, vn, r2.dotC);
   if (r2.dotC < 0.0f)
      return true;
   if (vn < 0.0f)
   {
      Point3F pv = *nrm;
      pv.x = vn * pv.x; pv.y = vn * pv.y; pv.z = vn * pv.z;
      lVelocity.x = lVelocity.x - pv.x; lVelocity.y = lVelocity.y - pv.y; lVelocity.z = lVelocity.z - pv.z;
      float lim = -coefficient.friction * vn;
      Point3F tv = lVelocity;
      float len = tv.len();
      if (len > lim)
      {
         float s = lim / len;
         tv.x = s * tv.x; tv.y = s * tv.y; tv.z = s * tv.z;
      }
      lVelocity.x = lVelocity.x - tv.x; lVelocity.y = lVelocity.y - tv.y; lVelocity.z = lVelocity.z - tv.z;
      float e = coefficient.elasticity;
      pv.x = e * pv.x; pv.y = e * pv.y; pv.z = e * pv.z;
      lVelocity.x = lVelocity.x - pv.x; lVelocity.y = lVelocity.y - pv.y; lVelocity.z = lVelocity.z - pv.z;
      aVelocity.set(0, 0, 0);
   }
   return true;
}
