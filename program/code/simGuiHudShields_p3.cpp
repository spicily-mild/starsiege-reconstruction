// Reconstruction (partial file of the HudMtrShields file, retail 1.000 0x51a4e8-0x51a884). Cut from recon/program/code/simGuiHudShields.cpp (the work draft with the evidence).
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

// 0x51a4e8 (GUESS 0.2: the two ends of the pointer line and the two percentage labels for the focus and rotation)
void HudMtrShields::makeLabels(float focus, float rotation)
{
   while (rotation < 0.0f)
      rotation += 6.2831855f;
   while (rotation > 6.283185307179586)
      rotation -= 6.2831855f;
   float cn = cos(rotation);
   float sn = sin(rotation);
   Point2F a;
   a.set(0, (float)(shieldConsts[hudMode].width >> 1));
   Point2F b;
   b.set((float)-shieldConsts[hudMode].radius * sn, (float)shieldConsts[hudMode].radius * cn + a.y);
   lineA = toScreen(hudMode, a);
   lineB = toScreen(hudMode, b);
   int t = shieldConsts[hudMode].tail[0] - (resourceSets[hudMode].res0->getStrWidth("70") >> 1);
   Point2F p;
   p.set((float)-t * sn, (float)t * cn);
   sprintf(text[0], "%0.0f", 49.0f * focus + 50.0f);
   Point2F q;
   q.set(p.x, (float)(shieldConsts[hudMode].width >> 1) + p.y);
   labelA = toScreen(hudMode, q);
   labelA.x -= resourceSets[hudMode].res0->getStrWidth(text[0]) >> 1;
   labelA.y -= (resourceSets[hudMode].res0->getHeight() >> 1) + shieldConsts[hudMode].tail[3];
   sprintf(text[1], "%0.0f", 50.0f - 49.0f * focus);
   q.set(-p.x, -p.y + (float)(shieldConsts[hudMode].width >> 1));
   labelB = toScreen(hudMode, q);
   labelB.x -= resourceSets[hudMode].res0->getStrWidth(text[1]) >> 1;
   labelB.y -= (resourceSets[hudMode].res0->getHeight() >> 1) + shieldConsts[hudMode].tail[3];
}

}; // namespace SimGui
