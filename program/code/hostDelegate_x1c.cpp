// Reconstruction (retail 1.000), Starsiege-only: part x1c of the host-game screen file (hostDelegate.cpp): loadMissionList, resetMissionCycling, 0x5318f4-0x5319b0 (wb_recruit 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{

// 0x5318f4: fills the mission combo with the Multiplayer\*.mis files (without the extension)
void HostDelegate::loadMissionList()
{
   WIN32_FIND_DATA found;
   ComboBox_hd *combo = (ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b);
   TextList_hd *list = combo->getArrayCtrl();
   combo->setText("");
   HANDLE find = FindFirstFile("Multiplayer\\*.mis", &found);
   if (find != INVALID_HANDLE_VALUE)
   {
      do
      {
         *strrchr(found.cFileName, '.') = 0;
         list->addEntry(found.cFileName);
      } while (FindNextFile(find, &found));
      FindClose(find);
   }
   list->sort();
   list->setSelected(0);
   combo->updateFromArrayCtrl();
   updatePreview();
}

// 0x531998
void HostDelegate::resetMissionCycling()
{
   Console->evaluate("deleteVariables(\"$MissionCycling::*\");", true, 0, 0);
}


}
