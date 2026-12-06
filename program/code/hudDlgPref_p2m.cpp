// Reconstruction (retail 1.000, Starsiege-only). Part hudDlgPref_p2m of the Pref file (bounds: hudDlgPref_w15_p1.cpp, 0x528890-0x529684): onRemove 0x528fd0,
// slot 65 0x529014 and fillKeyMapList 0x52958c in one part (2026-12-05, 189th): fillKeyMapList's literals start at 0x6dfade, inside the last dword of
// onRemove's literals (0x6dfaa3-0x6dfae0), so no cut is possible between them; this file replaces hudDlgPref_p2.cpp, hudDlgPref_w15_p2.cpp and _w15_p3.cpp
// (kept as the part history). Their comments hold the evidence and the name guesses.
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref_w15_p.h"
#include "simTagDictionary.h"
#include "console.h"

class ActionCoordinator : public SimObject
{
public:
   static ActionCoordinator *find(SimManager *manager);   // 0x45920c
   void mapActions();                                     // 0x45a5e8 (GUESS name 0.3)
};

namespace SimGui
{

// 0x528fd0 (slot 14)
void HudDlgPrefPopUp::onRemove()
{
   ActionCoordinator::find(manager)->mapActions();
   Console->evaluate("saveDefaultPrefs();", false);
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false);
   HudTitleWin::onRemove();
}


// 0x529014 (slot 65)
void HudDlgPrefPopUp::hudSlot65(int p)
{
   HudTitleWin::hudSlot65(p);
   if (scroll)
   {
      scroll->extent = prefSets[hudMode].size;
      scroll->position = prefSets[hudMode].pos;
      ((GuiScrollCtrl *) scroll)->pbaTag = prefSets[hudMode].frameTag;
      ((GuiScrollCtrl *) scroll)->loadBitmapArray();
      scroll->onWake();
      if (content)
      {
         content->position.set(0, 0);
         content->extent.x = ((GuiScrollCtrl *) scroll)->getScrollContentCtrl()->extent.x - 1;
         content->extent.y = 100;
         content->vLineScroll = prefSets[hudMode].f1c + prefSets[hudMode].margin;
         if (content->size())
         {
            int y = prefSets[hudMode].margin;
            for (Control::iterator it = content->begin(); it < content->end(); it++)
            {
               GuiSlider *slider = dynamic_cast<GuiSlider *>(*it);
               if (slider)
               {
                  slider->position.set(prefSets[hudMode].margin, y);
                  slider->extent.set(content->extent.x - prefSets[hudMode].margin * 2, prefSets[hudMode].f1c);
                  y += prefSets[hudMode].f1c + prefSets[hudMode].margin;
               }
               else
               {
                  HudComboBox *combo = dynamic_cast<HudComboBox *>(*it);
                  if (combo)
                  {
                     combo->position.set(prefSets[hudMode].margin, y);
                     combo->extent.set((content->extent.x - prefSets[hudMode].margin * 3) - prefSets[hudMode].f20, prefSets[hudMode].f2c);
                     combo->setFont(hudMode == 1 ? 0x24a47 : 0x24a46);
                     combo->setFontHL(hudMode == 1 ? 0x24a47 : 0x24a46);
                     combo->setTextVDelta(prefSets[hudMode].f24);
                  }
                  else
                  {
                     HudButton *button = dynamic_cast<HudButton *>(*it);
                     if (button)
                     {
                        button->position.set((content->extent.x - prefSets[hudMode].f20) - prefSets[hudMode].margin, y);
                        button->extent.set(prefSets[hudMode].f20, prefSets[hudMode].f2c);
                        button->setFont(hudMode == 1 ? 0x24a47 : 0x24a46);
                        button->setFontHL(hudMode == 1 ? 0x24a47 : 0x24a46);
                        button->setTextVDelta(prefSets[hudMode].f28);
                        y += prefSets[hudMode].f1c + prefSets[hudMode].margin;
                     }
                     else
                     {
                        SimpleText *text = dynamic_cast<SimpleText *>(*it);
                        if (text)
                        {
                           text->setFont(hudMode == 1 ? 0x24a47 : 0x24a46);
                           text->position.set(prefSets[hudMode].margin, y);
                           text->extent.set(content->extent.x - prefSets[hudMode].margin * 2, prefSets[hudMode].f18);
                           y += prefSets[hudMode].f18 + prefSets[hudMode].margin;
                        }
                     }
                  }
               }
            }
            content->extent.y = y;
         }
      }
      scroll->onWake();
   }
}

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
