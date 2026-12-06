//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudBase_w16*.cpp (run hudbw16; nothing else includes it): the
// HudMapView class of hudBase_p.h plus the file data of the map tile cache. Names are GUESSES (0.2).
// Evidence (retail 1.000): the 16 background tiles are a 4 x 4 pointer table at 0x6dd778 (stride 4 B per column, 0x10 B per row), each a 256 x 256
// 8 bit GFXBitmap made by GFXBitmap::create(256, 256, 8) with paletteIndex (+0x34 of the bitmap) 0x7bb; 0x6dd7b8/0x6dd7bc hold the terrain's
// height range (min, max) copied from the grid file (+0x38/+0x3c).
//------------------------------------------------------------------------------
#ifndef _HUDBASE_W16_P_H_
#define _HUDBASE_W16_P_H_

#include "hudBase_p.h"
#include <grdFile.h>

namespace SimGui
{
extern GFXBitmap *mapTile[4][4];   // 0x6dd778 (GUESS 0.2: the 16 background tiles; the same table simGuiHudBase_w15_p1.cpp declares in SimGui)
extern GridRange<float> mapHeightRange;   // 0x6dd7b8 (GUESS 0.2: min, max)
extern bool mapRefresh;            // 0x6dd774 (GUESS 0.2)
}
extern Point2F mapViewOffset;      // 0x6b76c0 (PlayerManager_wpma.cpp: the static (-4096, 4096) pair)

#endif
