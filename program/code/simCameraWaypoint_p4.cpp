// Reconstruction (partial file of simCameraWaypoint_p3.cpp, Starsiege-only): retail 1.000 0x48f388-0x48f5f0, SimCameraSpline::onSimCameraQuery and
// onSimObjectTransformQuery (both EXACT, lead 2026-12-01; names GUESSES, see simCameraSpline_p.h and the draft's first comment). The rest of the draft
// waits: buildSegments 0x48f5f0 is functional (99.8%); advance 0x4901bc is simCameraWaypoint_p5.cpp.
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

