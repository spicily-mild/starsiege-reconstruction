// Reconstruction (partial file p1 of the HudMapView file, Starsiege-only; retail 1.000 0x512a88-0x512b64: the shutdown helper that frees the 16 map tiles,
// GUESS 0.2; named shutdownD (guess) after the caller netStats_p3.cpp; run hudbw16, FIRST DRAFT). Bounds: 0x512a64-0x512a88 is the end of m7 (inspectWrite 0x512a80), 0x512b64 starts m7q (terrainHeightAt); the hole holds
// one function and no data of its own. If the first tile exists, each of the 4 x 4 tiles (column-major walk of the table at 0x6dd778) is deleted (the inline
// ~GFXBitmap: palette freed, bits freed when the bitmap owns them) and its slot cleared. esMain comments call the function a shutdown helper.
#include "hudBase_w16_p.h"

namespace SimGui
{
}

void shutdownD()
{
   if (SimGui::mapTile[0][0])
   {
      for (int x = 0; x < 4; x++)
         for (int y = 0; y < 4; y++)
         {
            delete SimGui::mapTile[y][x];
            SimGui::mapTile[y][x] = 0;
         }
   }
}
