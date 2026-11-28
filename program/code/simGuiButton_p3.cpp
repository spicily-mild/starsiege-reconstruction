// Reconstruction (retail 1.000), Starsiege-only: part p3 of simGuiButton.cpp, retail 0x4d7458-0x4d75b0 (setLabelText, setKeyFont, setKeyFontDis, setKeyTextTag, setKeyText; data: the two "bad tag" literals 0x6d5f7f-0x6d5f8e, which start and end mid-dword: mid-dword device, and since 2026-11-27 the delinker chain-references every segment of a delinked part, so the leftover "ount_size.pba" data of renderDefault is kept). Was 0x4d74c8-0x4d7540 until 2026-11-27.
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d7458 (GUESS 0.3): as SimpleText::setText for the second line
void GuiButton::setLabelText(const char *txt)
{
   if (txt)
   {
      strncpy(labelText, txt, 0x4f);
      labelTextTag = 0;
   }
   else if (labelTextTag)
   {
      const char *s = SimTagDictionary::getString(manager, labelTextTag);
      if (!s)
         strncpy(labelText, "bad tag", 0x4f);
      else
         strncpy(labelText, s, 0x4f);
   }
   labelText[0x4f] = '\0';
}

// 0x4d74c8, 0x4d74fc (GUESS 0.3)
void GuiButton::setKeyFont(Int32 tag)
{
   keyFont = tag;
   hKeyFont = SimResource::loadByTag(manager, keyFont, true);
}

void GuiButton::setKeyFontDis(Int32 tag)
{
   keyFontDis = tag;
   hKeyFontHL = SimResource::loadByTag(manager, keyFontDis, true);
}

// 0x4d7530 (GUESS 0.3)
void GuiButton::setKeyTextTag(Int32 tag)
{
   keyTextTag = tag;
   setKeyText(0);
}

// 0x4d7540 (GUESS 0.3)
void GuiButton::setKeyText(const char *txt)
{
   if (txt)
   {
      strncpy(keyText, txt, 0x4f);
      keyTextTag = 0;
   }
   else if (keyTextTag)
   {
      const char *s = SimTagDictionary::getString(manager, keyTextTag);
      if (!s)
         strncpy(keyText, "bad tag", 0x4f);
      else
         strncpy(keyText, s, 0x4f);
   }
   keyText[0x4f] = '\0';
}

};
