// Reconstruction (partial file vd2 of the HudMapView file, Starsiege-only; retail 1.000 0x511f34-0x512190: onWake 0x511f34, onRemove 0x51201c, resetView 0x512078, getMouseCursorTag 0x5120e0; GUESSES 0.3).
// 161st bf_hudbase_b. onRemove from simGuiHudBase_m8.cpp, resetView and getMouseCursorTag from simGuiHudBase.cpp. Includes console.h: emits the Vector<const char*> communals (the lead pins them).
// onWake: the view (zoom, position) comes back from the console variables $Gui::MapView* that onRemove stored, else resetView centres on the first icon with int4c == 0.
#include "code/simGuiHudBase_vd_p.h"
#include "console.h"

namespace SimGui
{

extern float mapZoomTable[8];   // 0x6dd7c0: 0.3, 0.44, 0.66, 1, 1.5, 2.25, 3.375, 5 (simGuiHudBase_x3.cpp)
void projectAndPlace(HudMapView *map);   // 0x50e41c (simGuiHudBase_uh2.cpp)

// 0x511f34 (slot 44)
void HudMapView::onWake()
{
   if (Console->getBoolVariable("$Gui::MapViewPrefSet", false))
   {
      zoom = Console->getIntVariable("$Gui::MapViewZoom", 0);
      if (zoom >= 8)
         zoom = 7;
      if (zoom < 0)
         zoom = 0;
      pixelsPerUnit = mapZoomTable[zoom];
      extent.set((int)(1024.0f * pixelsPerUnit), (int)(1024.0f * pixelsPerUnit));
      projectAndPlace(this);
      position.x = Console->getIntVariable("$Gui::MapViewPosX", 0);
      position.y = Console->getIntVariable("$Gui::MapViewPosY", 0);
   }
   else
      resetView();
   centerInParent();
}

// 0x51201c (slot 14): the view is kept in console variables
void HudMapView::onRemove()
{
   Console->setBoolVariable("$Gui::MapViewPrefSet", true);
   Console->setIntVariable("$Gui::MapViewZoom", zoom);
   Console->setIntVariable("$Gui::MapViewPosX", position.x);
   Console->setIntVariable("$Gui::MapViewPosY", position.y);
   Parent::onRemove();
}

// 0x512078
void HudMapView::resetView()
{
   mapCenter.set(512.0f, 512.0f);
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].int4c == 0)
      {
         mapCenter = icons[i].pos;
         break;
      }
   }
   centerMap();
   dirty = true;
}

// 0x5120e0 (slot 40)
Int32 HudMapView::getMouseCursorTag()
{
   if (dragging)
      return 0x224da;
   switch (hitKind())
   {
   case 0:
      return 0x224d6;
   case 2:
      switch (selIcon->kind)
      {
      case 1:
         return 0x224e5;
      case 2:
         return 0x224e4;
      case 4:
         return 0x224e6;
      case 8:
         return 0x224e7;
      default:
         return 0x224e7;
      }
   case 3:
      return 0x224e3;
   case 6:
      return 0x224e0;
   case 5:
      return 0x224e1;
   case 4:
      return 0x224e2;
   default:
      return 0x224d6;
   }
}

}
