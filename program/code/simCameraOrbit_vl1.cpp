// Reconstruction (Starsiege-only; partial file vl1 of the SimCameraOrbit source, retail 1.000 0x4060f4-0x4064c0: orbitMatrix, 972 B). Names are GUESSES (0.3).
// Convention from retail: this in eax, the hidden return TMat3F in edx, then on the stack the 68-byte SimObjectTransformQuery (type, TMat3F, centerOffset: what
// update 0x40565c fills with query 0x401 and copies by value) and the float dt (pushed first). The function advances dist/azimuth/elevation by the accelerations,
// limits dist to minDist..maxDist and elevation to 60 degrees, builds the eye matrix (offset, pulled back by dist, rotated about X by -elevation and about Z by the
// azimuth (plus the target's heading while lockOrbit)) and moves it to the target's position.
// HEADER REQUEST (lead): declare in simCameraOrbit.h  void orbitMatrix(TMat3F *outp, float dt, SimObjectTransformQuery q);   // 0x4060f4 (GUESS name 0.3)
// Until then it is a free function taking the camera (same register convention), which cannot be linked with update by name.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x4060f4
struct OrbitCam : SimCameraOrbit { void orbitMatrix(TMat3F *outp, float dt, SimObjectTransformQuery q); };
void OrbitCam::orbitMatrix(TMat3F *outp, float dt, SimObjectTransformQuery q)
{
   TMat3F &m = *outp;
   OrbitCam *self = this;
   self->dist = self->accel.x * dt + self->dist;
   if (self->dist > self->maxDist)
   {
      self->dist = self->maxDist;
      self->accel.x = 0;
   }
   if (self->dist < self->minDist)
   {
      self->dist = self->minDist;
      self->accel.x = 0;
   }
   self->azimuth = self->accel.y * dt + self->azimuth;
   self->elevation = self->accel.z * dt + self->elevation;
   if (self->elevation > 1.0471976f)
   {
      self->elevation = 1.0471976f;
      self->accel.z = 0;
   }

   EulerF e0(0, 0, 0);
   const Point3F &off = self->eyeOffset;
   m.p = off;
   m.RMat3F::set(e0);
   m.flags |= 2;
   m.postTranslate(Point3F(0, -self->dist, 0));
   m.postRotateX(-self->elevation);
   if (Console->getBoolVariable("lockOrbit", true))
      m.postRotateZ(self->azimuth + tmatHeading(&q.tmat));
   else
      m.postRotateZ(self->azimuth);
   m.p += q.tmat.p;
   m.flags |= 2;
}
