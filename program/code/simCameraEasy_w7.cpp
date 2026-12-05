// Reconstruction (Starsiege-only; file simCameraEasy_w7, the camera tick modes 4, 5, 2/3 and 1 of the SimCameraEasy source, retail 1.000 0x40a1f8-0x40b26c). Class: simCameraEasy_p.h (names are GUESSES).
// Bounds: starts after onDeleteNotify 0x40a1cc (x3) and ends before keepAboveGround 0x40b26c (p5); the file's float literals (0.0/1.0 at 0x40a50c and 0x40a9b8, 2.0 4.0 0.0 1.0 0.5 at 0x40b258) lie
// between the functions in retail, so the four functions and their literals are one contiguous part. Mode 5 (0x40a514) is mode 4's step (see simCameraEasy_p7.cpp).
// Compiler notes: the Tribes Point3F inlines reproduce the temporaries (operator- chains, normalize, set, m_cos/m_acos/m_sin parameter copies); every zero test is written
// `!= 0 ||` with the normalising branch first; the declaration order is the slot order of retail's frame (scalars first).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_w7_p.h"
#include "simGuiTSCtrl.h"
#include <math.h>
#include <m_trig.h>
#include <string.h>

// 0x40a1f8 (GUESS name 0.3): the camera sits at aim.pb and looks at aim.pa of the object aim.obj1 (aim.pa in that object's frame); the rows of the matrix are right, forward, up.

void SimCameraEasy::tickMode4()
{
   SimObjectTransformQuery q;
   aim.obj1->processQuery(&q);
   Point3F world;
   m_mul(aim.pa, q.tmat, &world);
   Point3F right, fwd, up;
   fwd = world;
   fwd -= aim.pb;
   if (fwd.x != 0 || fwd.y != 0 || fwd.z != 0)
   {
      fwd.normalize();
   }
   else
   {
      fwd.x = 0;
      fwd.y = 1.0f;
      fwd.z = 0;
   }
   if (fwd.x != 0 || fwd.y != 0)
   {
      right.set(fwd.y, -fwd.x, 0);
      right.normalize();
   }
   else
   {
      right.x = 1.0f;
      right.y = 0;
      right.z = 0;
   }
   m_cross(right, fwd, &up);
   if (up.x != 0 || up.y != 0 || up.z != 0)
   {
      up.normalize();
   }
   else
   {
      up.x = 0;
      up.y = 0;
      up.z = 1.0f;
   }
   tmat.setRow(0, right);
   tmat.setRow(1, fwd);
   tmat.setRow(2, up);
   tmat.p = aim.pb;
   keepAboveGround();
}

// 0x40a514 (GUESS name 0.3): the mode 5 step is the mode 4 step
void SimCameraEasy::tickMode5()
{
   tickMode4();
}

// 0x40a51c (GUESS name 0.3): mode 2 and 3 share the step: the camera sits at (object a + height) looking at object b; in mode 2 the roles are swapped. In this step aim.pa.y is a distance and
// aim.pa.z a height (retail reads +0xf0 and +0xf4; the header's EasyAim names the block for the other modes).

void SimCameraEasy::tickMode23()
{
   SimObjectTransformQuery qa, qb;
   if (mode == 2)
   {
      aim.obj1->processQuery(&qa);
      aim.obj2->processQuery(&qb);
   }
   else
   {
      aim.obj1->processQuery(&qb);
      aim.obj2->processQuery(&qa);
   }
   Point3F pos = qa.tmat.p;
   Point3F right, fwd, up;
   pos.z = aim.pa.z + pos.z;
   fwd = qb.tmat.p - pos;
   if (fwd.x != 0 || fwd.y != 0 || fwd.z != 0)
   {
      fwd.normalize();
   }
   else
   {
      fwd.x = 0;
      fwd.y = 1.0f;
      fwd.z = 0;
   }
   Point3F step = fwd;
   float d = aim.pa.y;
   step.x = d * step.x;
   step.y = d * step.y;
   step.z = d * step.z;
   pos.x = step.x + pos.x;
   pos.y = step.y + pos.y;
   pos.z = step.z + pos.z;
   if (fwd.x != 0 || fwd.y != 0)
   {
      right.set(fwd.y, -fwd.x, 0);
      right.normalize();
   }
   else
   {
      right.x = 1.0f;
      right.y = 0;
      right.z = 0;
   }
   m_cross(right, fwd, &up);
   if (up.x != 0 || up.y != 0 || up.z != 0)
   {
      up.normalize();
   }
   else
   {
      up.x = 0;
      up.y = 0;
      up.z = 1.0f;
   }
   tmat.setRow(0, right);
   tmat.setRow(1, fwd);
   tmat.setRow(2, up);
   tmat.p = pos;
   keepAboveGround();
}

