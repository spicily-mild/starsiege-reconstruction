// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, part 4 of optionsDelegate.cpp: retail 0x53a30c-0x53a35c (onAdd, 80 B), data = its two
// literals 0x6e47d8-0x6e47f4 (dword-aligned at both ends). Light header (no simGui headers: they would put ".sae" in front of the data, see optionsDelegate_t.h).
// Cut out of the whole-file draft optionsDelegate.cpp (bounds and evidence there).
#include "optionsDelegate_t.h"

namespace SimGui
{

// 0x53a30c (slot 13)
bool OptionsDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->evaluate("loadPlayerPref();", false);
   return true;
}

};
