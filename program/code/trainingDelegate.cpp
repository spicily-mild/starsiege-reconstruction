// Reconstruction (retail 1.000), Starsiege-only: SimGui::TrainingDelegate, the training-mission selection screen. Written as ONE file in retail
// address order (0x54a408-0x54aa48); the lead's swaps lines cut it into parts at function starts. File name GUESS (0.6). Layout and names: trainingDelegate_p.h.
// Bounds (evidence, decided from the code and the data): the file starts with the constructor 0x54a408 (first vtable user of SimGui::TrainingDelegate; the
// 76-byte 0x54a3bc before it is TrainingMission's constructor, a struct initialiser of the data-block registry, and the Responder thunk before that
// closes inputConfigDelegate.cpp) and its data starts at 0x6e6c5f ("$Gui::MainMenuTab"); the file ends with the Vector<TrainingMission *> triple
// (0x54a95c destructor, 0x54a98c constructor, 0x54a9a8 setSize) and the 8-byte Responder thunk 0x54aa40 (into vfunc_32 0x54a744, emitted with
// the vtable 0x6e6d60 / Responder table 0x6e6dec). 0x54aa48 is SimGui::TheTeamDelegate's file.
// The screen: lists the TrainingMission blocks that the training campaign script defines (flushSearchPath("training"), loadCampaign with the
// training flag), shows the selected mission's picture, and starts the mission when the play button (tag 0x1fbe0) is hit.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "trainingDelegate_p.h"

namespace SimGui
{

// 0x54a408 (C30: emits the vtable and the Responder thunk)
TrainingDelegate::TrainingDelegate()
   : missions(5)
{
   canvas = 0;
}

// 0x54a44c (slot 29): the screen becomes the content control: music, cursor on, space and m unbound, mission list filled
void TrainingDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   startShellMusic();
   Console->setIntVariable("$Gui::MainMenuTab", 0x22ab1);
   Console->evaluate("clientCursorOn();", true, 0, 0);
   Console->evaluate("unbind(keyboard, make, space);", true, 0, 0);
   Console->evaluate("unbind(keyboard, make, m);", true, 0, 0);
   fillList();
}

// 0x54a4b0 (slot 13)
bool TrainingDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x54a4ec: the play button is active when a mission is selected
void TrainingDelegate::updatePlayButton()
{
   GuiButton *button = dynamic_cast<GuiButton *>(canvas->getContentControl()->findControlWithTag(0x1fbe0));
   GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x223bc));
   int selected = list->getSelectedIndex();
   if ((selected >= 0) != button->active)
   {
      button->active = selected >= 0;
      button->setUpdate();
   }
}

// 0x54a58c: show the picture of the selected mission
void TrainingDelegate::showPicture()
{
   GuiBitmapCtrl *picture = dynamic_cast<GuiBitmapCtrl *>(canvas->getContentControl()->findControlWithTag(0x223bd));
   GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x223bc));
   int selected = list->getSelectedIndex();
   if (selected < 0)
      selected = 0;
   if (selected >= missions.size())
      selected = 0;
   if (missions.size() != 0)
      picture->setBitmap(missions[selected]->bmp);
}

// 0x54a628: start the selected mission with the player's vehicle and the squad mates the mission names
void TrainingDelegate::startMission()
{
   int selected = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x223bc))->getSelectedIndex();
   TrainingMission *mission = missions[selected];
   gSaveGame.campaign->curMission = mission->name;
   Console->setVariable("$Gui::LastTrainingMission", mission->desc);
   Console->printf("loading mission: %s", gSaveGame.campaign->curMission);
   Console->setVariable("$temp", gSaveGame.campaign->curMission);
   Console->evaluate("exec($temp);", true, 0, 0);
   missionBriefLoad();
   gSaveGame.loadSlotFile(manager, 0, mission->playerVeh);
   for (int i = 0; i < 3; i++)
   {
      if (mission->squadMate[i] && *mission->squadMate[i] && mission->squadMateVeh[i] && *mission->squadMateVeh[i])
      {
         gSaveGame.selectPilotByName(i + 1, mission->squadMate[i]);
         gSaveGame.loadSlotFile(manager, i + 1, mission->squadMateVeh[i]);
      }
   }
   startSingleGame();
}

// 0x54a744 (slot 32, the Responder::onMessage override)
DWORD TrainingDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x1fbe0:
      startMission();
      return 0;
   case 0x223bc:
      showPicture();
      break;
   case 0x186ad:
      gSaveGame2.clear();
      gSaveGame.clear();
      datRegistry.deleteList(7);
      missionBriefFlush();
      break;
   }
   updatePlayButton();
   return Responder::onMessage(sender, msg);
}

// 0x54a7bc: load the training campaign's missions, list them and select the one played last (the next one when it was completed)
void TrainingDelegate::fillList()
{
   const char *last = Console->getVariable("$Gui::LastTrainingMission");
   bool completed = gSaveGame.flag16f0 && gSaveGame.campaign->flagfe80 && stricmp(Console->evaluate("TRMissionObjStatus();", true, 0, 0), "ALL_COMPLETED") == 0;
   missionBriefFlush();
   datRegistry.deleteAll();
   flushSearchPath("training");
   gSaveGame.loadCampaign("", SimTagDictionary::getString(0x1fe79), "", "", "", true);
   int i;
   Vector<DatEntry> &entries = datRegistry.lists[7];
   for (i = 0; i < entries.size(); i++)
   {
      TrainingMission *mission = (TrainingMission *) entries[i].object;   // spilled to the stack in retail (no register left): the const T & of push_back
      missions.push_back(mission);
   }
   GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x223bc));
   for (i = 0; i < missions.size(); i++)
      list->addEntry(missions[i]->desc);
   int selected = 0;
   if (last && *last)
   {
      selected = list->findEntry(last);
      if (completed)
         selected++;
      if (selected >= list->getNumEntries())
         selected = 0;
   }
   if (selected < 0)
      selected = 0;
   list->setSelected(selected);
   list->enumerate = true;
   showPicture();
   updatePlayButton();
}

};
