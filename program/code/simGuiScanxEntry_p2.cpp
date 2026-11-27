// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanxEntry, part 2 of simGuiScanxEntry.cpp: retail 0x5016f0-0x501814 (drawLines, 1 function; no literals).
// File bounds and layout: simGuiScanxEntry.cpp, guiScanxEntry_p.h.
#include "guiScanxEntry_p.h"
#include <string.h>
#include "guiScanXList.h"

namespace SimGui
{

// 0x5016f0
void GuiScanxEntry::drawLines(GFXSurface *sfc, Point2I &offset)
{
   if (((bool) font && text) || lineStart.size())
   {
      Int32 h = font->getHeight();
      Point2I pt;
      pt.x = offset.x + inset.x + inset.x + 0x32;
      pt.y = offset.y + inset.y + lineSpacing;
      pt.y -= textDelta - font->fi.baseline;
      char buf[256];
      for (int i = 0; i < lineStart.size(); i++)
      {
         strncpy(buf, &text[lineStart[i]], lineLen[i]);
         buf[lineLen[i]] = 0;
         sfc->drawText_p(font, &pt, buf);
         pt.y += h + lineSpacing;
      }
   }
}

};
