// Reconstruction (Starsiege-only; part 4 of the SimCameraFly source, retail 1.000 0x48cea4-0x48cf60; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds FlyLinear ctor, set and the two step overloads (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include <math.h>

// 0x48cea4 (GUESS): the two pointers are not used
FlyLinear::FlyLinear(Point3F &a, Point3F &b)
{
   c0c = 0;
   c10 = 0;
   c18 = 0;
   c1c = 0;
   c14 = 0;
   vel.set(0, 0, 0);
   pos.set(0, 0, 0);
}

// 0x48cee0
void FlyLinear::set(float a, float b, float c)
{
   c0c = a;
   c10 = b;
   c18 = c;
   c14 = c10 / (c0c * c0c);
}

// 0x48cf08
void FlyLinear::step(const Point3F *target, const QuatF *q, float dt)
{
   Point3F t;
   m_mul(*target, *q, &t);
   step(&t, dt);
}

// 0x48cf30
void FlyLinear::step(const Point3F *target, const RMat3F *m, float dt)
{
   Point3F t;
   m_mul(*target, *m, &t);
   step(&t, dt);
}
