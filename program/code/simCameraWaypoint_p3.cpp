// Reconstruction (Starsiege-only; the second half of the SimCameraSpline code, retail 1.000 0x48f388-0x49045c; the first half, 0x48ef14-0x48f388, is the swapped part
// simCameraWaypoint_p2.cpp, see its first comment for the file bounds). All names are GUESSES, see simCameraSpline_p.h. NOT swapped as a whole: buildSegments is
// `functional`. Status (camwp 2026-11-22; lead 2026-12-01, strict try_func.py):
//  * onSimCameraQuery 0x48f388: EXACT (was 90.0%) and onSimObjectTransformQuery 0x48f5bc: EXACT (was 95.2%) once the stand-in helper orientationMatrix()
//    became Tribes' inline TMat3F::set(rot, pos) (m_mat3.h).
//  * buildSegments 0x48f5f0: functional, 99.8% strict (was 98.3% strict / 99.8% lenient): `float len;` declared first in the if block puts it below the two
//    seg.last() temporaries as retail does (slots 0xd4/0xd8/0xdc). `float len = (d -= np).len();` gives retail's `fst; fstp st(0)` (lead 2026-11-22). Left:
//    retail loads the two zeros of seg.clear(); pathLen = 0 into edx/ecx before both stores. Tried (two rounds, 2026-11-22 and 2026-12-01): setSize(0), the
//    other order, a comma expression, pathLen = 0.0f, both in the for-init, pathLen in the for-init, t = 0 as its own statement, QuatF::dot for the sign test
//    (no change). Stop rule.
//  * advance 0x4901bc: EXACT (was 85.6%) once the stand-in lerpPoint() became Tribes' inline Point3F::interpolate (m_point.h); the named s1 = cur + 1 stays
//    (cur[1] gives 84.1%).
//  * processQuery 0x48f368 is in simCameraWaypoint_p2.cpp (it replaces the twin job11 line of tools/swaps.txt). p2's timer event still uses its own copy of
//    orientationMatrix() (exact there; TMat3F::set is the likely 1999 form, untested because p2 is swapped).
// The file ends with the Vector<CamSegment> destructor/constructor/resize triple 0x490378/0x4903a8/0x4903c4 (generated).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraSpline_p.h"
#include "console.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include <string.h>
#include <m_mul.h>

// was the stand-in orientationMatrix(q, p, m) (2026-11-22): the 1999 source calls Tribes' inline TMat3F::set(QuatF const &, Point3F const &)
// (darkstar/Ml/Inc/m_mat3.h: p = t; RMat3F::set(q); flags |= Matrix_HasTranslation), which gives retail's store order (lead, 2026-12-01).

// 0x48f388: the eye of the camera: the spline position and orientation (made orthonormal), the field of view, the scene state
bool SimCameraSpline::onSimCameraQuery(SimCameraQuery *query)
{
   advance();
   query->cameraInfo.fov = fov;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   query->cameraInfo.tmat.set(rot, pos);
   query->cameraInfo.tmat.flags |= RMat3F::Matrix_HasRotation | RMat3F::Matrix_HasTranslation;
   query->cameraInfo.tmat.normalize();
   ActionCoordinator::find(manager)->getFade(&query->cameraInfo);
   Sfx::Manager *sfx = Sfx::Manager::find(manager);
   if (sfx)
      sfx->setListenerTransform(query->cameraInfo.tmat, Point3F(0, 0, 0));
   return true;
}

// 0x48f5bc
bool SimCameraSpline::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   query->tmat.set(rot, pos);
   query->tmat.flags |= RMat3F::Matrix_HasRotation | RMat3F::Matrix_HasTranslation;
   return true;
}

