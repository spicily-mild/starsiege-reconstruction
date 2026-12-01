// Reconstruction (retail 1.000), Starsiege-only: part 2 of simGuiPlayerInfoController.cpp (the whole-file draft holds the bounds, the evidence and the
// functions that do not match yet): retail 0x4ee510-0x4ee6b4 (onMessage .. checkName). Names are GUESSES (simGuiPlayerInfoController_p.h). A part has no constructor, so it emits no vtable.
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

};
