// Reconstruction (retail 1.000, Starsiege-only; class run `spmain2` 2026-11-30), PART 2 of spMainDelegate.cpp: retail 0x53f520-0x53feb4 (startSingleGame .. noteMissionPlanet); the rest of the file waits (selectTab, tallyPilotVehicles, onNewContentControl, onDialogPush are not exact; ctor with the vtable)
// Reconstruction (retail 1.000), Starsiege-only: SimGui::SPMainDelegate, the delegate of the single-player main screen (tabs, "start
// mission" flow). Names are GUESSES 0.3-0.4 (RTTI "SimGui::SPMainDelegate" verified; no Tribes file; the strings are the $Gui:: / $server::
// variables of the script side).
// Bounds (evidence, decided from the code and the data):
//  * code starts at 0x53f2ec (constructor, first vtable user). 0x53f1f8-0x53f2ec is the swapped helperSet_53f1f8.cpp (Timer helpers: another
//    file). It ends with the Responder thunk 0x54081c (8 B: add eax,-0x4c / jmp 0x53f828, slot 14 of the Responder table 0x6e5e5c), i.e. at
//    0x540824. 0x540824 is IntroDelegate::onMessage (0x6e5ea0 starts its own data: ".sae" copy, so another translation unit).
//  * data 0x6e58f4-0x6e5ea0: two initialised ints (1, 1: 0x6e58f4 / 0x6e58f8), the two-entry tab array (0x22efd, 0x22f61; selectTab), the
//    header literals ".sae" ".dtb" ".dtf" (simAction.h / grdBlock.h / grdFile.h default arguments, C38), the literals in code order up to
//    ");" of guiLoad("MainMenu.gui"); at 0x6e5dc2, the RTTI words (0x6e5dc8), the vtable 0x6e5dd0 and the Responder table 0x6e5e5c (ends 0x6e5e9c).
//  * the 17 functions of the brief; 0x53fdf4 / 0x53fe7c / 0x53feb4 (plain functions: inventory name registration, "tech level seen" book-keeping,
//    tally of the pilots' vehicles) belong to the file by reference order: they sit between the vtable functions 0x53fde8 and 0x5400a0.
#include "spMainDelegate_p.h"

// other files' functions (retail addresses; names GUESSES 0.2-0.3, as the other delegate files)
extern void startShellMusic();          // 0x55ac00
extern void stopShellMusic();           // 0x55ac80
extern void shellMusicDuck(bool on);    // 0x55ad70 (guiMisBriefController_p.h)
extern void setMusicList(const char *list);   // 0x460e10 (GUESS 0.3)
namespace SimGui { void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager_p.h, GUESS 0.3; was setMenuMode, GUESS 0.2: the swapped hudManager_p3 defines it under this name)
extern int isDemoPlaying(SimManager *mgr);    // 0x45bbb8 (GUESS 0.2)
extern void stopDemo();                       // 0x45c3d0 (GUESS 0.2)
extern void scanXFlush();                     // 0x52cb48 (FearDynamicDataPlugin_p.h)
extern void encyclopediaFlush();              // 0x552608
extern void missionBriefFlush();              // 0x552b34
extern void missionBriefLoad();               // 0x5529fc
extern void scanXLoad(const char *fileName);  // 0x52c550
extern void encyclopediaLoad(const char *fileName);   // 0x55204c
extern void clearObject3();   // 0x4022d4 (netStats_p4.cpp, swapped; was dismissLoading_4022d4 of recruitDelegate_p.h)
extern TallyVehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0 (retail name)
extern TallyVehDef *findVehicleDefinition(int id);    // 0x4670c0 (GUESS 0.4; the id of the definition is not taken here: eax is not set before the call)
extern TallyComp *findComponent(int id);              // 0x4192a8 (GUESS 0.2)
extern void setCanvasPalette(Canvas *canvas, Resource<GFXPalette> &pal);   // 0x4e1334 (GUESS 0.2: SimWorld::setPalette with the GUI::NoPalTrans variable; GuiPaletteCtrl region)
extern int sub_419414(const char *teamName, SimManager *manager);   // 0x419414 (teamHost_p1.cpp, swapped: team bit of a team name, GUESS 0.3; was teamBitFromName, GUESS 0.2)

