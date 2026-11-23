// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoController, part 3 of guiServerInfo.cpp: retail 0x4fada0-0x4faf37
// (onClientAdded, onClientRemoved, onClientChanged, onVehicleChanged, showMissionName: 5 functions, no literal data). Cut by the lead 2026-11-23
// after waitRoomDelegate_p.h's PageB_g was renamed to this class. Names GUESSES 0.3. Bounds and layout: guiServerInfo.cpp, guiServerInfo.h.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "guiServerInfo.h"

namespace SimGui
{

// 0x4fada0
void GuiServerInfoController::onClientAdded(int id)
{
   if (list)
      list->addClient(id);
   GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
   if (disp)
   {
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         Vector<SIPlayerRep *> *v = &pm->clients;
         disp->setIntValue(0, v->size());
      }
   }
}

// 0x4fae34
void GuiServerInfoController::onClientRemoved(int id)
{
   if (list)
      list->removeClient(id);
   GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
   if (disp)
   {
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         Vector<SIPlayerRep *> *v = &pm->clients;
         disp->setIntValue(0, v->size());
      }
   }
}

// 0x4faec8
void GuiServerInfoController::onClientChanged(int id)
{
   if (list)
      list->updateClient(id);
}

// 0x4faedc
void GuiServerInfoController::onVehicleChanged(int id)
{
   if (list)
      list->updateVehicle(id);
}

// 0x4faef0
void GuiServerInfoController::showMissionName()
{
   SimpleText *text = dynamic_cast<SimpleText *>(findControlWithTag(0x22986));
   if (text)
      text->setText(curMission);
}

};
