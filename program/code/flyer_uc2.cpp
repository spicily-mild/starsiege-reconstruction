// Reconstruction (partial file of the Flyer; retail 1.000 0x43f4f4). Names are GUESSES (see flyer_rc.h / flyer_uc.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_uc.h"
#include <m_mul.h>
#include <m_dot.h>

// 0x43f4f4 (GUESS 0.1: from the vehicle's own tilt (matrix elements [2][1], -[2][0] times the step) builds a small rotation, conjugates it with the
// vehicle rotation, and stores the resulting angles per second at +0xd40 (the steering inputs of 0x43fa3c))
bool Flyer::sub_43f4f4()
{
   Point2F p;
   Point2F q;
   Point3F row;
   EulerF e;
   EulerF out;
   RMat3F rm, t2, t1;
   row = *(Point3F *)getTransform().m[2];
   p.x = row.y;
   p.y = -row.x;
   q.x = p.x * stepDelta;
   q.y = p.y * stepDelta;
   e.x = q.x;
   e.y = q.y;
   e.z = 0;
   RMat3F inv(getTransform());
   inv.inverse();
   e.makeMatrix(&rm);
   m_mul(getTransform(), rm, &t1);
   m_mul(t1, inv, &t2);
   t2.angles(&out);
   vD40.x = out.x / stepDelta;
   vD40.y = out.y / stepDelta;
   vD40.z = out.z / stepDelta;
   // STAND-IN: the first two floats at Vehicle +0x194 (inside a Vehicle pad; request: a named velocity member)
   Point2F v = *(Point2F *)((char *)this + 0x194);
   float d = m_dot(v, v);
   return d < 1.0f;
}
