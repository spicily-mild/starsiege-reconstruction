// Reconstruction (partial file vd1 of the HudMapView file, Starsiege-only; retail 1.000 0x51157c-0x512190: HudMapView::onAdd, onWake, onRemove,
// resetView, getMouseCursorTag; GUESSES 0.3). 176th: the four functions of vd2 (0x511f34-0x512190) merged in: their literal run 0x6dd991-0x6dda27
// starts in the dword vd1's own run ends in (0x6dd990) and ends in the one ri3 starts in, so one part owns both edges; swaps key DATAEND=6dda24.
// 161st bf_hudbase_b. Loads 12 icon bitmap arrays (mapIcon<Kind>.pba, <Kind>_h = highlighted) and mapIconOor.pba by name, sets attribute bit 0 on every
// bitmap, the two fonts hud_high.pft / hud_low.pft, copies the manager time and rebuilds the icons (0x50e8ec, not written: stand-in rebuildIcons).
#include "code/simGuiHudBase_vd_p.h"
#include "console.h"

namespace SimGui
{

bool HudMapView::onAdd()
{
   if (!Parent::onAdd())
      return false;
   int i;
   extent.set(0x400, 0x400);
   position.set(0, 0);
   iconBma[0] = SimResource::loadByName(manager, "mapIconNav.pba", true);
   for (i = 0; i < iconBma[0]->getCount(); i++)
      iconBma[0]->getBitmap(i)->attribute |= 1;
   iconBma[1] = SimResource::loadByName(manager, "mapIconHerc.pba", true);
   for (i = 0; i < iconBma[1]->getCount(); i++)
      iconBma[1]->getBitmap(i)->attribute |= 1;
   iconBma[2] = SimResource::loadByName(manager, "mapIconTank.pba", true);
   for (i = 0; i < iconBma[2]->getCount(); i++)
      iconBma[2]->getBitmap(i)->attribute |= 1;
   iconBma[4] = SimResource::loadByName(manager, "mapIconFlyer.pba", true);
   for (i = 0; i < iconBma[4]->getCount(); i++)
      iconBma[4]->getBitmap(i)->attribute |= 1;
   iconBma[3] = SimResource::loadByName(manager, "mapIconTurret.pba", true);
   for (i = 0; i < iconBma[3]->getCount(); i++)
      iconBma[3]->getBitmap(i)->attribute |= 1;
   iconBma[5] = SimResource::loadByName(manager, "mapIconDrone.pba", true);
   for (i = 0; i < iconBma[5]->getCount(); i++)
      iconBma[5]->getBitmap(i)->attribute |= 1;
   iconBma[6] = SimResource::loadByName(manager, "mapIconNav_h.pba", true);
   for (i = 0; i < iconBma[6]->getCount(); i++)
      iconBma[6]->getBitmap(i)->attribute |= 1;
   iconBma[7] = SimResource::loadByName(manager, "mapIconHerc_h.pba", true);
   for (i = 0; i < iconBma[7]->getCount(); i++)
      iconBma[7]->getBitmap(i)->attribute |= 1;
   iconBma[8] = SimResource::loadByName(manager, "mapIconTank_h.pba", true);
   for (i = 0; i < iconBma[8]->getCount(); i++)
      iconBma[8]->getBitmap(i)->attribute |= 1;
   iconBma[10] = SimResource::loadByName(manager, "mapIconFlyer_h.pba", true);
   for (i = 0; i < iconBma[10]->getCount(); i++)
      iconBma[10]->getBitmap(i)->attribute |= 1;
   iconBma[9] = SimResource::loadByName(manager, "mapIconTurret_h.pba", true);
   for (i = 0; i < iconBma[9]->getCount(); i++)
      iconBma[9]->getBitmap(i)->attribute |= 1;
   iconBma[11] = SimResource::loadByName(manager, "mapIconDrone_h.pba", true);
   for (i = 0; i < iconBma[11]->getCount(); i++)
      iconBma[11]->getBitmap(i)->attribute |= 1;
   arrowBma = SimResource::loadByName(manager, "mapIconOor.pba", true);
   for (i = 0; i < arrowBma->getCount(); i++)
      arrowBma->getBitmap(i)->attribute |= 1;
   fontLarge = SimResource::loadByName(manager, "hud_high.pft", true);
   fontSmall = SimResource::loadByName(manager, "hud_low.pft", true);
   time20c = manager->getCurrentTime();
   rebuildIcons();
   setUpdate();
   return true;
}

// --- from vd2 (161st bf_hudbase_b; onRemove from simGuiHudBase_m8.cpp, resetView and getMouseCursorTag from simGuiHudBase.cpp) ---
// onWake: the view (zoom, position) comes back from the console variables $Gui::MapView* that onRemove stored, else resetView centres on the first icon with int4c == 0.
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
