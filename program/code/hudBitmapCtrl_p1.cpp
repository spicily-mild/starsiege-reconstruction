// Reconstruction (partial file p1 of hudBitmapCtrl.cpp, retail 1.000 0x50b36c-0x50b38c: onAdd only; setBitmapTag 0x50b38c is exact in hudBitmapCtrl.cpp but hudManager_p4.cpp calls it as HudHintWin::addEntry (name conflict, request in the report); the constructor 0x50b31c waits for its class (C30), loadBitmaps 0x50b39c is at the stop rule). See hudBitmapCtrl.cpp for the bounds and evidence.
#include "hudBitmapCtrl_p.h"
#include <g_surfac.h>
#include <string.h>

namespace SimGui
{

// 0x50b36c (slot 13)
bool HudBitmapCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps();
   return true;
}

}
