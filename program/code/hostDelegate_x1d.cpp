// Reconstruction (retail 1.000), Starsiege-only: part x1d of the host-game screen file (hostDelegate.cpp): fillGameTypeCombo, updatePreview, 0x533084-0x5331c0 (wb_recruit 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{

// 0x533084: fills the game type combo (deathmatch / team play, as the server prefs allow)
void HostDelegate::fillGameTypeCombo()
{
   ComboBox_hd *combo = (ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc33);
   TextList_hd *list = combo->getArrayCtrl();
   list->clear();
   bool teamPlay = Console->getBoolVariable("$server::AllowTeamPlay", true);
   bool deathmatch = Console->getBoolVariable("$server::AllowDeathmatch", true);
   if (!teamPlay || deathmatch)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc34));
   if (teamPlay)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc35));
   list->setSelected(0);
   combo->updateFromArrayCtrl();
}

// 0x533120: shows the preview bitmap "prev_<mission>.bmp" of the selected mission
void HostDelegate::updatePreview()
{
   Control *content = canvas->getContentControl();
   TextList_hd *list = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b))->getArrayCtrl();
   BitmapCtrl *bmp = (BitmapCtrl *) content->findControlWithTag(0x1fc20);
   const char *mission = list->getSelectedText();
   bmp->setVisible(mission != 0);
   if (mission)
   {
      char name[256] = "prev_";
      strcat(name, mission);
      strcat(name, ".bmp");
      bmp->setBitmap(name);
   }
}

}