// inline in the 1999 source (GUESS): the Catmull-Rom spline through p1 and p2 (p0 and p3 are the neighbours), at t in 0..1; used per coordinate
// of the position and of the orientation quaternion (seven times in buildSegments)
static inline float splineAt(float p0, float p1, float p2, float p3, float t)
{
   float t2 = t * t;
   float t3 = t2 * t;
   return ((-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3 + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 + (-p0 + p2) * t + 2.0f * p1) * 0.5f;
}

// 0x48f5f0 (GUESS name 0.3): samples the path between this waypoint and the next into 16 segments (a Catmull-Rom spline through the four waypoints
// around it), sets the camera to the first one and tells the path rep which waypoint is next (the script function camera::waypoint<n>)
void SimCameraSpline::buildSegments(CamWaypoint *start)
{
   CamWaypoint *prev;
   CamWaypoint *next;
   Point3F v0, v1, v2, v3;
   QuatF q0, q1, q2, q3;
   float t;
   Point3F np;
   QuatF nq;
   wpA = start ? start : rep->nextTo(0);
   prev = rep->prevTo(&wpA->pos);
   wpB = rep->nextTo(&wpA->pos);
   next = rep->nextTo(&wpB->pos);
   v0 = prev->pos;
   v1 = wpA->pos;
   v2 = wpB->pos;
   v3 = next->pos;
   q0 = prev->rot;
   q1 = wpA->rot;
   q2 = wpB->rot;
   q3 = next->rot;
   if (q1.w * q2.w + q1.x * q2.x + q1.y * q2.y + q1.z * q2.z < 0.0f)
      q2.neg();
   seg.clear();
   pathLen = 0;
   for (t = 0.0f; t <= 1.0f; t += 0.06666667f)
   {
      np.x = splineAt(v0.x, v1.x, v2.x, v3.x, t);
      np.y = splineAt(v0.y, v1.y, v2.y, v3.y, t);
      np.z = splineAt(v0.z, v1.z, v2.z, v3.z, t);
      nq.x = splineAt(q0.x, q1.x, q2.x, q3.x, t);
      nq.y = splineAt(q0.y, q1.y, q2.y, q3.y, t);
      nq.z = splineAt(q0.z, q1.z, q2.z, q3.z, t);
      nq.w = splineAt(q0.w, q1.w, q2.w, q3.w, t);
      nq.normalize();
      if (seg.size() > 0)
      {
         float len;
         Point3F d = seg.last().pos;
         len = (d -= np).len();
         seg.last().length = len;
         pathLen += len;
      }
      seg.increment();
      seg.last().pos = np;
      seg.last().rot = nq;
   }
   speedGoal = wpA->speed;
   pos = wpA->pos;
   rot = wpA->rot;
   fov = wpA->fov;
   cur = seg.address();
   SplineUpdateEvent *ev = new SplineUpdateEvent;
   ev->address.set(rep->pathId, 0x800);
   ev->index = rep->indexOf(&wpB->pos) + 1;
   manager->postCurrentEvent(ev);
}

// was the stand-in lerpPoint(a, b, t, out) (2026-11-22): the 1999 source calls Tribes' inline Point3F::interpolate(p1, p2, t) (m_point.h; the same
// form Transform::interpolate uses for fTranslate beside fRotate.interpolate), lead 2026-12-01.

// 0x4901bc (GUESS name 0.3): moves the camera along the sampled path by the time since the last call (scaled by the speed factor); at the end of the
// last segment the next pair of waypoints is sampled
void SimCameraSpline::advance()
{
   if (rep)
   {
      float now = manager->getCurrentTime();
      float dt = now - lastTime;
      if (IsZero(dt) == false)
      {
         float step = dt * speed;
         segPos += step;
         pathPos += step;
         while (segPos >= cur->length)
         {
            segPos -= cur->length;
            cur++;
            if (&seg.last() == cur)
            {
               pathPos -= pathLen;
               buildSegments(rep->nextTo(&wpA->pos));
            }
         }
         CamSegment *s1 = cur + 1;
         float t = segPos / cur->length;
         pos.interpolate(cur->pos, s1->pos, t);
         rot.interpolate(cur->rot, s1->rot, t);
         t = pathPos / pathLen;
         fov = (1.0f - t) * wpA->fov + wpB->fov * t;
         lastTime = now;
      }
   }
}
