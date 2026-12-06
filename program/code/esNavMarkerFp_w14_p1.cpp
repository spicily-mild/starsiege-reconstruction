// Bounds (navmw14, evidence): the 1999 file is esNavMarkerFp.cpp's second file 0x489a10-0x48b5a8 (neighbours: esNavMarker end block 0x4899c0/0x4899e8 before it, SimCameraFly 0x48b5a8 after); 0x4899b8 (slot 45, returns 0x55d16) belongs to ESNavMarker, 0x489a10-0x489c3c have drafts (esNavMarkerFp_p1.cpp, exact).
// Reconstruction (partial file p1 of esNavMarkerFp_w14.cpp = the second 1999 file of retail 1.000 0x489a10-0x48b5a8, see esNavMarkerFp.cpp for the
// file bounds and evidence; this part: retail 0x489c84 only): Footprints::addQuad (GUESS name 0.3).
// Layout: esNavMarker_p.h (Footprints; addQuad declared with the retail signature since the 188th, the stand-in class FootprintsAddQuad of esNavMarker_w14_p.h retired). Names are GUESSES.
// What it does (read off the code, sources.py showed no Tribes/fork/debug-build counterpart): appends one quad to the footprint ring buffer.
// limit = (int)(fade * 100) quads may live in the ring (0 = none: return). The four corner Vectors need limit+8 slots: they are grown with the inlined
// setSize; when the ring is wrapped (last < first) the wrapped part is moved to the end of the new arrays through a temporary Vector (memcpy twice,
// then Vector::operator=), for each corner vector and for the boxes (one Box3F per eight quads). Then right = normalise(dir x normal) * halfB,
// fwd = (right x dir) * scaleA, pos += dir * 0.05, corners = pos +- fwd +- right, the ring end advances (first is set when the ring was empty), and the
// group box of the new slot is started (slot & 7 == 0) or enlarged by the quad +- radius, and the container's box is widened by that group box.
// The two memcpys of each move copy (old size - g) elements from the group start g and (last+1) elements from array+last (corners) / array+0 (boxes):
// transcribed as retail has them.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <m_collision.h>
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>
#include <string.h>

