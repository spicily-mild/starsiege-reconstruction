// Reconstruction (retail 1.000, Starsiege-only; class run `spmain2` 2026-11-30), PART 1 of spMainDelegate.cpp: retail 0x53f338-0x53f460 (onAdd, preRender) and the data 0x6e58f4-0x6e5935 (the two flags, the tab array of selectTab, header literals, onAdd literals); the constructor (vtable) and selectTab (DIFF) wait in spMainDelegate.cpp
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

int gFlag6e58f4 = 1;            // 0x6e58f4 (GUESS 0.1: set to 1 by startSingleGame / leave, 0x6e58f8 cleared by onMessage 0x2302c)
int gFlag6e58f8 = 1;
int gTabTags[2] = { 0x22efd, 0x22f61 };   // 0x6e58fc: selectTab's table (0x53f460, DIFF, waits in spMainDelegate.cpp), a file-level array here so the data run is whole            // 0x6e58f8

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

}
