// Reconstruction (Starsiege-only; part x3 of the SimCameraFly source, retail 1.000 0x48cf60-0x48d1c0; every name is a GUESS, see simCameraFly_p.h).
// FlyLinear::step(const Point3F *, float) (exact, wb_camfly 2026-12-03): the copy of the target is `Point3F t; t = *target;` (the initialised form moved target to eax first).
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// GUESS: an inline of the 1999 source (the retail code compares through a bool temp and copies the argument)
static inline bool nearZero(float v) { return v * v < 1e-12f; }

// 0x48cf60 (GUESS name 0.3): one integration step towards the target acceleration, with a speed-dependent drag
void FlyLinear::step(const Point3F *target, float dt)
{
   Point3F t;
   t = *target;
   float k = c10;
   t.x = k * t.x;
   t.y = k * t.y;
   t.z = k * t.z;
   Point3F d = t;
   d -= vel;
   float r = c18 / c0c;
   d.x = r * d.x;
   d.y = r * d.y;
   d.z = r * d.z;
   t += d;
   t.z -= c1c;
   pos += Point3F(vel.x * dt + 0.5f * t.x * dt * dt, vel.y * dt + 0.5f * t.y * dt * dt, vel.z * dt + 0.5f * t.z * dt * dt);
   vel.x += t.x * dt;
   vel.y += t.y * dt;
   vel.z += t.z * dt;
   Point3F v = vel;
   if (nearZero(v.x) && nearZero(v.y) && nearZero(v.z))
      return;
   v.normalize(1.0f);
   v.x = vel.x * vel.x * c14 * dt * v.x;
   v.y = vel.y * vel.y * c14 * dt * v.y;
   v.z = vel.z * vel.z * c14 * dt * v.z;
   vel -= v;
}

