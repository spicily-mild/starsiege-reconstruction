// Reconstruction (Starsiege-only; the second half of the SimCameraSpline code, retail 1.000 0x48f388-0x49045c; the first half, 0x48ef14-0x48f388, is the swapped part
// simCameraWaypoint_p2.cpp, see its first comment for the file bounds). All names are GUESSES, see simCameraSpline_p.h. NOT swapped: none of the four functions
// is exact. Status (camwp, 2026-11-22):
//  * onSimCameraQuery 0x48f388: 90.0% (retail 564 B, ours 556): the inline orientationMatrix() (quaternion + position into a TMat3F) is expanded with other
//    registers (retail keeps the addresses of rot and pos in [esp]/[esp+4] and loads the position through ecx; ours stores them in other registers);
//    the tail keeps `manager` in ebx in retail (as Herc::onSimCameraQuery, which is at 98.8% for the same reason). Parameter order, pointer/reference forms
//    and the order of the two stores in the helper tried (two rounds).
//  * onSimObjectTransformQuery 0x48f5bc: 95.2%, same size: the third coordinate store of m.p is scheduled after the argument set-up in retail.
//  * buildSegments 0x48f5f0: functional, 99.8% (3020 of 3020 B; lead 2026-11-22): `float len = (d -= np).len();` gives retail's `fst; fstp st(0)`
//    (the value of the compound assignment is used); left: retail loads the two zeros of seg.clear(); pathLen = 0 into edx/ecx before both stores
//    (tried: setSize(0), the other order, a comma expression; the agent tried pathLen = 0.0f). Stop rule.
//  * advance 0x4901bc: 85.6% (440 of 444 B, one fewer instruction group): retail keeps the segment pointer in ecx and cur+1 in esi/eax with other copies in the
//    inline lerpPoint(); permuter (swap_decls) moves it 84.6 -> 85.4 only, kept the s1-only form (85.6).
//  * processQuery 0x48f368 is in simCameraWaypoint_p2.cpp (it replaces the twin job11 line of tools/swaps.txt).
// The file ends with the Vector<CamSegment> destructor/constructor/resize triple 0x490378/0x4903a8/0x4903c4 (generated; the part would need all four functions).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraSpline_p.h"
#include "console.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include <string.h>
#include <m_mul.h>

// inline in the 1999 source (GUESS name): the matrix of an orientation quaternion with a position (used by the timer event and the two queries)
static inline void orientationMatrix(const QuatF &q, const Point3F &p, TMat3F &m)
{
   m.p = p;
   q.makeMatrix(&m);
   m.flags |= RMat3F::Matrix_HasTranslation;
}

// 0x48f388: the eye of the camera: the spline position and orientation (made orthonormal), the field of view, the scene state
bool SimCameraSpline::onSimCameraQuery(SimCameraQuery *query)
{
   advance();
   query->cameraInfo.fov = fov;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   orientationMatrix(rot, pos, query->cameraInfo.tmat);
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
   orientationMatrix(rot, pos, query->tmat);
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
         Point3F d = seg.last().pos;
         float len = (d -= np).len();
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

// inline in the 1999 source (GUESS names): linear interpolation of a point and of a float
static inline void lerpPoint(const Point3F &a, const Point3F &b, float t, Point3F &out)
{
   float u = 1.0f - t;
   out.x = a.x * u + b.x * t;
   out.y = a.y * u + b.y * t;
   out.z = a.z * u + b.z * t;
}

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
         lerpPoint(cur->pos, s1->pos, t, pos);
         rot.interpolate(cur->rot, s1->rot, t);
         t = pathPos / pathLen;
         fov = (1.0f - t) * wpA->fov + wpB->fov * t;
         lastTime = now;
      }
   }
}
