// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49be10-0x49be28: onSimMessageEvent). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>

// 0x49be10 (processEvent case 0x401)
bool Herc::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 1:
      sub_49d1b8();
      break;
   default:
      return baseMessageEvent(ev);
   }
   return true;
}
