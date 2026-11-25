// Reconstruction (partial file of the HudMtrShields file, retail 1.000 0x51ac84-0x51ad48). Cut from recon/program/code/simGuiHudShields.cpp (the work draft with the evidence).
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

// 0x51ac84 (slot 11)
void HudMtrShields::inspectRead(Inspect *insp)
{
   HudMtrCtrl::inspectRead(insp);
   shieldsMade = false;
   makeTables();
   dirty = true;
}

// 0x51aca8 (slot 12)
void HudMtrShields::inspectWrite(Inspect *insp)
{
   HudMtrCtrl::inspectWrite(insp);
}

// 0x51acb0 (slot 13)
bool HudMtrShields::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   label = SimTagDictionary::getString(manager, 0x1fbf8);
   resourceSets[0].size.set(resourceSets[0].res1->width, resourceSets[0].res1->height + 3);
   resourceSets[1].size.set(resourceSets[1].res1->width, resourceSets[1].res1->height);
   makeTables();
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

}; // namespace SimGui
