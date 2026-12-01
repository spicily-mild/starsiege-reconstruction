// Reconstruction (retail 1.000), Starsiege-only: part 1 of simGuiPlayerInfoController.cpp (the whole-file draft holds the bounds, the evidence and the
// functions that do not match yet): retail 0x4ee1b4-0x4ee3c0 (onAdd .. fillTeamCombo). Names are GUESSES (simGuiPlayerInfoController_p.h). A part has no constructor, so it emits no vtable.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal of the code (C38)
#include "grdFile.h"
#include "simAction.h"
#include "simGuiPlayerInfoController_p.h"

extern bool teamPlay;            // 0x6b76b8 $server::TeamPlay (PlayerManager.cpp)
extern BYTE allowedTeams;        // 0x6b76bb (PlayerManager.cpp: mask of the teams a player may join)
extern int sub_419414(const char *teamName, SimManager *manager);   // 0x419414 (teamHost_p1.cpp)
extern int sub_4194c4(char team);                                    // 0x4194c4 (1, 2, 4, 8 -> 0..3, else -1)
extern const char *getTeamName(BYTE team, SimManager *manager);      // 0x4193d0

// what 0x4ee510 reads of the vehicle findGhostPlayer returns: +0x210 mode, +0x430 disabled (vehicle_p.h)
struct GhostPlayerView : public SimObject
{
   char pad04c[0x210 - 0x4c];
   int mode;
   char pad214[0x430 - 0x214];
   bool disabled;
};
extern GhostPlayerView *findGhostPlayer(SimGroup *root);   // 0x478cc4 (vehicle_p1.cpp)


namespace SimGui
{

bool GuiPlayerInfoController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

void GuiPlayerInfoController::onRemove()
{
   exportPrefs();
   Parent::onRemove();
}

void GuiPlayerInfoController::onWake()
{
   fillTeamCombo();
   loadFields();
   selectPlayer(manager->getId());
   onMessage(0, 0x226cc);
}

// 0x4ee214: writes the $client variables to playerPrefs.cs unless a recording is played back
void GuiPlayerInfoController::exportPrefs()
{
   StreamClientView *client = (StreamClientView *) manager->findObject(0x27c);
   if (!client || !client->isPlayback())
      Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, 0, 0);
}

// 0x4ee250
void GuiPlayerInfoController::storeFields()
{
   char buf[256];
   Control *content = root->getContentControl();
   GuiComboBox *team = (GuiComboBox *) content->findControlWithTag(0x226cb);
   GuiComboTextList *list = team->getArrayCtrl();
   Console->setIntVariable("$client::Team", sub_419414(list->getSelectedText(), manager));
   ((TextEdit *) content->findControlWithTag(0x226ca))->getText(buf);
   Console->setVariable("$client::Name", buf);
   ((TextEdit *) content->findControlWithTag(0x226cd))->getText(buf);
   Console->setVariable("$client::SquadName", buf);
}

// 0x4ee2f0: the team combo offers the teams the server allows
void GuiPlayerInfoController::fillTeamCombo()
{
   GuiComboBox *combo = (GuiComboBox *) root->getContentControl()->findControlWithTag(0x226cb);
   combo->active = teamPlay;
   GuiComboTextList *list = combo->getArrayCtrl();
   list->clear();
   BYTE mask = !teamPlay ? 0xf : allowedTeams;
   if (mask & 1)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc46));
   if (mask & 2)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc48));
   if (mask & 4)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc47));
   if (mask & 8)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc49));
   list->setSelected(0);
   combo->updateFromArrayCtrl();
}

};
