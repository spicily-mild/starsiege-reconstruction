// Reconstruction (partial file of simCameraWaypoint_p3.cpp, Starsiege-only): retail 1.000 0x4901bc-0x490378, SimCameraSpline::advance (EXACT, lead
// 2026-12-01; name a GUESS 0.3, see the draft's first comment). The Vector<CamSegment> triple 0x490378-0x49045c after it is not in this part.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraSpline_p.h"
#include "console.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include <string.h>
#include <m_mul.h>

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
