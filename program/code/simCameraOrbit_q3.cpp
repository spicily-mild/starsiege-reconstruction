// Reconstruction (Starsiege-only; NOT swapped; draft q3 of the SimCameraOrbit source, retail 1.000 0x40682c-0x406a30 start). sub_40682c: REGISTERS-ONLY (try_func -S 100%, strict 97.3%, 152nd): retail copies sentAngles to dist/azimuth/elevation through ecx three times. GUESS name 0.3.
// Found: the branch order is `if (recordOnly) {store} else {apply}` and `id <= 0 ||`; the first read goes through an int * local.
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
void sub_40682c(SimObject *cam, StreamIO *sio)
{
   SimCameraOrbit *c = (SimCameraOrbit *)cam;
   unsigned char mask;
   sio->read(1, &mask);
   if (recordOnly)
   {
      c->recorded = true;
      if (mask & 1)
         { int *p = &c->targetId; sio->read(4, p); }
      if (mask & 2)
         sio->read(0xc, &c->sentPos);
      if (mask & 4)
         sio->read(0xc, &c->sentSpeed);
      if (mask & 8)
         sio->read(0xc, &c->sentAccel);
      if (mask & 0x10)
         sio->read(0xc, &c->sentAngles);
   }
   else
   {
      if (c->recorded)
      {
         Net::GhostManager *gm = (Net::GhostManager *)c->getMgr()->findObject(0x25);
         vehicleAttachCamera(c, (Vehicle *)gm->resolveGhost(c->targetId));
         c->dist = c->sentAngles.x;
         c->azimuth = c->sentAngles.y;
         c->elevation = c->sentAngles.z;
      }
      c->recorded = false;
      if (mask & 1)
      {
         int id;
         sio->read(4, &id);
         if (id <= 0 || id > 0x3ff)
            vehicleAttachCamera(c, 0);
         else
         {
            Net::GhostManager *gm = (Net::GhostManager *)c->getMgr()->findObject(0x25);
            vehicleAttachCamera(c, (Vehicle *)gm->resolveGhost(id));
         }
      }
      if (mask & 2)
         sio->read(0xc, &c->eyeOffset);
      if (mask & 4)
         sio->read(0xc, &c->speed);
      if (mask & 8)
         sio->read(0xc, &c->accel);
      if (mask & 0x10)
      {
         Point3F angles;
         sio->read(0xc, &angles);
         clampAround(&c->dist, angles.x, 5.0f);
         // 2026-12-06 (190th): retail pushes 0x3db2b8c2 = pi/36 (5 degrees) to the last bit at 0x406a03 and 0x406a17; the draft's literal
         // 0.0872665f gave 0x3db2b8c7 (found when funcdiff stopped masking large immediates). The spelling is a GUESS (0.3): any double
         // expression equal to pi/36 folds to this float (M_PI / 36, 5 * M_PI / 180); no source names it (sources.py: no deg2rad macro in Tribes).
         clampAround(&c->azimuth, angles.y, (float) (M_PI / 36.0));
         clampAround(&c->elevation, angles.z, (float) (M_PI / 36.0));
      }
   }
}

