// Reconstruction (partial file of the Flyer head, Starsiege-only; retail 1.000 0x43762c: resetControls). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_rb.h"

// 0x4843b0 is CamAxis::sub_4843b0 (reset), defined by the swapped taggedClassESDestroyEvent.cpp; the was-stand-in here was the free
// axisReset(Axis *, float, float) of tank_p1.cpp (lead, 153rd: the relink binds only the member name). Declaration only, as in
// taggedClassESDestroyEvent_p.h / simCameraOrbit.h (both clash with vehicle_p.h when included here).
struct CamAxis { void sub_4843b0(float a, float b); };
static inline void axisReset(Axis *axis, float a, float b) { ((CamAxis *)axis)->sub_4843b0(a, b); }

// 0x43762c (GUESS 0.2: zero the control inputs and reset the four control axes, twin of the Tank/Herc reset block)
void Flyer::resetControls()
{
   unk4f0 = unk4f4 = unk500 = unk9b4 = 0.0f;
   unk4f8 = 0.0f;
   if (axisB)
      axisReset(axisB, 0.0f, 0.25f);
   if (axisE)
      axisReset(axisE, 0.0f, 0.25f);
   if (axisF)
      axisReset(axisF, 0.0f, 0.25f);
   if (axisA)
      axisReset(axisA, 0.0f, 0.25f);
   unk504 = 0;
}
