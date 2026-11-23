// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 3 of waitRoomDelegate.cpp: retail 0x53dbc8-0x53dcf4 (appendText + appendHeader, 300 B; no data).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"
#include "tVector.h"

// 0x53dbc8: append a string to a text buffer
void appendText(Vector<char> &buffer, const char *text)
{
   if (text)
      for (; *text; text++)
         buffer.push_back(*text);
}

namespace SimGui
{

// 0x53dc00: append the heading of the list for one team / kind (tags 0x1ff3c..0x1ff44)
void appendHeader(WaitRoomDelegate *self, int which, Vector<char> *text)
{
   switch (which)
   {
   case 0:
      appendText(*text, SimTagDictionary::getString(0x1ff3c));
      break;
   case 1:
      appendText(*text, SimTagDictionary::getString(0x1ff3d));
      break;
   case 2:
      appendText(*text, SimTagDictionary::getString(0x1ff3e));
      break;
   case 3:
      appendText(*text, SimTagDictionary::getString(0x1ff3f));
      break;
   case 4:
      appendText(*text, SimTagDictionary::getString(0x1ff40));
      break;
   case 5:
      appendText(*text, SimTagDictionary::getString(0x1ff41));
      break;
   case 6:
      appendText(*text, SimTagDictionary::getString(0x1ff42));
      break;
   case 8:
      appendText(*text, SimTagDictionary::getString(0x1ff44));
      break;
   case 7:
      appendText(*text, SimTagDictionary::getString(0x1ff43));
      break;
   }
}

};
