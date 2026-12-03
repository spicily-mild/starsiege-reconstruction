// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49bae0-0x49be10: onSimActionEvent, processEvent case 0x40b).
// Adapted from the Tank draft (tank_p1.cpp 0x42ff44). The actions 0x7a121.. are the vehicle controls (GUESS 0.4). All names GUESSES.
#include "herc_p.h"
#include <string.h>

template <class T> inline const T &tmin(const T &a, const T &b) { return (a < b) ? a : b; }   // GUESS: the stdlib min/max shape (as in tank_p1.cpp)
template <class T> inline const T &tmax(const T &a, const T &b) { return (a > b) ? a : b; }

extern void axisSet(Axis *axis, int device, float value);   // 0x483d68 (GUESS 0.2)
extern void axisSetClamped(Axis *axis, float value);        // 0x483fa4 (GUESS 0.2)
extern void axisClear(Axis *axis);                          // 0x484428 (GUESS 0.2)
extern void axisFade(Axis *axis, float a, float b);         // 0x4843e0 (GUESS 0.2)
extern bool throttleReverse;                                // 0x6c5b10 (GUESS 0.2)

bool Herc::onSimActionEvent(const SimActionEvent *ev)
{
   if (mode == 2 && ev->action == 999)
      return true;
   bool isC = ev->action == 0x7a12a || ev->action == 0x7a12b || ev->action == 0x7a12c;
   if (mode != 0 && !isC)
      return false;
   if (ptrB04 && ptrB04->f20)
      return false;
   int dd;
   switch (ev->action)
   {
   case 0x7a131:
      {
         float v = ev->fValue;
         if (powered)
         {
            if (throttleReverse && axisB->value < 0.0f)
               v = -v;
            axisSet(axisA, ev->device, v);
         }
         else
            axisClear(axisA);
      }
      break;
   case 0x7a12e:
   case 0x7a134:
      if (powered)
         axisSet(axisB, ev->device, ev->fValue);
      break;
   case 0x7a133:
      if (powered)
      {
         axisClear(axisB);
         axisClear(axisA);
      }
      break;
   case 0x7a136:
      if (powered)
      {
         axisClear(axisB);
         axisClear(axisA);
      }
      if (flags5d4.test(0x40))
         flags5d0 ^= 0x20;
      break;
   case 0x7a12a:
      {
      dd = ev->device;
      if (--dd == 0)
      {
         axisSetClamped(axisC, tmax(tmin(ev->fValue, 1.0f), -1.0f) * 300.0f);
      }
      else
         axisSet(axisC, ev->device, ev->fValue);
      }
      break;
   case 0x7a12b:
      {
      dd = ev->device;
      if (--dd == 0)
      {
         axisSetClamped(axisD, tmax(tmin(ev->fValue, 1.0f), -1.0f) * 300.0f);
      }
      else
         axisSet(axisD, ev->device, ev->fValue);
      }
      break;
   case 0x7a12c:
      axisFade(axisC, 0.0f, 0.25f);
      axisFade(axisD, 0.0f, 0.25f);
      break;
   case 0x7a121:
      if (ev->fValue > 0.0f)
         flags5d4 |= 1;
      else
         flags5d4 &= ~1;
      break;
   case 0x7a17d:
      unk4fc = -1.0f * unk4fc;
      break;
   default:
      return baseActionEvent(ev);
   }
   return true;
}
