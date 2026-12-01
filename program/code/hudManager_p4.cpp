// Reconstruction (partial file p4 of the HUD manager file B, Starsiege-only; retail 1.000 0x5094d4-0x509690: onAdd, onRemove, onDeleteNotify, setPlayer; data 0x6dc6f4-0x6dc718). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "simGuiCanvas.h"
#include "hudManager_p.h"
#include "vehicle_p.h"           // Vehicle (+0x514 computerOn, sub_46f0ac); was a stub in hudManager_p.h (W-046)
#include "simTagDictionary.h"

namespace SimGui
{

bool hudChatShowAlways = false;      // 0x6dc6f4 (GUESS 0.2 in simGuiHudChat.cpp, written by hudSetMode; the layout flag of resize)
bool hudChatShowOverride = false;      // 0x6dc6f5

// 0x5094d4 (slot 13)
bool HudManager::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (Console->getBoolVariable("$Gui::NoAutoCreate"))
      return true;
   manager->assignId(this, 0x28b);
   HudMtrSelectPopUp *popup = new HudMtrSelectPopUp;
   manager->addObject(popup);
   addObject(popup);
   show(9);
   HudBitmapCtrl *hint = new HudBitmapCtrl;   // was HudHintWin
   manager->addObject(hint);
   manager->assignId(hint, 0x276);
   addObject(hint);
   hint->hudSlot63(Point2F(0.65f, 0.0f));
   hint->setBitmapTag(0x2712d, 0);
   hint->setBitmapTag(0x2712e, 1);
   hint->shown = false;
   resize(position, extent);
   return true;
}

// 0x5095ec (slot 14)
void HudManager::onRemove()
{
   if (player)
      clearNotify(player);
   player = 0;
   Parent::onRemove();
}

// 0x509614 (slot 18)
void HudManager::onDeleteNotify(SimObject *obj)
{
   Parent::onDeleteNotify(obj);
   if (obj == player)
   {
      removeTemporary();
      player = 0;
   }
}

// 0x509640 (name as tank_p.h): the vehicle the HUD follows; its computer-on state is copied
void HudManager::setVehicle(Vehicle *obj)
{
   if (player)
   {
      clearNotify(player);
      onDeleteNotify(player);
   }
   player = obj;
   if (player)
   {
      computerOn = player->computerOn;
      deleteNotify(player);
   }
}

};
