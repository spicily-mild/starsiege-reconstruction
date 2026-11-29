// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadController (work draft of the whole file; swapped parts are cut from it).
// Layout and names: guiSquadController_p.h (all names GUESSES 0.2-0.4).
// Bounds of the 1999 file (evidence, run squadctrl 2026-11-27): it starts with a copy of the Axis/Timer helper set 0x50368c-0x50377f (Timer::getElapsed/reset callers, float
// getters with their literals in the code; compiler output, not written) after the static initialiser 0x50367c that ends the GuiVehIcon file; the first function is the
// constructor 0x503780 (the only user of vtable 0x6db760). The file ends with the last Responder thunk 0x504298 (8 B, `add eax,-0x6c / jmp 0x503fb4`); the next file,
// GuiActionList, starts at 0x5042a0 (compareRows, its first function; recon/program/code/guiActionList*.cpp, swapped). Data: the seven tag tables 0x6db674-0x6db6f7,
// the header literals ".sae" ".dtb" ".dtf" (C38), the literals of the file, the type descriptor 0x6db754, vtable 0x6db760 and Responder vtable 0x6db838 up to 0x6db87b;
// 0x6db87c is the first static of the GuiActionList file.
#include <string.h>
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiSquadController_p.h"
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"

// The header helper set 0x50368c-0x503780 that opens this file (see above), its first code; the shared text helperSet.inl inside a
// namespace of its own (workaround W-054). It was helperSet_50368c.cpp until 2026-11-28: as a file of its own nothing referenced it
// and ILINK32 dropped it (trap 17).
namespace hs50368c {
#include "helperSet.inl"
}

// the control tags of the squad screen (retail 0x6db674-0x6db6f7, in this order; GUESS names)
static int pilotSlotTags[3]    = { 0x23282, 0x23283, 0x23284 };                                  // 0x6db674
static int vehSlotTags[3]      = { 0x23286, 0x23287, 0x23288 };                                  // 0x6db680
static int pilotPanelTags[4]   = { 0x23289, 0x2328a, 0x2328b, 0x23293 };                         // 0x6db68c
static int vehPanelTags[7]     = { 0x2328c, 0x2328d, 0x23291, 0x23294, 0x23295, 0x232a2, 0x232a3 };   // 0x6db69c
static int headTags[4]         = { 0x23281, 0x23282, 0x23283, 0x23284 };                         // 0x6db6b8
static int iconTags[4]         = { 0x23285, 0x23286, 0x23287, 0x23288 };                         // 0x6db6c8
static int allSlotTags[8]      = { 0x23281, 0x23282, 0x23283, 0x23284, 0x23285, 0x23286, 0x23287, 0x23288 };   // 0x6db6d8

namespace SimGui
{

// 0x503780
GuiSquadController::GuiSquadController()
{
   selected = 0;
   vehiclesLeft = 0;
   pilotsOk = 0;
}

// 0x5037b4 (slot 13)
bool GuiSquadController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x5037cc (slot 14)
void GuiSquadController::onRemove()
{
   Parent::onRemove();
}

inline int squadSize()
{
   int n = 0;
   if (gSaveGame.current[1] && gSaveGame.current[1]->flag10)
      n++;
   if (gSaveGame.current[2] && gSaveGame.current[2]->flag10)
      n++;
   if (gSaveGame.current[3] && gSaveGame.current[3]->flag10)
      n++;
   return n;
}

// 0x5037d4 (slot 44)
void GuiSquadController::onWake()
{
   updatePilots();
   updateVehicles();
   vehiclesLeft--;
   if (pilotsOk < squadSize())
      pilotsOk = squadSize();
   int limit = (vehiclesLeft > pilotsOk) ? pilotsOk : vehiclesLeft;
   if (limit > 3)
      limit = 3;
   if (!gSaveGame.campaign->usePlanetInv)
      limit = 3;
   for (int i = 0; i < 3; i++)
   {
      ActiveCtrl *a = dynamic_cast<ActiveCtrl *>(findControlWithTag(pilotSlotTags[i]));
      ActiveCtrl *b = dynamic_cast<ActiveCtrl *>(findControlWithTag(vehSlotTags[i]));
      if (i < limit)
      {
         a->active = true;
         b->active = true;
      }
      else
      {
         a->active = false;
         b->active = false;
      }
   }
   setUpdate();
   selected = 0;
   showPilotPanel(0x23289);
}

// 0x503988
void GuiSquadController::countVehicles()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false) && gSaveGame.campaign->usePlanetInv)
   {
      freeVehicles = 0;
      SaveGame::Inventory *inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
      for (int i = 0; i < 0x40; i++)
      {
         if (inv->c[i] > 0)
            freeVehicles += inv->c[i];
         if (gSaveGame.inventory.c[i] > 0)
            freeVehicles += gSaveGame.inventory.c[i];
      }
      vehiclesLeft = freeVehicles;
      for (int j = 0; j < 4; j++)
         if (gSaveGame.blobs[j].data != 0)
            freeVehicles--;
   }
   else
      freeVehicles = 0x40;
}

