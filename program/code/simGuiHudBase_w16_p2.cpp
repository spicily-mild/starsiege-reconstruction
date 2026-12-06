// Reconstruction (partial file p2 of the HudMapView file, Starsiege-only; retail 1.000 0x512b94-0x5132cc: flushMapView (GUESS 0.2, the name PlayerManager_p.h gives
// it), run hudbw16, FIRST DRAFT). Bounds: 0x512b64-0x512b94 is m7q (terrainHeightAt), 0x5132cc starts the next file's code (hudComboBox); the long double constant
// 1/15, the floats 2048, 8, 32 and 0.25 follow the function in retail's code stream. Data: the literals 0x6ddb21-0x6ddb98 (the printf format, five console names, two
// empty values).
// STATE (first draft, not exact; 40.6% funcdiff, 1,696 B against 1,848 B): the structure matches (4 x 4 loops, 4 corner samples, the 5 x 5 interpolation, the byte
// write). Open: (1) retail keeps the tile-creation loop counters in esi/ebx/edi, mine are on the stack; (2) retail builds each Point2F argument as a temporary
// and copies it into the argument slot (mine builds it in place: a named Point2F, a by-value inline builder and an inline wrapper were tried, none gave the
// retail pair of copies); (3) the PlayerManager cast result at +8 is kept in retail as a local (unused); (4) the Point2F offset is copied twice in retail
// before the printf.
// Reading: builds the 16 background tiles of the map once (256 x 256 8 bit bitmaps, palette 0x7bb), then, from the terrain's height field (the manager's object 8),
// shades every tile: the height is sampled at 4 corners of each 32 unit cell, interpolated (four lerps of 0.25 steps in both directions, 5 x 5 values) and mapped to a
// byte (height - min) / ((max - min) / 15) - 20. The tile pitch is 2048 units around the corner (-4096, 4096) (0x6b76c0), 8 units per pixel. Afterwards the view
// preferences are cleared ($Gui::MapViewPrefSet 0; zoom and pos console variables set to the empty string) and the refresh flag is set. If there is no terrain only
// $Gui::RebuildMap is read.
#include "hudBase_w16_p.h"
#include "simGame.h"
#include "simTerrain.h"
#include "console.h"
#include <grdFile.h>
#include "PlayerManager.h"

namespace SimGui
{
float terrainHeightAt(SimTerrain *t, Point2F pos);   // 0x512b64 (simGuiHudBase_m7q.cpp)
}

static inline void lerp4(float &a, float &b1, float &b2, float &b3, float &e)
{
   float d = (e - a) * 0.25f;
   b1 = d + a;
   b2 = d + b1;
   b3 = d + b2;
}

void flushMapView()
{
   GFXBitmap **pa;
   if (!SimGui::mapTile[0][0])
   {
      pa = &SimGui::mapTile[0][0];
      for (int x = 0; x < 4; x++)
      {
         GFXBitmap **p = pa;
         for (int y = 0; y < 4; y++)
         {
            GFXBitmap *bm = GFXBitmap::create(256, 256, 8);
            *p = bm;
            bm->paletteIndex = 0x7bb;
            p += 4;
         }
         pa++;
      }
   }
   SimManager *mgr = SimGame::get()->getManager(SimGame::WorldType(2));
   PlayerManager *pm = dynamic_cast<PlayerManager *>(mgr->findObject(0x273));
   Point2F off = mapViewOffset;
   Console->printf("Building map: %f, %f", off.x, off.y);
   SimTerrain *ted = dynamic_cast<SimTerrain *>(mgr->findObject(8));
   if (!ted)
   {
      Console->getBoolVariable("$Gui::RebuildMap", true);
      return;
   }
   GridFile *file = ted->getGridFile();
   SimGui::mapHeightRange = file->getHeightRange();
   float scale = (SimGui::mapHeightRange.fMax - SimGui::mapHeightRange.fMin) * (1.0L / 15);
   pa = &SimGui::mapTile[0][0];
   for (int a = 0; a < 4; a++)
   {
      GFXBitmap **pb = pa;
      for (int b = 0; b < 4; b++)
      {
         GFXBitmap **pc = pb;
         for (int c = 0; c < 256; c += 4)
         {
            GFXBitmap **pd = pc;
            for (int d = 0; d < 256; d += 4)
            {
               float h[5][5];
               float x = b * 2048.0f + off.x + d * 8.0f;
               float y = off.y - a * 2048.0f - c * 8.0f;
               h[0][0] = SimGui::terrainHeightAt(ted, Point2F(x, y));
               h[4][0] = SimGui::terrainHeightAt(ted, Point2F(x, y - 32.0f));
               h[0][4] = SimGui::terrainHeightAt(ted, Point2F(x + 32.0f, y));
               h[4][4] = SimGui::terrainHeightAt(ted, Point2F(x + 32.0f, y - 32.0f));
               lerp4(h[0][0], h[0][1], h[0][2], h[0][3], h[0][4]);
               lerp4(h[0][0], h[1][0], h[2][0], h[3][0], h[4][0]);
               lerp4(h[0][4], h[1][4], h[2][4], h[3][4], h[4][4]);
               lerp4(h[4][0], h[4][1], h[4][2], h[4][3], h[4][4]);
               for (int r = 1; r < 4; r++)
                  lerp4(h[r][0], h[r][1], h[r][2], h[r][3], h[r][4]);
               float *row = &h[0][0];
               for (int r = 0; r < 4; r++)
               {
                  float *q = row;
                  for (int k = 0; k < 4; k++)
                  {
                     (*pd)->pBits[d + k + (c + r) * 256] = (char)((int)((*q - SimGui::mapHeightRange.fMin) / scale) - 0x14);
                     q++;
                  }
                  row += 5;
               }
            }
         }
         pb++;
      }
      pa += 4;
   }
   Console->setBoolVariable("$Gui::MapViewPrefSet", false);
   Console->setVariable("$Gui::MapViewZoom", "");
   Console->setVariable("$Gui::MapViewPoxX", "");
   Console->setVariable("$Gui::MapViewPoxY", "");
   SimGui::mapRefresh = true;
}
