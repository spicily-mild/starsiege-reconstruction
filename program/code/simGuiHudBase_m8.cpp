// Reconstruction (partial file m8 of the HudMapView file, Starsiege-only; retail 1.000 0x51201c-0x512078: onRemove). Written by hand from simGuiHudBase.cpp: it needs console.h
// (Console->setBoolVariable / setIntVariable), which emits the 35 Vector<const char*> communals: the lead pins them before this part can go in (not in the gate). Names GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include "console.h"

namespace SimGui
{

// 0x51201c (slot 14): the view is kept in console variables
void HudMapView::onRemove()
{
   Console->setBoolVariable("$Gui::MapViewPrefSet", true);
   Console->setIntVariable("$Gui::MapViewZoom", zoom);
   Console->setIntVariable("$Gui::MapViewPosX", position.x);
   Console->setIntVariable("$Gui::MapViewPosY", position.y);
   Parent::onRemove();
}

}
