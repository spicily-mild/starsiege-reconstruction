// Reconstruction (retail 1.000, Starsiege-only; class run `playerinfoctrl` 2026-11-30). File name GUESS (0.3). The 1999 file of
// SimGui::GuiPlayerInfoController (player name / squad / team dialog), retail 0x4ee184-0x4ee888.
// BOUNDS (evidence): the file starts at the constructor 0x4ee184 (vtable user). The 0x4ee880 thunk (Responder::onMessage, adjusts this by -0x6c
// and jumps to slot 51 0x4ee510) is followed by the helper-set tail 0x4ee888-0x4ee97c (helperSet_4ee888.cpp, in the relink) and
// by the next file's constructor 0x4ee97c (GuiVehCustController). The file's data: the literals from 0x6d8db3 (the export command) to the
// vtable 0x6d8f7c (52 slots, type descriptor pointer 0x6d8f78) and the Responder vtable 0x6d9054, ending at 0x6d9098 (vehCustController.cpp's comment).
// Function names: the vtable overrides carry the base classes' names; the rest are GUESSES (0.3-0.4), see the private header.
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

GuiPlayerInfoController::GuiPlayerInfoController()
{
   dirty = false;
   b1ad = false;
   pending = true;
}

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

// 0x4ee3c0
void GuiPlayerInfoController::loadFields()
{
   Control *content = root->getContentControl();
   Console->evaluate("purgeResources();", false, 0, 0);
   Console->evaluate("loadPlayerPref();", false, 0, 0);
   GuiComboBox *combo = (GuiComboBox *) content->findControlWithTag(0x226cb);
   GuiComboTextList *list = combo->getArrayCtrl();
   int team = Console->getIntVariable("$client::Team", 0);
   if (team & 0xf)
   {
      list->setSelected(sub_4194c4(team));
      combo->updateFromArrayCtrl();
   }
   GuiTextEdit *edit = (GuiTextEdit *) content->findControlWithTag(0x226ca);
   edit->loseFocusMessage = 0x226ca;
   const char *name = Console->getVariable("$client::Name");
   if (name && *name)
      edit->setText(name);
   else
   {
      const char *unknown = SimTagDictionary::getString(manager, 0x1fc77);
      edit->setText(unknown);
      dirty = true;
   }
   edit = (GuiTextEdit *) content->findControlWithTag(0x226cd);
   edit->loseFocusMessage = 0x226cd;
   const char *squad = Console->getVariable("$client::SquadName");
   if (squad && *squad)
      edit->setText(squad);
   else
   {
      const char *unknown = SimTagDictionary::getString(manager, 0x1fc77);
      edit->setText(unknown);
      dirty = true;
   }
}

// 0x4ee510 (slot 51, the Responder::onMessage override): the fields' messages
DWORD GuiPlayerInfoController::onMessage(SimObject *sender, DWORD msg)
{
   root->getContentControl();
   storeFields();
   switch (msg)
   {
      case 0x226ca:
      case 0x226cd:
         dirty = true;
         break;
      case 0x226cb:
      {
         GhostPlayerView *player = findGhostPlayer(manager);
         if (!player || player->mode != 0 || player->disabled)
            dirty = true;
         else
         {
         pending = true;
         Console->setVariable("Dlg::Confirm", "Your vehicle is currently active in the game.  By changing teams, you will be sacrificing your current vehicle and giving the last person to hit you a credit for the kill.\n\n  Do you wish to continue?");
         root->onMessage(0, 0x1adb9);
         }
         break;
      }
   }
   return msg;
}

// 0x4ee5a4
void GuiPlayerInfoController::applyPending(bool apply)
{
   if (pending)
   {
      if (apply)
         dirty = true;
      else
         selectPlayer(manager->getId());
      pending = false;
   }
}

void GuiPlayerInfoController::onPreRender()
{
}

// 0x4ee5d8
void GuiPlayerInfoController::getInfo(PlayerInfoRecord *rec)
{
   storeFields();
   rec->team = Console->getIntVariable("$client::Team", 0);
   const char *name = Console->getVariable("$client::Name");
   strncpy(rec->name, name ? name : "no name", 0x16);
   rec->name[0x16] = 0;
   const char *squad = Console->getVariable("$client::SquadName");
   strncpy(rec->squad, squad ? squad : "no name", 0x16);
   rec->squad[0x16] = 0;
}

void GuiPlayerInfoController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
}

void GuiPlayerInfoController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

// 0x4ee65c: an error string when the name is empty or only blanks
const char *GuiPlayerInfoController::checkName()
{
   char buf[84];
   ((TextEdit *) root->getContentControl()->findControlWithTag(0x226ca))->getText(buf);
   const char *p = buf;
   while (*p && isspace(*p))
      p++;
   if (!*p)
      return SimTagDictionary::getString(manager, 0x1fc78);
   return 0;
}

// 0x4ee6b4
void GuiPlayerInfoController::setEditable(bool locked)
{
   GuiComboBox *combo = (GuiComboBox *) findControlWithTag(0x226cb);
   combo->active = !locked;
   bool on = !locked;
   if (on && !teamPlay)
      combo->active = false;
   combo->setUpdate();
   Control *c = findControlWithTag(0x226ca);
   ((GuiTextEdit *) c)->active = on;
   c->setUpdate();
   c = findControlWithTag(0x226cd);
   ((GuiTextEdit *) c)->active = on;
   c->setUpdate();
}

// 0x4ee74c: shows the own player's record
void GuiPlayerInfoController::selectPlayer(int clientId)
{
   if (clientId == manager->getId())
   {
      SimManager *mgr = manager;
      PlayerManager *pm = dynamic_cast<PlayerManager *>(mgr->findObject(0x273));
      if (pm)
      {
         PlayerManager::PlayerRep *rep = pm->findClient(clientId);
         if (rep)
         {
            GuiTextEdit *edit = (GuiTextEdit *) findControlWithTag(0x226ca);
            if (edit != root->getFirstResponder())
            {
               edit->setText(rep->name);
               edit->setUpdate();
            }
            edit = (GuiTextEdit *) findControlWithTag(0x226cd);
            if (edit != root->getFirstResponder())
            {
               edit->setText(rep->squad);
               edit->setUpdate();
            }
            GuiComboBox *combo = (GuiComboBox *) root->getContentControl()->findControlWithTag(0x226cb);
            if (combo->active)
            {
               GuiComboTextList *list = combo->getArrayCtrl();
               int index = list->findEntry(getTeamName(rep->team, mgr));
               if (index >= 0)
                  list->setSelected(index);
               combo->updateFromArrayCtrl();
            }
         }
      }
   }
}

};
