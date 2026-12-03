// Reconstruction (Starsiege-only; partial file p4_q of the SimCameraOrbit source, retail 1.000 0x405610-0x40565c). updateAxes: exact (try_func SAME-SHAPE, 152nd;
// three separate axis pointers, one per axis: retail keeps a different esi for each). Names GUESSES, see simCameraOrbit.h; bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
// the real classes the camera uses (W-049, 2026-11-28: were stand-ins in simCameraOrbit.h)
#include "vehicle_p.h"
#include "hudManager_p.h"
#include "PlayerManager.h"
#include "playerPacketStream_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)

// inline in the 1999 source (GUESS): clears a vector through a reference (retail: lea + stores through the pointer)
static inline void zero3(Point3F &p) { p.x = p.y = p.z = 0.0f; }

// ---- the two events -------------------------------------------------------------------------------------------------------------------------------------


// 0x40454c
// 0x405610 (GUESS name 0.3): the three axis values (times their gains) become the speeds
// R37 (154th): the call goes to this file's own copy of the axis get, 0x404460 in the header helper set 0x404458 (helperSet_404458.cpp,
// swapped, namespace hs404458): CamAxis::get is 0x4839ec's name, so the copy is called by its W-054 name, as simCameraEasy_p2 does
// (sources.py CamAxis: recon only; workaround W-054)
namespace hs404458 { struct HsAxis { char pad[0x44]; float value; void clear(); float get(); }; }
void SimCameraOrbit::updateAxes()
{
   CamAxis *a = &axisA;
   speed.x = ((hs404458::HsAxis *) a)->get() * a->scale;
   CamAxis *b = &axisB;
   speed.y = ((hs404458::HsAxis *) b)->get() * b->scale;
   CamAxis *c = &axisC;
   speed.z = ((hs404458::HsAxis *) c)->get() * c->scale;
}
