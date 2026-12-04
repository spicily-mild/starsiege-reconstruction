// Reconstruction (partial file vd1 of the HudMapView file, Starsiege-only; retail 1.000 0x51157c-0x511f34: HudMapView::onAdd; GUESSES 0.3).
// 161st bf_hudbase_b. Loads 12 icon bitmap arrays (mapIcon<Kind>.pba, <Kind>_h = highlighted) and mapIconOor.pba by name, sets attribute bit 0 on every
// bitmap, the two fonts hud_high.pft / hud_low.pft, copies the manager time and rebuilds the icons (0x50e8ec, not written: stand-in rebuildIcons).
#include "code/simGuiHudBase_vd_p.h"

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

}
