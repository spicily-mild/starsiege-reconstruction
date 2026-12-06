// SUPERSEDED 2026-12-05 (189th): merged into hudDlgPref_p2m.cpp (one part 0x528fd0-0x529625; the literals of 0x52958c start inside this part's last dword). Kept as history.
// Reconstruction (retail 1.000, Starsiege-only; class run `prefpopw15` 2026-12-05). Part 2 of hudDlgPref_w15.cpp (bounds: hudDlgPref_w15_p1.cpp, the Pref file
// 0x528890-0x529684): SimGui::HudDlgPrefPopUp slot 65 0x529014 (1,400 B) and the list filler 0x52958c (160 B). Slot 65 places the scroll pane from the size mode's
// HudPrefSet, then walks the pane's children and stacks them: the four dynamic_casts in a row loop are, by the type descriptors pushed (0x4c8530 GuiSlider, 0x4ca4e0
// HudComboBox, 0x4ca0f0 HudButton, 0x4bdf88 SimpleText), the four kinds of control onAdd made. The 0x194 write is Control::vLineScroll (Tribes simGuiCtrl.h).
// Names GUESSES (0.2-0.3).
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref_w15_p.h"
#include "simTagDictionary.h"
#include "console.h"

namespace SimGui
{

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

};
