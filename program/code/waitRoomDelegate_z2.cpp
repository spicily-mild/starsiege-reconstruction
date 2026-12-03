// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part z2 of waitRoomDelegate.cpp: retail 0x53c834-0x53cd00
// (onAdd, onNewContentControl). Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there).
// wd_waitroom 2026-12-03: onNewContentControl matches with (1) the dedicated-session test as an inline bool function (a bool local or
// an if-expression emit a different bool materialisation / an extra stack slot), (2) `char name[256]` declared before the for loop.
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "waitRoomDelegate_p.h"
#include "tVector.h"

namespace SimGui
{
static inline bool isDedicatedSession(SessionObject_g *s) { return !s->flag54 && s->info->mode == 3; }   // (guess name)

// 0x53c834 (slot 13)
bool WaitRoomDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   stopShellMusic();
   Console->evaluate("clientCursorOn();", true);
   GuiLoadDisplay *display = dynamic_cast<GuiLoadDisplay *>(canvas->getContentControl()->findControlWithTag(0x1fccd));
   if (display)
      display->setWaiting(false);
   return true;
}

// 0x53c8c8 (slot 29): the wait room screen became the content control: set up chat, vehicle lab and lists
void WaitRoomDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   SessionObject_g *session = (SessionObject_g *) manager->findObject(0x27c);
   if (isDedicatedSession(session))
   {
      canvas->flag33d = true;
      Console->evaluate("clientCursorOff();", true);
   }
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      chat = new GuiChatRecieve;
      chat->position(8, 0xc);
      manager->addObject((SimObject *) chat);
      Control *log = newGui->findControlWithTag(0x228bd);
      log->addObject((SimObject *) chat);
      chat->onWake();
   }
   Console->evaluate("flushTextureCache();", true);
   Control *content = canvas->getContentControl();
   VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
   PlayerManager *pm = findPlayerManager(manager);
   PlayerRep_g *rep = pm->findClient(manager->getId());
   lab->setLimits(gLimit_6b76a4, gLimit_6b76ac, gLimit_6b76a8, gLimit_6b76b4, gLimit_6b76b0);
   lab->statsValid = true;
   lab->calculateStats();
   if (rep && rep->vehicleData && rep->vehicleExtra)
   {
      lab->setVehicleFromMemory((int)rep->vehicleData, rep->vehicleExtra, true);   // +0xdc is the size
      lab->setSaved(Console->getBoolVariable("$Gui::LoadedSavedVehicle", true));
   }
   else
   {
      const char *name = Console->getVariable("$client::Vehicle");
      Console->setBoolVariable("$Gui::LoadedSavedVehicle", true);
      if (name && *name)
         lab->setVehicleName(name);
   }
   if (!lab->vehicle)
   {
      lab->rebuildAndSelect();
      Console->setBoolVariable("$Gui::LoadedSavedVehicle", true);
   }
   focusControl(0x1fcdb);
   lab->setTeamMode(gFlag_6b76b8);
   GuiButton *cancel = dynamic_cast<GuiButton *>(content->findControlWithTag(0x1fbdd));
   int cancelText = Console->getIntVariable("Gui::WaitRoomCancelText", 0);
   if (cancelText)
   {
      cancel->setText(SimTagDictionary::getString(manager, cancelText));
      if (cancelText == 0x1fd39)
      {
         cancel->position(0xb2, 0x1b6);
         cancel->extent.x = 0x86;
      }
      else
      {
         cancel->position(0xbf, 0x1b6);
         cancel->extent.x = 0x79;
      }
      Control *other = canvas->getContentControl()->findControlWithTag(0x1fcdd);
      other->setVisible(cancelText != 0x1fd39);
   }
   GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(0x1fe49));
   tab->setTabState(findPlayerManager(manager)->flag4d8);
   char name[256];
   for (int i = 0; ; i++)
   {
      sprintf(name, "$Gui::TransportActivateErr%d", i);
      const char *error = Console->getVariable(name);
      if (!error || !*error)
         break;
      Console->setVariable("Dlg::Error", error);
      canvas->onMessage(0, 0x1adb4);
   }
   Console->evaluate("deleteVariables(\"$Gui::TransportActivateErr*\");", true);
   buildLists();
   setHelpTagText(pm->motd);
}

};