// 0x40a9c0 (GUESS name 0.3): mode 1 (startMode1(a, b, e8, e4)): the camera sees the two objects aim.obj1/aim.obj2 at an angle aim.unke8 (a circle through both points: a quadratic in the radius,
// aim.unke4 picks the root), looks at their midpoint from a point rotated off the line between them, 10 above and kept above the ground. No keepAboveGround call: it
// uses groundZ itself.

void SimCameraEasy::tickMode1()
{
   float r0, r1;
   Point3F A, B, pos;
   SimObjectTransformQuery q;
   aim.obj1->processQuery(&q);
   A = q.tmat.p;
   aim.obj2->processQuery(&q);
   B = q.tmat.p;
   Point3F t = A;
   float d = (t -= B).len();
   float c = 2.0f - m_cos(aim.unke8) * 2.0f;
   float b = 0;
   float cc = -(d * d);
   float disc = b * b - 4.0f * c * cc;
   if (disc < 0)
      return;
   if (aim.unke4 == 0)
      r0 = r1 = (-b + m_sqrt(disc)) / (2.0f * c);
   else
      r0 = r1 = (-b - m_sqrt(disc)) / (2.0f * c);
   float cosA = (r0 * r0 + d * d - r1 * r1) / (2.0f * r0 * d);
   float sinA = m_sin(m_acos(cosA));
   Point3F dir = B - A;
   if (dir.x != 0 || dir.y != 0 || dir.z != 0)
   {
      dir.normalize();
   }
   else
      return;
   pos.x = dir.x * cosA - dir.y * sinA;
   pos.y = dir.x * sinA + dir.y * cosA;
   // retail keeps a Point3F at 0x118 of which only z (= 0) is written, before the dead negation below (unexplained; both are dead values)
   Point3F zv;
   zv.z = 0;
   Point3F neg = -pos;
   pos *= r0;
   pos.z = 10.0f;
   pos.x = A.x + pos.x;
   pos.y = A.y + pos.y;
   pos.z = A.z + pos.z;
   float gz;
   if (groundZ(&pos, &gz))
      if (pos.z <= gz + 2.0f)
         pos.z = gz + 2.0f;
   Point3F right, fwd, up;
   fwd = (A + B) * 0.5f;
   fwd -= pos;
   if (fwd.x != 0 || fwd.y != 0 || fwd.z != 0)
   {
      fwd.normalize();
   }
   else
   {
      fwd.x = 0;
      fwd.y = 1.0f;
      fwd.z = 0;
   }
   if (fwd.x != 0 || fwd.y != 0)
   {
      right.set(fwd.y, -fwd.x, 0);
      right.normalize();
   }
   else
   {
      right.x = 1.0f;
      right.y = 0;
      right.z = 0;
   }
   m_cross(right, fwd, &up);
   if (up.x != 0 || up.y != 0 || up.z != 0)
   {
      up.normalize();
   }
   else
   {
      up.x = 0;
      up.y = 0;
      up.z = 1.0f;
   }
   tmat.setRow(0, right);
   tmat.setRow(1, fwd);
   tmat.setRow(2, up);
   tmat.p = pos;
}
