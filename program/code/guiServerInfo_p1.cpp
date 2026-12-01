// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoController, part 1 of guiServerInfo.cpp: retail 0x4fa8c4-0x4fad9f (the constructor and
// onWake: 2 functions) and the data 0x6da280-0x6da3c7 (header literals, the literal, the vtable 0x6da2b0 and the
// Responder vtable 0x6da384). Bounds and layout: guiServerInfo.cpp, guiServerInfo.h.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (C38, in this order)
#include "grdFile.h"
#include "simAction.h"
#include "guiServerInfo.h"

namespace SimGui
{

// 0x4fa8c4
GuiServerInfoController::GuiServerInfoController()
{
   scroll = 0;
   list = 0;
}

// 0x4fa8f0 (slot 44): build the list and show the server's settings
void GuiServerInfoController::onWake()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      scroll = new GuiFancyScrollList;
      scroll->position.set(6, 0x65);
      scroll->extent.set(0x210, 0xbb);
      manager->addObject(scroll);
      addObject(scroll);
      list = new GuiServerInfoList;
      manager->addObject(list);
      list->onWake();
      scroll->setList(list);
      scroll->resize(scroll->position, scroll->extent);
      SimpleText *text = dynamic_cast<SimpleText *>(findControlWithTag(0x22986));
      if (text)
         text->setText(curMission);
      text = dynamic_cast<SimpleText *>(findControlWithTag(0x22987));
      if (text)
         text->setText(SimTagDictionary::getString(manager, teamPlay ? 0x1fc35 : 0x1fc34));
      text = dynamic_cast<SimpleText *>(findControlWithTag(0x22991));
      if (text)
         text->setText(SimTagDictionary::getString(manager, dropInProgress ? 0x1fc08 : 0x1fc09));
      GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22988));
      if (disp)
         disp->setIntValue(0, techLevelLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298e));
      if (disp)
         disp->setIntValue(0, fragLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22990));
      if (disp)
         disp->setIntValue(0, spawnLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298f));
      if (disp)
         disp->setIntValue(0, timeLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22989));
      if (disp)
         disp->setValue(0, combatValueLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298b));
      if (disp)
         disp->setValue(0, massLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298c));
      if (disp)
      {
         disp->setVisible(teamPlay);
         disp->setValue(0, teamMassLimit);   // tag 0x2298c IDSIC_MAX_MASS_PER_TEAM; retail reads 0x6b76b4, which ESCSDelegate::onAdd 0x45e772 fills from $server::TeamMassLimit; was teamCombatValueLimit
      }
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298a));
      if (disp)
      {
         disp->setVisible(teamPlay);
         disp->setValue(0, teamCombatValueLimit);   // tag 0x2298a IDSIC_MAX_COMBAT_VALUE_PER_TEAM (tables/tag_refs_retail.csv); was teamMassLimit (names crossed, 2026-11-30)
      }
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
      if (disp)
      {
         disp->setIntValue(1, maxPlayers);
         PlayerManager *pm = getPM(manager);
         if (pm)
         {
            Vector<SIPlayerRep *> *v = &pm->clients;
            disp->setIntValue(0, v->size());
         }
      }
   }
}

// 0x4fada0..0x4faf37 (the four client handlers and showMissionName) are NOT in this part: waitRoomDelegate_p5 calls them under the placeholder names SimGui::PageB_g::m4fada0 etc. (name_conflicts UNRESOLVED-AFTER-SWAP); they stay delinked until that caller is renamed.

};
