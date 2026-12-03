// Reconstruction (Starsiege-only; part x2 of the SimCameraFly source, retail 1.000 0x48cda8-0x48cea4; every name is a GUESS, see simCameraFly_p.h).
// loadSae (exact, wb_camfly 2026-12-03). The resource manager lookup is an inline of the 1999 source (GUESS name getResMgr; as dustManager.h notes
// "SimResource::get(manager) inline: findObject(2)->+0x60"): its manager parameter is copied to ebp, the SimObject sits in edi.
#include "simCameraFly_p.h"
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient
#include <string.h>
#include "simAction.h"
#include "actionCoordinator.h"
#include <math.h>
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in hudExtra, placeholder_names.csv; 2026-12-03)

static inline ResourceManager *getResMgr(SimManager *m)
{
   SimObject *o = m->findObject(2);
   return o ? ((ResHolder *)o)->rm : 0;
}
void SimCameraFly::loadSae()
{
   if (!gSaveGame.flag16f0)
   {
      if (!pm)
         return;
      if (pm->isPlayback())
         return;
   }
   if (!bool(sae))
   {
      Resource<SimActionMap> &r = sae;
      ResourceManager *rm = getResMgr(manager);
      r = rm->load("camera.sae", true);
   }
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae);
   }
}

