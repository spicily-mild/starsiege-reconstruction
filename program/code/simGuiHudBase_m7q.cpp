// Reconstruction (partial file m7q of the HudMapView file, Starsiege-only; retail 1.000 0x512b64-0x512b94: SimTerrain height at a point, 0 off the terrain; an inline SimTerrain member whose this arrives in eax, written as a free function with the terrain first: GUESS 0.2). 152nd run we_hudbase.
#include "hudBase_p.h"
#include "simTerrain.h"

namespace SimGui
{

float terrainHeightAt(SimTerrain *t, Point2F pos)
{
   float h = 0;
   if (t->getSurfaceHeight(pos, &h, true))
      return h;
   return 0;
}

}
