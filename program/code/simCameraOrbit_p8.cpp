// Reconstruction (Starsiege-only; partial file p8 of the SimCameraOrbit source, retail 1.000 0x404cc0-0x404dec: restoreTarget). Lead 2026-11-23: NOT swapped: its "lockOrbit" literal ends mid-dword at 0x6b5086 (the next literal belongs to processEvent 0x404dec, DIFF): goes in with processEvent.
// identical once 2*pi is spelled in full (6.283185307179586); light header simCameraOrbit_t.h; bounds and evidence of the whole file: simCameraOrbit.cpp; names are GUESSES (simCameraOrbit.h).
#include "simCameraOrbit_t.h"

// inline in the 1999 source (GUESS): clears a vector through a reference
static inline void zero3(Point3F &p) { p.x = p.y = p.z = 0.0f; }

// 0x404cc0 (GUESS name 0.3): attach to another target and take over its angles; with the console variable lockOrbit set the azimuth is relative to the target's heading
void SimCameraOrbit::restoreTarget(SimObject *to, float d, float azim, float elev)
{
   vehicleAttachCamera((SimObject *)this, (Vehicle *)to);
   dist = d;
   azimuth = azim;
   elevation = elev;
   SimMovement *v = dynamic_cast<SimMovement *>(to);   // retail: the descriptor of SimMovement (0x4075e8), not Vehicle
   if (v && Console->getBoolVariable("lockOrbit", true))
      azimuth = azimuth - tmatHeading((TMat3F *)&v->getTransform());
   if (azimuth > 3.141592653589793)
      azimuth = azimuth - 6.283185307179586;
   else if (azimuth < -3.141592653589793)
      azimuth = azimuth + 6.283185307179586;
   zero3(speed);
   zero3(accel);
   zero3(speed);
   dirty = true;
}
