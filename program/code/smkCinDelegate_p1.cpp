// PART 1 (0x546fd0-0x5470bc: playMovie, onKeyDown, preRender, onAdd; literals 0x6e66eb-0x6e6708) of smkCinDelegate.cpp. Reconstruction (retail 1.000), Starsiege-only: SimGui::SmkCinDelegate, retail 0x546f20-0x5471dc (7 functions, 700 B). File name GUESS (0.4).
// Layout and names: smkCinDelegate_p.h (GUESSES 0.2-0.3). Modelled on introDelegate.cpp (same slots, same shape).
// Bounds (evidence): debriefDelegate.cpp ends at 0x546f20 (its helper set); mapViewDelegate.cpp starts at 0x5471dc with its constructor and names
// 0x5470bc as this class's slot 29. The constructor is the inline one of persistent.cpp's create() (0x52ec7c), which emits the vtable: none here.
// Data: "$Gui::NoAutoCreate" 0x6e66eb, "simCanvas" 0x6e66fe, ends at 0x6e6708 (no ".sae" header literal: no simAction.h include).
// Globals: retail 0x74d85c = gSaveGame.flag16f0, 0x74c2fc = gSaveGame.campaign (0x74c16c + 0x16f0 / + 0x190).
#include "smkCinDelegate_p.h"
#include "FearDynamicDataPlugin_p.h"

extern void stopShellMusic();           // 0x55ac80


// GUESS: 1999 accessors (retail reloads 0x74c2fc at every use, the form of separate inline expansions)
static inline bool gameLoaded() { return gSaveGame.flag16f0; }
static inline Campaign *theCampaign() { return gSaveGame.campaign; }

namespace SimGui
{

// 0x546fd0: unless $Gui::NoAutoCreate, open the movie in the SmackerCtrl (tag 0x23474)
void SmkCinDelegate::playMovie()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *content = canvas->getContentControl();
      SmackerCtrl *smk = dynamic_cast<SmackerCtrl *>(content->findControlWithTag(0x23474));
      smk->stretch = false;
      smk->movieDoneTag = 0x1fbdc;
      smk->open(0x5ad34);
   }
}

// 0x547040 (slot 33): space skips
void SmkCinDelegate::onKeyDown(const Event &event)
{
   if (event.ascii == ' ')
      skipCinematic();
   Parent::onKeyDown(event);
}

// 0x547060 (slot 23)
void SmkCinDelegate::preRender()
{
   if (tabPending)
   {
      canvas->resetMouse();
      canvas->tabNext();
      tabPending = false;
   }
}

// 0x547080 (slot 13)
bool SmkCinDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}


};
