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
#include "dustManager.h"   // DustManager::get 0x45bbb8 / clearPools 0x45c3d0

// other files' functions (retail addresses; names GUESSES 0.2-0.3, as the other delegate files)
extern void startShellMusic();          // 0x55ac00
extern void stopShellMusic();           // 0x55ac80
extern void shellMusicDuck(bool on);    // 0x55ad70 (guiMisBriefController_p.h)
extern void setMusicList(const char *list);   // 0x460e10 (GUESS 0.3)
namespace SimGui { void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager_p.h, GUESS 0.3; was setMenuMode, GUESS 0.2: the swapped hudManager_p3 defines it under this name)
// was extern int isDemoPlaying(SimManager *) 0x45bbb8 / extern void stopDemo() 0x45c3d0 (stand-ins, 2026-12-04): now DustManager::get / clearPools (dustManager.h)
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

static int gFlag6e58f4 = 1;            // 0x6e58f4 (GUESS 0.1: set to 1 by startSingleGame / leave, 0x6e58f8 cleared by onMessage 0x2302c)
static int gFlag6e58f8 = 1;            // 0x6e58f8

// 0x53f2ec
SPMainDelegate::SPMainDelegate()
{
   canvas = 0;
   curTab = 0;
   tabAnim = 0;
   flag6c = false;
}

// 0x53f338 (slot 13)
bool SPMainDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   lastTime = manager->getCurrentTime();
   Console->setBoolVariable("$Gui::PromptedForRecord", false);
   return true;
}

// 0x53f390 (slot 23): slides the tab bar (control 0x27139) in or out
void SPMainDelegate::preRender()
{
   bool scramble = flag6c;      // (a local: retail loads the byte into al)
   if (!scramble && tabAnim)
   {
      Control *bar = canvas->getContentControl()->findControlWithTag(0x27139);
      if (bar && manager->getCurrentTime() - lastTime > 0.033f)
      {
         lastTime = manager->getCurrentTime();
         if (tabAnim == 2)
         {
            bar->setUpdate();
            bar->position.x -= 16;
            if (bar->position.x < -160)
            {
               bar->position.x = -160;
               tabAnim = 0;
               selectTab(curTab);
            }
         }
         else
         {
            bar->position.x += 16;
            if (bar->position.x > 0)
            {
               bar->position.x = 0;
               tabAnim = 0;
               selectTab(curTab);
            }
            bar->setUpdate();
         }
      }
   }
}

// 0x53f460: show the page of one tab (and hide the other)
void SPMainDelegate::selectTab(int tag)
{
   static int tabTags[2] = { 0x22efd, 0x22f61 };
   Control *content = canvas->getContentControl();
   int old = curTab;
   for (int i = 0; i < 2; i++)
   {
      Control *page = content->findControlWithTag(tabTags[i]);
      if (page)
      {
         int t = tabTags[i];
         if (t == tag)
         {
            curTab = t;
            if (t == old)
            {
               page->setVisible(true);
               return;
            }
            if (old == 0x22efd)
               tabAnim = 1;
            if (curTab == 0x22efd)
               tabAnim = 2;
            page->setVisible(tabAnim == 0);
         }
         else
            page->setVisible(false);
      }
   }
   lastTime = manager->getCurrentTime();
   content->setUpdate();
}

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

