// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x430318-0x430330: onSimMessageEvent). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x430318 (processEvent case 0x401)
bool Tank::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 1:
      sub_4336e8();
      break;
   default:
      return baseMessageEvent(ev);
   }
   return true;
}

template <class T> inline const T &tmin(const T &a, const T &b) { return (a < b) ? a : b; }   // GUESS: the stdlib min/max shape
template <class T> inline const T &tmax(const T &a, const T &b) { return (a > b) ? a : b; }