namespace SimGui
{

extern int gFlag6e58f4;            // 0x6e58f4 (GUESS 0.1: set to 1 by startSingleGame / leave, 0x6e58f8 cleared by onMessage 0x2302c)
extern int gFlag6e58f8;            // 0x6e58f8

// 0x53f520: build the loopback server for the single-player mission and connect to it
void startSingleGame()
{
   Console->evaluate("allowVehicle(\"all\", true);", false);
   Console->evaluate("allowComponent(\"all\", true);", false);
   Console->evaluate("allowWeapon(\"all\", true);", false);
   Console->setIntVariable("$server::TechLevelLimit", 0);
   Console->setIntVariable("$server::FragLimit", 0);
   Console->setIntVariable("$server::TimeLimit", 0);
   Console->setIntVariable("$server::MassLimit", 0);
   Console->setIntVariable("$server::TeamMassLimit", 0);
   Console->setIntVariable("$server::CombatValueLimit", 0);
   Console->setIntVariable("$server::TeamCombatValueLimit", 0);
   Console->setVariable("$server::Password", "");
   Console->setBoolVariable("$server::DropInProgress", true);
   Console->setBoolVariable("$server::AllowTeamRed", true);
   Console->setBoolVariable("$server::AllowTeamBlue", true);
   Console->setBoolVariable("$server::AllowTeamYellow", true);
   Console->setBoolVariable("$server::AllowTeamPurple", true);
   Console->setBoolVariable("$server::TeamPlay", true);
   int team = sub_419414(gSaveGame.campaign->playerTeam, 0);
   Console->setIntVariable("$client::Team", team);
   Console->setVariable("$client::Name", gSaveGame.pilot.name ? gSaveGame.pilot.name : "");
   Console->setVariable("$client::SquadName", gSaveGame.str16ec ? gSaveGame.str16ec : "");
   Console->getBoolVariable("$client::autoDrop", true);
   Console->setVariable("$client::Vehicle", "");
   Console->evaluate("guiLoad(\"Loading.gui\");", true);
   clearObject3();
   SimGui::hudSetMode(false, false);
   gFlag6e58f4 = 1;
   gSaveGame2 = gSaveGame;
   Console->setVariable("$Gui::OnSimExit", "deleteServer();");
   Console->evaluate("newServer();", false);
   Console->evaluate("focusServer();", false);
   Console->evaluate("initializeServer();", false);
   SimManager *server = SimGame::get()->getManager(SimGame::SERVER);
   Console->evaluate("newObject( serverDelegate, ESCSDelegate, true, \"LOOPBACK\", 0);", false);
   ESCSDelegate *delegate = dynamic_cast<ESCSDelegate *>(server->findObject("serverDelegate"));
   Console->evaluate("newObject( \"\", ChatDispatcher);", false);
   Console->evaluatef("loadMission(%s);", gSaveGame.campaign->curMission);
   Console->evaluate("focusClient();", false);
   Console->evaluate("connect(LOOPBACK);", true);
}

// 0x53f828 (slot 32, the Responder::onMessage override): the buttons of the single-player main screen
DWORD SPMainDelegate::onMessage(SimObject *sender, DWORD msg)
{
   Control *ctrl;
   ActiveCtrl *button;
   switch (msg)
   {
   case 0x1fd0e:
      Console->setBoolVariable("$Gui::LoadGame", false);
      shellMusicDuck(false);
      canvas->onMessage(0, 0x186b9);
      break;
   case 0x23029:
      selectTab(0x22f61);
      button = dynamic_cast<ActiveCtrl *>(canvas->getContentControl()->findControlWithTag(0x23281));
      if (button)
         button->onAction();
      break;
   case 0x2302a:
      selectTab(0x22f61);
      ctrl = canvas->getContentControl()->findControlWithTag(0x22f61);
      if (ctrl)
         ((Responder *) ctrl)->onMessage(this, 0x2329c);
      ctrl = canvas->getContentControl()->findControlWithTag(0x23281);
      ctrl->messageSiblings(3);
      ((Responder *) ctrl)->onMessage(0, 3);
      shellMusicDuck(false);
      ctrl = canvas->getContentControl()->findControlWithTag(0x2308f);
      if (ctrl)
         ctrl->setVisible(false);
      break;
   case 0x2302c:
      {
      selectTab(0x22efd);
      Control *tabA = canvas->getContentControl()->findControlWithTag(0x2308e);
      gFlag6e58f8 = 0;
      if (tabA)
         tabA->setVisible(true);
      Control *tabB = canvas->getContentControl()->findControlWithTag(0x2308f);
      if (tabB)
         tabB->setVisible(true);
      }
      break;
   case 0x2308e:
      {
      for (int i = 0; i < 4; i++)
      {
         if (gSaveGame.current[i] && gSaveGame.blobs[i].size == 0)
         {
            Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, 0x1fe94));
            canvas->onMessage(this, 0x1adc0);
            return 0;
         }
         if (gSaveGame.blobs[i].size != 0 && !gSaveGame.current[i])
         {
            Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, 0x1fee2));
            canvas->onMessage(this, 0x1adc0);
            return 0;
         }
      }
      if (Console->getBoolVariable("$Pref::PromptToRecord", false))
         Console->evaluate("GuiPushDialog(simCanvas, \"SPRecord.dlg\");", false);
      else
      {
         shellMusicDuck(true);
         startSingleGame();
      }
      return 0;
      }
   case 0x186ad:
      SimGui::hudSetMode(false, false);
      if (gSaveGame.initialized)
      {
         Console->setBoolVariable("$Gui::ExitDlgSet", true);
         canvas->onMessage(this, 0x1adbf);
      }
      else
      {
         shellMusicDuck(false);
         leave();
      }
      return 0;
   case 0x186b8:
      shellMusicDuck(false);
      break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x53fb3c: start the cinematic that precedes the next mission, or go on to the screen the campaign state asks for