// 0x53feb4: a new planet: the pilots in the squad and the vehicles saved for the squad (with their components and weapons) are
// counted into a scratch Inventory, whose maxima go into the player's inventory and the campaign's inventory of that planet
void SPMainDelegate::tallyPilotVehicles(const char *oldPlanet, const char *newPlanet)
{
   SaveGame::Inventory *planet = gSaveGame.campaign->getInventory(newPlanet);
   SaveGame::Inventory tally;
   SaveGame::Inventory *mine = &gSaveGame.inventory;
   tally.clear();
   int i;
   for (i = 0; i < 4; i++)
      if (i != 0 && gSaveGame.current[i])
         planet->d[gSaveGame.findPilotId(gSaveGame.current[i]->name)] = 1;
   for (i = 0; i < 4; i++)
   {
      if (gSaveGame.blobs[i].size > 0 && gSaveGame.blobs[i].data)
      {
         TallyVehicle *veh = loadVehicleFromMemory(gSaveGame.blobs[i].size, gSaveGame.blobs[i].data);
         tally.c[veh->vehicleId]++;
         int n = findVehicleDefinition(0)->slotCount;
         for (int j = 0; j < n; j++)
         {
            TallyComp *comp = findComponent(veh->slots[j]);
            if (comp)
               tally.b[comp->id]++;
         }
         TallyWeaponList sel = veh->weapons->sel;
         for (int k = 0; k < sel.count; k++)
            if (sel.ids[k])
               tally.a[sel.ids[k]]++;
         if (veh)
            delete veh;
      }
   }
   for (i = 0; i < 1024; i++)
      if (mine->b[i] < tally.b[i])
         mine->b[i] = tally.b[i];
   for (i = 0; i < 256; i++)
      if (mine->a[i] < tally.a[i])
         mine->a[i] = tally.a[i];
   for (i = 0; i < 64; i++)
   {
      tally.c[i] -= mine->c[i];
      if (planet->c[i] < tally.c[i])
         planet->c[i] = tally.c[i];
   }
}

// 0x5400a0 (slot 29): a new content screen is shown: music, then the scramble screen (flag6c) gets its palette and buttons for the
// player's race, or the main screen its help text, tab and the pilot's name / rank / tech level
void SPMainDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   startShellMusic();
   if (!newGui)
      return;
   DustManager *dust = DustManager::get(manager);
   if (dust)
      dust->clearPools();
   if (flag6c)
   {
      shellMusicDuck(true);
      bool cybrid = strcmp(gSaveGame.campaign->playerRace, SimTagDictionary::getString(0x1fe2f)) == 0;
      if (newGui->getTag() == 0x186c3)
      {
         BitmapCtrl *bmp = dynamic_cast<BitmapCtrl *>(newGui);
         if (bmp)
            bmp->setBitmap(SimTagDictionary::getString(cybrid ? 0x27191 : 0x27192));
      }
      res = SimResource::loadByTag(manager, cybrid ? 0x2bf32 : 0x2bf33, true);
      setCanvasPalette(canvas, res);
      GuiButton *button = dynamic_cast<GuiButton *>(newGui->findControlWithTag(0x2308e));
      if (button)
         button->setPbaTag(cybrid ? 0x29853 : 0x29851);
      button = dynamic_cast<GuiButton *>(newGui->findControlWithTag(0x223c4));
      if (button)
         button->setPbaTag(cybrid ? 0x29852 : 0x29850);
      return;
   }
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(newGui->findControlWithTag(0x23098));
      if (format)
      {
         GuiSPHelpCtrl *help = new GuiSPHelpCtrl;
         help->setRect(format);
         canvas->setHelpCtrl(help);
      }
   }
   selectTab(0x22f61);
   if (gFlag6e58f4)
   {
      gFlag6e58f4 = 0;
      gFlag6e58f8 = 1;
   }
   newGui->findControlWithTag(0x2308e)->setVisible(gFlag6e58f8 == 0);
   if (gMissionBriefInfo)
   {
      GuiTextWrap *wrap = dynamic_cast<GuiTextWrap *>(newGui->findControlWithTag(0x22f09));
      wrap->setText(gMissionBriefInfo->shortDesc);
      wrap->setHelpTag(0x1fef7);
   }
   canvas->rebuildTabList();
   Control *first = newGui->findControlWithTag(0x2302a);
   if (first)
   {
      canvas->makeFirstResponder(first);
      onMessage(this, 0x2302a);
   }
   BitmapCtrl *face = dynamic_cast<BitmapCtrl *>(newGui->findControlWithTag(0x23029));
   if (face)
      face->setBitmap(gSaveGame.pilot.headMedia);
   GuiButton *back = dynamic_cast<GuiButton *>(newGui->findControlWithTag(0x2302a));
   if (back)
      // retail passes two Point2I by value ((6,7) and (7,4), no ecx load): with setBack(const char *, Point2I, Point2I) in guiButton_p.h (header request) the call is
      // setBack(gSaveGame.str16e8, Point2I(7, 4), Point2I(6, 7)), identical after normalisation; the header's (name, unused, top, left, bottom, right) loads ecx and pushes 4 ints
      back->setBack(gSaveGame.str16e8, 0, 6, 7, 7, 4);
   SimpleText *squad = dynamic_cast<SimpleText *>(newGui->findControlWithTag(0x23095));
   squad->setText(gSaveGame.str16ec);
   TextWrap *nameWrap = dynamic_cast<TextWrap *>(newGui->findControlWithTag(0x23096));
   if (nameWrap)
   {
      nameWrap->position.y = 0x7a;
      nameWrap->extent.y = 0x2a;
      nameWrap->setText(gSaveGame.pilot.name);
      if (nameWrap->extent.y > nameWrap->getMinYExtent())
         nameWrap->position.y += (nameWrap->extent.y - nameWrap->getMinYExtent()) >> 1;
   }
   Control *rank = newGui->findControlWithTag(0x23097);
   if (rank)
      ((SimpleText *) rank)->setText(gSaveGame.pilot.printRank());
   Control *tech = newGui->findControlWithTag(0x2309a);
   if (tech)
   {
      char buf[128];
      sprintf(buf, "%d", gSaveGame.campaign->techLevel);
      ((SimpleText *) tech)->setText(buf);
   }
}

