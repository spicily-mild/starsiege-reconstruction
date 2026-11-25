// Reconstruction (partial file of the HudMtrShields file, retail 1.000 0x51a0d0-0x51a4e8). Cut from recon/program/code/simGuiHudShields.cpp (the work draft with the evidence).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrShields file, 0x519350-0x51aed8; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudShields.h. Class run `shields` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrShields constructor 0x519350 (vtable 0x6de344, RTTI 1032 B) and ends with the static
// constructor group 0x51ad48 of the constants array (ShieldConsts consts[2] at 0x72a83c; element constructor 0x51ad68, empty Tri constructor
// retail 0x51ad98), the nine Responder thunks 0x51ad9c-0x51add4 and the 252-byte block of inline functions 0x51addc-0x51aed7 (the same bytes as the
// block 0x5147d0 / 0x51925c of the neighbouring files); AimReticle (0x51aed8) is the next file.
// Data: 0x6de304 three statics (bool, int, float), ".dtb .dtf .sae" (C38 light headers), "%0.0f%%" "70" "%0.0f" "%0.0f", the RTTI/vtable.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHudShields.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "simResource.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

namespace SimGui
{

extern bool shieldsMade;
extern int highlightPos;
extern float needleAngle;

// 0x51a0d0 (GUESS 0.2: the turning needle line; the twin of the radar's drawNeedle, its angle is a static that falls by 0.1 per call)
void HudMtrShields::drawNeedle(GFXSurface *sfc, Point2I off)
{
   Point2F o;
   o.set(0, (float)(shieldConsts[hudMode].width >> 1));
   Point2F p;
   needleAngle -= 0.1f;
   p.x = -sin(needleAngle) * shieldConsts[hudMode].radius;
   p.y = cos(needleAngle) * shieldConsts[hudMode].radius;
   p.x = o.x + p.x;
   p.y = o.y + p.y;
   Point2I a = toScreen(hudMode, p);
   Point2I b = toScreen(hudMode, o);
   a.x += off.x;
   a.y += off.y;
   b.x += off.x;
   b.y += off.y;
   sfc->drawLine2d(&a, &b, 0xf8);
}

// 0x51a208 (GUESS 0.2: rounds to the nearest integer value; not a member)
double roundNearest(float x)
{
   if (floor(x) + 0.5f > x)
      return floor(x);
   return ceil(x);
}

// 0x51a258 (GUESS 0.2: re-makes the colour map `shade` for the shield focus and rotation and paints it into the bitmap res1/res3 from res2)
void HudMtrShields::makeShade(float focus, float rotation)
{
   dirty = false;
   int pos = (int)roundNearest(rotation * 7.63943f) + 1;
   while (pos > 0x30)
      pos -= 0x30;
   while (pos < 1)
      pos += 0x30;
   int a = (int)(focus * 8.0f);
   int b = 0x18 - ((focus > 0.5f) ? (int)((focus - 0.5f) * 8.0f) : 0);
   int c = ((b - a) >> 1) + a;
   Resource<GFXBitmap> *dr;
   if (mtrState & 2)
      dr = &resourceSets[hudMode].res3;
   else
      dr = &resourceSets[hudMode].res1;
   GFXBitmap *dst = *dr;
   GFXBitmap *src = resourceSets[hudMode].res2;
   unsigned char *d = dst->pBits;
   unsigned char *s = src->pBits;
   int skip = src->stride - src->width;
   d += dst->stride * shieldConsts[hudMode].tail[2] + shieldConsts[hudMode].tail[1];
   if (shield()->getLevelFraction() == 0.0f)
   {
      for (int i = 0; i <= 0x30; i++)
         shade[i] = 0xf7;
   }
   else if (focus == 0.0f)
   {
      for (int i = 0; i <= 0x30; i++)
         shade[i] = 0xf4;
   }
   else
   {
      for (int i = 0; i <= 0x30; i++)
      {
         int k = (i - pos) + 1;
         if (k < 1)
            k += 0x30;
         if (k <= a || k > 0x30 - a)
            shade[i] = 0xf6;
         else if (b < k && k <= 0x30 - b)
            shade[i] = 0xf7;
         else if (k <= c || k > 0x30 - c)
            shade[i] = 0xf5;
         else
            shade[i] = 0xf4;
      }
   }
   for (int y = 0; y < src->height; y++)
   {
      unsigned char *dd = d;
      for (int x = 0; x < src->width; x++, dd++, s++)
      {
         if (*s != 0)
            *dd = shade[*s];
      }
      s += skip;
      d += dst->stride;
   }
}

}; // namespace SimGui