void playIntroCinematic(SimManager *manager, Canvas *canvas)
{
   setMusicList(gSaveGame.campaign->str0c);
   if (!gSaveGame.campaign->curMission || !*gSaveGame.campaign->curMission)
   {
      if (gSaveGame.campaign->campaignEndSmk && *gSaveGame.campaign->campaignEndSmk)
      {
         stopShellMusic();
         gSaveGame.campaign->cinematicSmk = gSaveGame.campaign->campaignEndSmk;
         canvas->onMessage(0, 0x186be);
      }
      else
         canvas->onMessage(0, 0x186ad);
   }
   else
   {
      if (gSaveGame.campaign->cinematicRec && *gSaveGame.campaign->cinematicRec)
      {
         char path[256];
         SimGui::hudSetMode(true, false);
         SimResource::get(manager)->getFullPath(gSaveGame.campaign->cinematicRec, path);
         stopShellMusic();
         Console->setBoolVariable("$Gui::playingPreDebriefCin", false);
         Console->setVariable("$temp", path);
         Console->evaluate("playDemo($temp);", true);
      }
      else
         canvas->onMessage(0, gSaveGame.campaign->flag30 ? 0x186c3 : 0x186b6);
   }
}

// 0x53fc68 (slot 25): the screen got the delegation: load the campaign's mission data
void SPMainDelegate::onGainDelegation()
{
   Console->evaluate("clientCursorOn();", false);
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false) && gSaveGame.flag16f0)
   {
      char path[256];
      gSaveGame.importVariables();
      Console->printf("loading mission: %s", gSaveGame.campaign->curMission);
      Console->setVariable("$temp", gSaveGame.campaign->curMission);
      Console->evaluate("exec($temp);", true);
      missionBriefLoad();
      if (gSaveGame.flag16f1 && !gSaveGame.blobs[0].data)
      {
         gSaveGame.loadVehicleFiles(manager, 0);
         gSaveGame.flag16f1 = false;
      }
      Console->printf("loading scanX: %s", gSaveGame.campaign->scanX);
      SimResource::get(manager)->getFullPath(gSaveGame.campaign->scanX, path);
      scanXLoad(path);
      SimResource::get(manager)->getFullPath(gSaveGame.campaign->encyclopedia, path);
      Console->printf("loading encyclopedia: %s", gSaveGame.campaign->encyclopedia);
      encyclopediaLoad(path);
      registerMissionName();
      noteMissionPlanet();
   }
}

// 0x53fde8 (slot 24)
void SPMainDelegate::onLoseDelegation()
{
   canvas->setHelpCtrl(0);
}

// 0x53fdf4: the mission's name goes on the list of seen missions unless it is the last one on it
void SPMainDelegate::registerMissionName()
{
   if (lastName())
   {
      if (strcmp(lastName(), gMissionBriefInfo->title) != 0)
         gSaveGame.addInventoryName((SaveGame::Inventory *) gMissionBriefInfo);
   }
   else
      gSaveGame.addInventoryName((SaveGame::Inventory *) gMissionBriefInfo);
}

// 0x53fe7c
void SPMainDelegate::noteMissionPlanet()
{
   const char *old = (const char *) gSaveGame.campaign->intfe84;
   if (old != 0)
   {
      const char *planet = gMissionBriefInfo->planet;
      if (planet != old)
         tallyPilotVehicles(old, planet);
   }
   gSaveGame.campaign->intfe84 = (int) gMissionBriefInfo->planet;
}

}
