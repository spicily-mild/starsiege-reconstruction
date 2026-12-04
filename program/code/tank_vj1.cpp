// Reconstruction (Starsiege-only, draft; retail 1.000 0x42dafc-0x42df20, 1060 B): a hull-collision response step of Tank, called only from the slot 46
// thunk 0x42df24. Names GUESSES (0.2). Not a declared Tank member (tank_p.h has no such member; REQUEST: a Tank/Vehicle member
// `bool hullContact(Contact *c, const Point3F *n, float d)`); it is written as a __fastcall free function (eax this, edx contact, ecx normal, d on the stack),
// the Vehicle seen through a local view with the retail offsets. Reads: +0x164 flag 0x80, +0x170/+0x180 (mass terms), +0x188 velocity, +0x194/+0x1b8 vectors,
// +0x1f4 byte (contact flag), +0x94 TMat3F, +0x564 a record (a Point3F at +0x44, a float limit at +0x50).
#include "tank_p.h"
#include <m_dot.h>
#include <math.h>

struct HullRec { char pad[0x44]; Point3F v44; float limit50; };
// a Point3F at +0x28: kept apart for the layout
struct ContactV { float w0; Point3F a; Point3F b; Point3F c; Point3F pos; };
struct VehView
{
   char    pad0[0x94];
   TMat3F  xf94;
   char    padc8[0x164 - 0x94 - sizeof(TMat3F)];
   BitSet32 flags164;
   char    pad168[0x170 - 0x168];
   float   f170;
   char    pad174[0x180 - 0x174];
   float   f180;
   char    pad184[4];
   Point3F v188;
   Point3F v194;
   char    pad1a0[0x1b8 - 0x1a0];
   Point3F v1b8;
   char    pad1c4[0x1f4 - 0x1c4];
   char    flag1f4;
   char    pad1f5[0x564 - 0x1f5];
   HullRec *rec564;
   char    pad568[0x594 - 0x568];
   void   *obj594;
   void    sub_42e070(Point3F *out);                     // 0x42e070 (the half-extent scale)
   void    collide(Point3F *p, const Point3F *n);        // 0x585d48 (SimMovement, GUESS 0.2)
   void    getVelocity(Point3F *p, Point3F *out);        // 0x586114
   void    applyImpulse(Point3F *p, Point3F *imp);       // 0x585c08
};
struct SurfList { char pad[0x30]; SurfList(); ~SurfList(); };   // 0x42e890 / 0x42e8b8 (the Vector<CollisionSurface> ctor/dtor)

bool __fastcall tankHullContact(VehView *v, ContactV *c, const Point3F *n, float d)
{
   float pen;
   float dist;
   Point3F x;
   m_cross(v->rec564->v44, *(Point3F *)c, &x);
   dist = (float)fabs(d - m_dot(*n, x));
   if (dist > v->rec564->limit50)
      return false;
   Point3F a, b, cc;
   a.x = c->a.x; a.y = c->a.y; a.z = c->a.z;
   b.x = c->b.x; b.y = c->b.y; b.z = c->b.z;
   cc.x = c->c.x; cc.y = c->c.y; cc.z = c->c.z;
   Point3F s;
   v->sub_42e070(&s);
   pen = (float)(fabs(m_dot(*n, a) * s.x) + fabs(m_dot(*n, b) * s.y) + fabs(m_dot(*n, cc) * s.z)) - dist;
   if (pen < 0.0f)
      return false;
   v->flag1f4 = 1;
   if (v->flags164.test(0x80))
   {
      v->v194.set(0, 0, 0);
      v->v1b8.set(0, 0, 0);
      *(TMat3F *)c = v->xf94;
      return true;
   }
   SurfList list;
   Point3F sg;
   if (m_dot(a, *n) < 0.0f) sg.x = s.x; else sg.x = -s.x;
   if (m_dot(b, *n) < 0.0f) sg.y = s.y; else sg.y = -s.y;
   if (m_dot(cc, *n) < 0.0f) sg.z = s.z; else sg.z = -s.z;
   Point3F p;
   m_cross(sg, *(Point3F *)c, &p);
   v->collide(&p, n);
   p -= c->pos;
   Point3F vel;
   v->getVelocity(&p, &vel);
   float k = m_dot(vel, *n);
   vel.x -= k * n->x; vel.y -= k * n->y; vel.z -= k * n->z;
   float m = -v->f180 * v->f170;
   vel.x *= m; vel.y *= m; vel.z *= m;
   v->applyImpulse(&p, &vel);
   if (pen > 0.0f)
   {
      Point3F dl = *n;
      float e = pen;
      dl.x *= e; dl.y *= e; dl.z *= e;
      v->v188 += dl;
      c->pos += dl;
   }
   return true;
}