// 0x503a34
void GuiSquadController::countPilots()
{
   freePilots = 0;
   pilotsOk = 0;
   SaveGame::Inventory *inv;
   Pilot **p;
   bool noAuto = Console->getBoolVariable("$Gui::NoAutoCreate", false);
   if (!noAuto)
      inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
   gSaveGame.promotePilots();
   for (p = gSaveGame.pilotsA.begin(); p < gSaveGame.pilotsA.end(); p++)
   {
      int id = (*p)->id;
      char ok = (*p)->flag10;
      if (!noAuto && gSaveGame.campaign->usePlanetInv && inv->d[id] == 0)
         ok = 0;
      if (ok)
         pilotsOk++;
      for (int j = 0; j < 4; j++)
      {
         if (gSaveGame.current[j] && id == gSaveGame.current[j]->id)
         {
            ok = 0;
            break;
         }
      }
      if (ok)
         freePilots++;
   }
}

// 0x503b34
void GuiSquadController::showPilotPanel(int tag)
{
   for (int i = 0; i < 4; i++)
   {
      Control *c = findControlWithTag(pilotPanelTags[i]);
      if (c)
         c->setVisible(tag == pilotPanelTags[i]);
   }
   if (tag == 0x2328a)
      updateButtons();
}

// 0x503b88
void GuiSquadController::showVehiclePanel(int tag)
{
   for (int i = 0; i < 7; i++)
   {
      Control *c = findControlWithTag(vehPanelTags[i]);
      if (c)
         c->setVisible(tag == vehPanelTags[i]);
   }
}

// 0x503bc8
void GuiSquadController::updateButtons()
{
   countPilots();
   if (selected >= 1)
   {
      GuiButton *change = dynamic_cast<GuiButton *>(findControlWithTag(0x2329b));
      GuiButton *remove = dynamic_cast<GuiButton *>(findControlWithTag(0x232a7));
      GuiTextWrap *text = dynamic_cast<GuiTextWrap *>(findControlWithTag(0x232a5));
      if (gSaveGame.current[selected] != 0)
      {
         change->setText(SimTagDictionary::getString(manager, 0x1fee5));
         change->active = freePilots > 0;
         remove->setVisible(true);
      }
      else
      {
         change->setText(SimTagDictionary::getString(manager, 0x1fd94));
         remove->setVisible(false);
         if (freePilots > 0)
         {
            change->active = true;
            text->setText(SimTagDictionary::getString(manager, 0x1fe56));
         }
         else
         {
            change->active = false;
            text->setText(SimTagDictionary::getString(manager, 0x1fe7a));
         }
      }
      change->setUpdate();
      remove->setUpdate();
   }
}

// 0x503d40
void GuiSquadController::clearSlot()
{
   showPilotPanel(0x2328a);
   showVehiclePanel(0x232a2);
   gSaveGame.current[selected] = 0;
   updatePilots();
   gSaveGame.initialized = true;
}

// 0x503d7c
void GuiSquadController::updatePilots()
{
   for (int i = 0; i < 4; i++)
   {
      GuiHeadAnimate *head = dynamic_cast<GuiHeadAnimate *>(findControlWithTag(headTags[i]));
      if (head)
      {
         if (gSaveGame.current[i] != 0)
         {
            head->open(gSaveGame.current[i]->headMedia);
            head->setHelpTag(0x1fef1);
         }
         else
         {
            head->open((const char *)NULL);
            head->setHelpTag(0x1ff07);
         }
      }
   }
   updateButtons();
}

