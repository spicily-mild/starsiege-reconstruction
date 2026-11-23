// Reconstruction (Starsiege-only; partial file p6 of the SimCameraOrbit source, retail 1.000 0x406a30-0x406a6c). All the functions of this part are exact (EXACT in port_file).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x406a30 (GUESS name 0.3): the terrain height under a point (the terrain is the manager's object 8)
bool SimCameraOrbit::terrainHeight(Point3F *pos, float *z)
{
   SimTerrain *terr = (SimTerrain *)manager->findObject(8);
   CollisionSurface surf;
   if (terr && terr->getSurfaceInfo(*(Point2F *)pos, &surf))
   {
      *z = surf.position.z;
      return true;
   }
   return false;
}

