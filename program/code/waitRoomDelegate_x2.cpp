// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part x2 of waitRoomDelegate.cpp: retail 0x53e1ec-0x53e3bc (setHelpTagText, 462 B; literal "<t").
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there). Loops copy with a delayed increment (push_back(*p); p++), as retail does.
#include "waitRoomDelegate_p.h"
#include "tVector.h"

namespace SimGui
{

// 0x53e1ec: format a message with <tTAG> references to tag-dictionary strings into the TextFormat control, then lay the lists out
void WaitRoomDelegate::setHelpTagText(const char *text)
{
   Control *content = canvas->getContentControl();
   GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
   Vector<char> buffer;
   buffer.setSize(0x800);
   buffer.clear();
   if (text)
   {
      const char *p = text;
      while (*p)
      {
         if (strnicmp(p, "<t", 2) == 0)
         {
            char name[256];
            p += 2;
            int n = 0;
            char *dst = name;
            while (n < 255 && *p && *p != '>')
            {
               *dst = *p++;
               n++;
               dst++;
            }
            if (*p)
               p++;
            name[n] = 0;
            const char *value = 0;
            if (name[0])
               value = SimTagDictionary::getString(SimTagDictionary::getDefine(name));
            if (value)
               for (; *value; value++)
                  buffer.push_back(*value);
         }
         else
         {
            buffer.push_back(*p);
            p++;
         }
      }
   }
   buffer.push_back(0);
   format->formatControlString(buffer.address(), format->extent.x, false, true);
   layoutLists();
}

}
