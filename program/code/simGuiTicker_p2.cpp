// Reconstruction (partial file of simGuiTicker.cpp; ticker run 2026-11-26). Retail 1.000 0x4def94-0x4df01c (onAdd, onRemove). Functions cut from the draft simGuiTicker.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "tickerCtrl_p.h"
#include "SaveGame.h"
#include "guiScanXList.h"
#include "inspect.h"
#include <windows.h>

namespace SimGui
{

// 0x4def94 (slot 13)
bool GuiTickerControl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps();
   lastTick = GetTickCount();
   scrollY = 0;
   return true;
}

// 0x4defc4 (slot 14)
void GuiTickerControl::onRemove()
{
   for (int i = 0; i < entries.size(); i++)
   {
      delete entries[i];
   }
   entries.clear();
   Parent::onRemove();
}

};
