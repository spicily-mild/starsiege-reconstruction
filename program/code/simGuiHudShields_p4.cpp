// Reconstruction (partial file of the HudMtrShields file, retail 1.000 0x51a98c-0x51ac84). Cut from recon/program/code/simGuiHudShields.cpp (the work draft with the evidence).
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

// 0x51a98c (slot 65)
void HudMtrShields::hudSlot65(int a)
{
   dirty = true;
   HudMtrCtrl::hudSlot65(a);
}

// 0x51a99c (slot 30)
void HudMtrShields::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudSlot77())
   {
      if (mtrInt204 == 1)
         drawCentre(sfc, offset);
      else
         drawEdge(sfc, offset);
      return;
   }
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   if (!mtrFlag1e8 || !target)
      return;
   float focus = shield()->getFocus();
   float rotation = shield()->getRotation();
   float level = shield()->getLevelFraction();
   dirty |= !(shieldNear(focus, last[0]) && shieldNear(rotation, last[1]));
   dirty |= !(level == last[2] || (level != 0.0f && last[2] != 0.0f));
   last[0] = focus;
   last[1] = rotation;
   last[2] = level;
   Resource<GFXBitmap> *br;
   if (mtrState & 2)
      br = &resourceSets[hudMode].res3;
   else
      br = &resourceSets[hudMode].res1;
   GFXBitmap *bmp = *br;
   if (dirty)
   {
      makeShade(focus, rotation);
      makeLabels(focus, rotation);
      const GFXBitmap *tex = bmp;
      sfc->setTextureMap(tex);
      sfc->flushTexture(tex, true);
      sfc->setTextureMap(tex);
   }
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setConstantAlpha(0.7f);
   sfc->drawBitmap2d(bmp, &offset, GFX_FLIP_NONE);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   ShieldState *sh = shield();
   bool show = sh->mod.def != 0 && static_cast<ShieldModulatorView *>(&sh->mod)->disabled() == 0;
   if (show)
      drawLabels(sfc, offset);
   drawGauge(sfc, offset, level);
}

}; // namespace SimGui
