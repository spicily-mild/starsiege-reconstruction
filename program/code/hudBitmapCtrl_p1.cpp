// Reconstruction (partial file p1 of hudBitmapCtrl.cpp, retail 1.000 0x50b36c-0x50b39c: onAdd, setBitmapTag (setBitmapTag added 140th, when hudManager_p.h's stand-in HudHintWin became this class); the constructor 0x50b31c waits for the whole class (C30: with it in this part the relink lays out the vtable from here and fails, tried 140th), loadBitmaps 0x50b39c is at the stop rule). See hudBitmapCtrl.cpp for the bounds and evidence.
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

// 0x50b38c
void HudBitmapCtrl::setBitmapTag(Int32 tag, Int32 i)
{
   bmpTag[i] = tag;
   loadBitmaps();
}

}