// 0x503e10
void GuiSquadController::updateVehicles()
{
   for (int i = 0; i < 4; i++)
   {
      GuiVehIcon *icon = dynamic_cast<GuiVehIcon *>(findControlWithTag(iconTags[i]));
      if (icon)
      {
         if (gSaveGame.blobs[i].size != 0)
         {
            icon->loadVehicle(gSaveGame.blobs[i].size, gSaveGame.blobs[i].data);   // (size, data): SaveGame blob +4 is the size (loadVehicleFromMemory 0x467da0)
            icon->setHelpTag(0x1fef2);
         }
         else
         {
            icon->setVehicle(NULL);
            icon->setHelpTag(0x1ff06);
         }
      }
   }
   countVehicles();
   updateLaunch();
}

// 0x503eb0
void GuiSquadController::updateLaunch()
{
   ActiveCtrl *c;
   TextWrap *text;
   if (gSaveGame.blobs[selected].data != 0)
   {
      c = (ActiveCtrl *)findControlWithTag(0x232a4);
      if (c)
         c->setVisible(true);
      c = (ActiveCtrl *)findControlWithTag(0x232a1);
      if (c)
      {
         c->active = true;
         c->setHelpTag(0x1feff);
      }
   }
   else
   {
      c = (ActiveCtrl *)findControlWithTag(0x232a4);
      c->setVisible(false);
      showVehiclePanel(0x232a3);
      c = (ActiveCtrl *)findControlWithTag(0x232a1);
      text = (TextWrap *)findControlWithTag(0x232a6);
      if (freeVehicles > 0)
      {
         c->active = true;
         c->setHelpTag(0x1feff);
         text->setText(SimTagDictionary::getString(manager, 0x1fe57));
      }
      else
      {
         c->active = false;
         c->setHelpTag(0);
         text->setText(SimTagDictionary::getString(manager, 0x1fe7b));
      }
   }
}

// 0x503fb4 (Responder onMessage)
DWORD GuiSquadController::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x23281:
         selected = 0;
         showPilotPanel(0x23289);
         showVehiclePanel(0x2328c);
         break;
      case 0x23282:
      case 0x23283:
      case 0x23284:
         selected = msg - 0x23281;
         showPilotPanel(0x2328a);
         if (gSaveGame.current[selected])
         {
            showVehiclePanel(0x2328d);
            GuiPilotSummaryCtrl *sum = dynamic_cast<GuiPilotSummaryCtrl *>(findControlWithTag(0x23093));
            sum->showPilot(gSaveGame.current[selected]->name);
         }
         else
            showVehiclePanel(0x232a2);
         break;
      case 0x2329b:
         if (selected == 0)
            return 0;
         countPilots();
         if (freePilots > 0)
         {
            Console->setIntVariable("$Gui::SquadMember", selected);
            root->onMessage(this, 0x186bb);
         }
         return 0;
      case 0x232a7:
         clearSlot();
         break;
      case 0x2329c:
         showPilotPanel(0x23293);
         showVehiclePanel(0x23294);
         break;
      case 0x2329d:
         showPilotPanel(0x23293);
         showVehiclePanel(0x23295);
         break;
      case 0x23285:
      case 0x23286:
      case 0x23287:
      case 0x23288:
         selected = msg - 0x23285;
         showPilotPanel(0x2328b);
         if (gSaveGame.blobs[selected].data)
         {
            ((GuiVehicleSummaryCtrl *)findControlWithTag(0x23094))->showVehicle(selected);
            showVehiclePanel(0x23291);
            findControlWithTag(0x232a4);
         }
         updateLaunch();
         break;
      case 0x232a1:
         Console->setIntVariable("$Gui::SquadMember", selected);
         root->onMessage(this, 0x186bc);
         return 0;
      case 0x232a4:
         gSaveGame.blobs[selected].data = 0;
         gSaveGame.blobs[selected].size = 0;
         updateVehicles();
         gSaveGame.initialized = true;
         break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x504244 (slot 39)
void GuiSquadController::setVisible(bool visible)
{
   for (int i = 0; i < 8; i++)
   {
      Control *c = findControlWithTag(allSlotTags[i]);
      if (c)
         c->setVisible(visible);
   }
   Parent::setVisible(visible);
}

// 0x504284 (slot 43)
void GuiSquadController::onPreRender()
{
}

// 0x504288 (slot 11)
void GuiSquadController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
}

// 0x504290 (slot 12)
void GuiSquadController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

};
