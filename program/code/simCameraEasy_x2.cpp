// Reconstruction (Starsiege-only; part x2 of the SimCameraEasy source, retail 1.000 0x40b570-: groundZ; draft of wa_cameasy 2026-12-03). Class: simCameraEasy_p.h (names are GUESSES).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "simTerrain.h"

// 0x40b570 (GUESS name 0.3): the terrain height under a point (the terrain is the manager's object 8; as the orbit's terrainHeight)
bool SimCameraEasy::groundZ(Point3F *pos, float *z)
{
   SimTerrain *terr = (SimTerrain *)manager->findObject(8);
   CollisionSurface surf;
   // retail builds the Point2F temporary in place (a named local or a cast of pos compile differently)
   if (terr && terr->getSurfaceInfo(Point2F(pos->x, pos->y), &surf))
   {
      *z = surf.position.z;
      return true;
   }
   return false;
}
