// Reconstruction (Starsiege-only; retail 1.000 0x42dafc, 1060 B): the hull-collision response of Tank for one plane (n, d) in world space, called
// by surfaceLoop (0x42df2c). Rewritten from the draft tank_vj1.cpp (which took c as a ContactV and the list as a 48 B SurfList: retail's list local is
// 0x88 B = CollisionSurfaceList, whose RVector ctor/dtor are 0x42e890/0x42e8b8). c is the movement step's start transform (TMat3F: copied whole at rest).
// Test: the distance of the plane to the hull centre (rec +0x44 transformed by c) must be within the hull limit (rec +0x50); penetration = the sum of
// the projections of the three half-extent axes (halfExtent, 0x42e070) minus that distance; when the penetration is negative there is no contact.
// A resting tank is just put back (velocities cleared, c = own transform). Else the contact point is found on the hull corner nearest the plane,
// collide/getVelocity/applyImpulse (SimMovement) apply a friction impulse (-friction * mass times the tangential velocity), and a positive
// penetration pushes position and c out along n. Names GUESSES (0.2).
#include "tank_w7_p.h"
#include <math.h>

bool W7Tank::hullContact(TMat3F *c, const Point3F *n, float d)
{
   float pen;
   float dist;
   Point3F x;
   m_mul(hullRec()->v44, *c, &x);
   dist = (float)fabs(d - m_dot(*n, x));
   if (dist > hullRec()->limit50)
      return false;
   Point3F a, b, e;
   a.x = c->m[0][0]; a.y = c->m[0][1]; a.z = c->m[0][2];
   b.x = c->m[1][0]; b.y = c->m[1][1]; b.z = c->m[1][2];
   e.x = c->m[2][0]; e.y = c->m[2][1]; e.z = c->m[2][2];
   Point3F s;
   halfExtent(&s);
   pen = (float)(fabs(m_dot(*n, a) * s.x) + fabs(m_dot(*n, b) * s.y) + fabs(m_dot(*n, e) * s.z)) - dist;
   if (pen < 0.0f)
      return false;
   contact = true;
   if (flags.test(AtRest))
   {
      lVelocity.set(0, 0, 0);
      aVelocity.set(0, 0, 0);
      *c = getTransform();
      return true;
   }
   CollisionSurfaceList list;
   Point3F sg;
   if (m_dot(a, *n) < 0.0f) sg.x = s.x; else sg.x = -s.x;
   if (m_dot(b, *n) < 0.0f) sg.y = s.y; else sg.y = -s.y;
   if (m_dot(e, *n) < 0.0f) sg.z = s.z; else sg.z = -s.z;
   Point3F p;
   m_mul(sg, *c, &p);
   collide(p, *n);
   p -= c->p;
   Point3F vel;
   getVelocity(p, &vel);
   float k = m_dot(vel, *n);
   vel.x -= k * n->x; vel.y -= k * n->y; vel.z -= k * n->z;
   float m = -coefficient.friction * coefficient.mass;
   vel.x *= m; vel.y *= m; vel.z *= m;
   applyImpulse(p, vel);
   if (pen > 0.0f)
   {
      Point3F dl = *n;
      float f = pen;
      dl.x *= f; dl.y *= f; dl.z *= f;
      lPosition += dl;
      c->p += dl;
   }
   return true;
}
