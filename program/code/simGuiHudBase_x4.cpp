// Reconstruction (partial file x4 of the HudMapView file, Starsiege-only; retail 1.000 0x50e0c8-0x50e154 maskAt, GUESS 0.2; DIFF 96.8% try_func.py strict).
// Retail reads the stack arguments from memory ([ebp+8] is the x tested against width, [ebp+0xc] the y), so the DEFINITION names the third
// parameter y and the fourth x (header declares (x, y): the names are swapped, types equal). Address-taken px/py keep them in memory (C79).
// Left: retail compares y against 0 straight from memory (`cmp [ebp+0xc],0`) and loads x once into eax; ours loads y into eax and tests it.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50e0c8 (GUESS 0.2)
bool HudMapView::maskAt(HudMapMask *m, int rot, int y, int x)
{
   if (x < 0 || y < 0 || x >= m->width || y >= m->height)
      return false;
   int *px = &x;   // (unused, C79)
   int *py = &y;
   int i;
   switch (rot)
   {
      case 1:
         i = (m->width - x) + y * m->stride - 1;
         break;
      case 2:
         i = (m->height - y - 1) * m->stride + x;
         break;
      case 3:
         i = (m->width - x) + (m->height - y - 1) * m->stride - 1;
         break;
      default:
         i = y * m->stride + x;
         break;
   }
   if (m->bits[i])
      return true;
   return false;
}

}
