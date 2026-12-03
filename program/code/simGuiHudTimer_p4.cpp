// Reconstruction (partial file p4 of the HUD timer label, HudMtrTimer). Retail 1.000 0x526310-0x526428 (showText). Name is a GUESS (0.3).
// Cut from recon/program/code/simGuiHudTimer.cpp (the work draft). Retail's literal pool holds "00:00" twice (not merged): the first copy
// belongs to clearDisplay (partial p1, no data), the second to showText.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include <string.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x526310 (GUESS 0.3): copies the label, sizes the two lines to the wider of it and "00:00"
void HudMtrTimer::showText(const char *s)
{
   char *old = text;
   text = new char[strlen(s) + 1];
   strcpy(text, s);
   Control::iterator it = listCtrl->begin();
   TextWrap *l0 = static_cast<TextWrap *>(nextChild(&it));
   textWidth = font->getStrWidth(text);
   int w;
   textWidth = max(textWidth, w = font->getStrWidth("00:00"));
   textWidth += 4;
   l0->extent.x = textWidth;
   l0->setText(text);
   l0 = static_cast<TextWrap *>(nextChild(&it));
   l0->extent.x = textWidth;
   listCtrl->extent.x = textWidth;
   extent.x = listCtrl->extent.x + 6;
   if (old)
      delete[] old;
}

};
