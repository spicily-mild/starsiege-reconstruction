// Reconstruction (flyerw7 run, part 4, DRAFT not swapped; Flyer, Starsiege-only; retail 1.000 0x43b53c). Names are GUESSES (see flyer_w7_p.h).
// File bounds of the 1999 Flyer file (evidence, flyerw7): it starts at 0x43b080 (a helper set 0x43b0a0 then the thread helpers), and holds the
// motion helpers up to the Flyer vtable users; the neighbours 0x43b204/0x43b24c, 0x43b4f4, 0x43c3cc, 0x43d630 are swapped.
#include "code/flyer_w7_p.h"
// 0x43b53c (GUESS 0.2: when the number of pods whose part flag is set changes, builds the hull frame from three pod corners (mirrored half extents,
// the flagged ones lifted by heightCb4): the normal of the triangle, a cross product with +y and a second one; stores them as frameCb8's rows and
// inverts it (a transpose, as the HasScale bit is clear)). heightCb4 is taken once from the "body" node and its first object.
void Flyer::sub_43b53c()
{
   if (partD88[0]) {
      int i = 0;
      int cnt = 0;
      int sel;
      int last;
      FlyerPartRef **pp = partD88;
      do {
         if ((*pp)->hidden == 0)
            sel = i;
         else {
            cnt++;
            last = i;
         }
         i++;
         pp++;
      } while (i < 4);
      if (cnt != 0 && cnt != podCountCb0) {
         podCountCb0 = cnt;
         flagC8c = 0;
         if (heightCb4 < 0.1f) {
            int idx = obj594->getShape().findNode("body");
            TS::ShapeInstance::NodeInstance *n = obj594->getNode(idx);
            TS::ObjectInstance *o = n->fObjectList[0];
            Box3F box;
            o->getBox(obj594, box);
            heightCb4 = halfExtent.z + (box.fMin.z + n->fpTransform->p.z + ((TS::ShapeInstance::ShapeObjectInstance *)o)->fObject.fObjectOffset.z) + 1.0f;
         }
         if (cnt != 3)
            sel = last;
         int s1 = sel ^ 1;
         int s2 = sel ^ 2;
         Point3F a, b, c;
         flyerMirror(&a, sel, &halfExtent);
         if (partD88[sel]->hidden)
            a.z = heightCb4 + a.z;
         flyerMirror(&b, s1, &halfExtent);
         if (partD88[s1]->hidden)
            b.z = heightCb4 + b.z;
         flyerMirror(&c, s2, &halfExtent);
         if (partD88[s2]->hidden)
            c.z = heightCb4 + c.z;
         Point3F d1(a.x - b.x, a.y - b.y, a.z - b.z);
         Point3F d2(b.x - c.x, b.y - c.y, b.z - c.z);
         Point3F nrm;
         m_cross(d1, d2, &nrm);
         if (nrm.z < 0.0f) {
            nrm.x = -1.0f * nrm.x;
            nrm.y = -1.0f * nrm.y;
            nrm.z = -1.0f * nrm.z;
         }
         float l = nrm.len();
         float f = 1.0f / l;
         nrm.x = f * nrm.x;
         nrm.y = f * nrm.y;
         nrm.z = f * nrm.z;
         Point3F up(0.0f, 1.0f, 0.0f);
         Point3F xv, yv;
         m_cross(up, nrm, &xv);
         l = xv.len();
         f = 1.0f / l;
         xv.x = f * xv.x;
         xv.y = f * xv.y;
         xv.z = f * xv.z;
         m_cross(nrm, xv, &yv);
         frameCb8.setRow(0, xv);
         frameCb8.setRow(1, yv);
         frameCb8.setRow(2, nrm);
         frameCb8.inverse();
         if (cnt == 4)
            scaleCe0 = heightCb4;
         else
            scaleCe0 = 0.5f * heightCb4;
      }
   }
}
