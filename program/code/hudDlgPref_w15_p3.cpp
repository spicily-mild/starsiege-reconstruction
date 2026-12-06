// SUPERSEDED 2026-12-05 (189th): merged into hudDlgPref_p2m.cpp (one part 0x528fd0-0x529625; the literals of 0x52958c start inside this part's last dword). Kept as history.
// Reconstruction (retail 1.000, Starsiege-only; class run `prefpopw15` 2026-12-05). Part 3 of hudDlgPref_w15.cpp (bounds: hudDlgPref_w15_p1.cpp): the key-map list
// filler 0x52958c (160 B, GUESS name 0.3), the same loop as OptionsDelegate's (optionsDelegate.cpp: KeyMaps\*.cs into the combo's list, then select the current
// $client::InputConfig, "Keyboard_Mouse.cs" when empty). Literals "KeyMaps\\*.cs" 0x6dfade, "$client::InputConfig" 0x6dfaeb, "Keyboard_Mouse.cs" 0x6dfb00.
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref_w15_p.h"
#include "console.h"

namespace SimGui
{

// 0x52958c
void HudDlgPrefPopUp::fillKeyMapList()
{
   GuiComboBox *combo = (GuiComboBox *) findControlWithTag(0x1fc71);
   GuiComboTextList *list = combo->getArrayCtrl();
   WIN32_FIND_DATA fd;
   HANDLE find = FindFirstFile("KeyMaps\\*.cs", &fd);
   if (find != INVALID_HANDLE_VALUE)
   {
      do
      {
         if (fd.cFileName[0] != '_')
            list->addEntry(fd.cFileName);
      }
      while (FindNextFile(find, &fd));
   }
   const char *current = Console->getVariable("$client::InputConfig");
   int index = list->findEntry(current && *current ? current : "Keyboard_Mouse.cs");
   if (index < 0)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
}

};