// 0x540634 (slot 27): a dialog was pushed on the scramble screen: lay out its picture for the player's race
void SPMainDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (flag6c)
   {
      bool cybrid = strcmp(gSaveGame.campaign->playerRace, SimTagDictionary::getString(0x1fe2f)) == 0;
      BitmapCtrl *bmp;
      switch (dialogGui->getTag())
      {
      case 0x1adbf:
         bmp = dynamic_cast<BitmapCtrl *>(dialogGui->findControlWithTag(0x223c5));
         if (bmp)
         {
            bmp->position.x = 0xb4;
            bmp->position.y = 0x97;
            bmp->extent.y += 10;
            bmp->setBitmap(SimTagDictionary::getString(cybrid ? 0x27194 : 0x27193));
         }
         break;
      case 0x1adc5:
         bmp = dynamic_cast<BitmapCtrl *>(dialogGui->findControlWithTag(0x223c5));
         if (bmp)
            bmp->setBitmap(SimTagDictionary::getString(cybrid ? 0x271a9 : 0x271a8));
         break;
      }
   }
}

// 0x540758 (slot 28)
Int32 SPMainDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
   case 0x1adc5:
      if (!Console->getBoolVariable("$Gui::PromptedForRecord", false))
      {
         Console->setBoolVariable("$Gui::PromptedForRecord", true);
         startSingleGame();
      }
      break;
   case 0x1adbf:
      if (message == 0x1adb1)
      {
         if (Console->getBoolVariable("$Gui::ExitDlgSet", false))
         {
            Console->setBoolVariable("$Gui::ExitDlgSet", false);
            shellMusicDuck(false);
            leave();
         }
      }
      break;
   }
   return 0;
}

// 0x5407e0 (a member that does not use this: the callers pass the delegate in eax)
void SPMainDelegate::leave()
{
   scanXFlush();
   encyclopediaFlush();
   missionBriefFlush();
   gFlag6e58f4 = 1;
   gSaveGame.clear();
   Console->evaluate("guiLoad(\"MainMenu.gui\");", false);
}

}
