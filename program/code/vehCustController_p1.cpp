// Reconstruction (retail 1.000), Starsiege-only: part 1 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4eea24 from onAdd, onRemove, onWake and isCampaignGame. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

namespace SimGui
{

// R13 placement workaround (2026-12-03): the 84-byte initialiser of saveEditFieldFocus's local `text` (retail 0x6d9098, the
// file's data start); defined here so it precedes the literals of q1/q2/q3. See vehCustController_p8c.cpp.
struct VccSaveText { char c[81]; };
VccSaveText vccSaveTextInit = { "" };

// 0x4eea24
bool GuiVehCustController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   labInventory.clear();
   if (isCampaignGame())
      vehicleLab_prepare();
   return true;
}

// 0x4eea54
void GuiVehCustController::onRemove()
{
   if (vehicle)
   {
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   vehicle = 0;
   Parent::onRemove();
}

// 0x4eea8c
void GuiVehCustController::onWake()
{
   setPanelVisible(0x22556);
   updatePanel();
   TextWrap *title = dynamic_cast<TextWrap *>(findControlWithTag(0x225a3));
   if (title)
      title->setText(0);
   clearHudPrefs();
}

// 0x4eeae8 (GUESS name): a campaign game is loaded (the lab then limits the components to the campaign's inventory)
bool isCampaignGame()
{
   if (gSaveGame.flag16f0 && gSaveGame.campaign->usePlanetInv)
      return true;
   return false;
}

};
