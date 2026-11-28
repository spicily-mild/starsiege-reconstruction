// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextWrap, part 1: retail 0x4ff900-0x4ff944 (onAdd only: onRender 0x4ff944 is DIFF, so it stands in fearGuiTextFormat.cpp; no literals). Layout and names (GUESSES): fearGuiTextFormat_p.h.
// BOUNDS (evidence, textformat 2026-11-27): the Tribes file fearGuiTextFormat.cpp (FGTextFormat) has no retail counterpart; the retail range is THREE
// 1999 files. File A = GuiTextWrap: constructor 0x4ff88c (the only user of vtables 0x6db0a4 / 0x6db1a4; 0x4ff88b ends the swapped guiScoreList.cpp),
// then these eight functions and the nine 8-byte Responder thunks 0x4ffef4-0x4fff34 (vtable-emitting head, C30: not in a part). File B = GuiTextFormat
// 0x4fff3c-0x50037f (fearGuiTextFormat_p2.cpp; its constructor is inline in the IRC file 0x4c28e0). 0x500380 is GuiHiddenButton's (file C).
#include "fearGuiTextFormat_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x4ff900 (slot 13)
bool GuiTextWrap::onAdd()
{
   if (!Parent::onAdd())
      return false;
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   return true;
}

};