void Footprints::addQuad(Point3F *pos, Point3F *dir, CollisionSurface *surf)
{
   int limit = (int)(fade * 100.0f);
   if (limit != 0)
   {
      int need = limit + 8;
      if (need > corner0.size())
      {
         int cnt = count();
         int oldSize = corner0.size();
         int oldBoxes = boxes.size();
         corner0.setSize(need);
         corner1.setSize(need);
         corner3.setSize(need);
         corner2.setSize(need);
         boxes.setSize((need - 1 >> 3) + 1);
         if (last < first)
         {
            Vector<Point3F> tmp;
            tmp.setSize(need);
            int g = first & ~7;
            memcpy(tmp.address(), corner0.address() + g, (oldSize - g) * sizeof(Point3F));
            memcpy(tmp.address() + (oldSize - g), corner0.address() + last, (last + 1) * sizeof(Point3F));
            corner0 = tmp;
            memcpy(tmp.address(), corner1.address() + g, (oldSize - g) * sizeof(Point3F));
            memcpy(tmp.address() + (oldSize - g), corner1.address() + last, (last + 1) * sizeof(Point3F));
            corner1 = tmp;
            memcpy(tmp.address(), corner2.address() + g, (oldSize - g) * sizeof(Point3F));
            memcpy(tmp.address() + (oldSize - g), corner2.address() + last, (last + 1) * sizeof(Point3F));
            corner2 = tmp;
            memcpy(tmp.address(), corner3.address() + g, (oldSize - g) * sizeof(Point3F));
            memcpy(tmp.address() + (oldSize - g), corner3.address() + last, (last + 1) * sizeof(Point3F));
            corner3 = tmp;
            Vector<Box3F> tmpb;
            tmpb.setSize(boxes.size());
            int g8 = first >> 3;
            int l8 = last >> 3;
            memcpy(tmpb.address(), boxes.address() + g8, (oldBoxes - g8) * sizeof(Box3F));
            memcpy(tmpb.address() + (oldBoxes - g8), boxes.address(), (l8 + 1) * sizeof(Box3F));
            boxes = tmpb;
            first &= 7;
            last = first + cnt - 1;
         }
      }
      Point3F right;
      Point3F fwd;
      fwd.x = surf->normal.x;
      fwd.y = surf->normal.y;
      fwd.z = surf->normal.z;
      m_cross(*dir, fwd, &right);
      float len = right.len();
      float inv = 1.0f / len;
      right.x = inv * right.x;
      right.y = inv * right.y;
      right.z = inv * right.z;
      m_cross(right, *dir, &fwd);
      float hb = halfB;
      right.x = hb * right.x;
      right.y = hb * right.y;
      right.z = hb * right.z;
      float sa = scaleA;
      fwd.x = sa * fwd.x;
      fwd.y = sa * fwd.y;
      fwd.z = sa * fwd.z;
      pos->x = 0.05f * dir->x + pos->x;
      pos->y = 0.05f * dir->y + pos->y;
      pos->z = 0.05f * dir->z + pos->z;
      Point3F c0;
      Point3F c1;
      Point3F c3;
      Point3F c2;
      c0 = c1 = *pos + fwd;
      c0 += right;
      c1 -= right;
      c3 = c2 = *pos - fwd;
      c3 += right;
      c2 -= right;
      if (first == -1)
      {
         first = last = 0;
         Box3F nb;
         nb.fMin = nb.fMax = *pos;
         nb.fMin.x -= radius;
         nb.fMin.y -= radius;
         nb.fMin.z -= radius;
         nb.fMax.x = radius + nb.fMax.x;
         nb.fMax.y = radius + nb.fMax.y;
         nb.fMax.z = radius + nb.fMax.z;
         setBoundingBox(nb);
      }
      else
      {
         int span = count();
         if (limit < span + 1)
            dropFirst(span + 1 - limit);
         last++;
         if (last == corner0.size())
            last = 0;
         if (first == -1)
         {
            Box3F *gb = &boxes[0];
            gb->fMin = gb->fMax = *pos;
            gb->fMin.x -= radius;
            gb->fMin.y -= radius;
            gb->fMin.z -= radius;
            gb->fMax.x = radius + gb->fMax.x;
            gb->fMax.y = radius + gb->fMax.y;
            gb->fMax.z = radius + gb->fMax.z;
            first = last;
         }
      }
      corner0[last] = c0;
      corner1[last] = c1;
      corner2[last] = c2;
      corner3[last] = c3;
      Box3F *gb = &boxes[last >> 3];
      float margin = radius * 2.0f;
      pos->x -= radius;
      pos->y -= radius;
      pos->z -= radius;
      if ((last & 7) != 0)
      {
         gb->fMin.setMin(*pos);
         pos->x = margin + pos->x;
         pos->y = margin + pos->y;
         pos->z = margin + pos->z;
         gb->fMax.setMax(*pos);
      }
      else
      {
         gb->fMin = gb->fMax = *pos;
         gb->fMax.x = margin + gb->fMax.x;
         gb->fMax.y = margin + gb->fMax.y;
         gb->fMax.z = margin + gb->fMax.z;
      }
      Box3F box = getBoundingBox();
      box.fMin.setMin(gb->fMin);
      box.fMax.setMax(gb->fMax);
      setBoundingBox(box);
   }
}

// State at the end of the run (navmw14): this text is 100.0% (funcdiff.py strict, "identical after normalisation"), 3,684 B like retail, but under the
// stand-in class FootprintsAddQuad (esNavMarker_w14_p.h), so the symbol is @FootprintsAddQuad@addQuad$qqrp7Point3Ft1p16CollisionSurface and the swapped caller
// hercf_w10_p6 (which calls @Footprints@addQuad$qqrrx7Point3Ft1i) is UNRESOLVED-AFTER-SWAP: the relink fails until the shared header's declaration is changed to
// (Point3F *pos, Point3F *dir, CollisionSurface *surf) and hercf_w10_p6's stand-in follows. Written with the header's own signature (const Point3F &, const
// Point3F &, int) and casts the function is 99.6% (-S): only the three loads of the surface normal differ (retail reloads the stack argument for each member,
// the int-to-pointer casts share one load); variant text: recon/program/tools_navmw14/addQuad_castvariant_99.6.txt.
// Compiler notes: (1) count() (the inline) must be used for both ring counts: it decides the register ranking (dir gets edi); (2) `c0 = c1 = *pos + fwd` with
// the corner temporaries declared c0, c1, c3, c2 reproduces retail's copy through a pointer and the hidden return temporaries, and `nb.fMin = nb.fMax = *pos` the
// same for the boxes; (3) `x -= radius` (not `x = x - radius`) gives `fld radius; fsubr x`; (4) Point3F::setMin/setMax on the group box give the pointer temporaries.
