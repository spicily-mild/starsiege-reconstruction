// Reconstruction (Starsiege-only; a partial file cut from flyer_ub1.cpp, retail 1.000 0x438428-0x438428; every name is a GUESS). Its one function is exact
// (cut by the lead, 2026-12-05, 183rd; agent spelling round sr-near-drafts). Bounds and evidence of the whole file: flyer_ub1.cpp.
#include "code/flyer_ub.h"

// The axis helpers 0x483d68/0x483fa4/0x4843e0 belong to CamAxis (taggedClassESDestroyEvent.cpp, swapped); declarations only, as flyer_rb1.cpp does
// (taggedClassESDestroyEvent_p.h clashes with vehicle_p.h). The member names are those of that file.
struct CamAxis { void sub_483fa4(float v); void sub_4843e0(float a, float b); };
extern void axisSet(CamAxis *axis, int device, float value);   // 0x483d68

template <class T> inline const T &tmin(const T &a, const T &b) { return (a < b) ? a : b; }   // GUESS: the stdlib min/max shape (as tank_p1.cpp)
template <class T> inline const T &tmax(const T &a, const T &b) { return (a > b) ? a : b; }

// 0x438428 (processEvent case 0x40b; GUESS 0.4: the actions 0x7a121.. are the vehicle controls)
bool Flyer::onSimActionEvent(const SimActionEvent *ev)
{
   if (mode == 2 && ev->action == 999)
      return true;
   bool isC = ev->action == 0x7a12a || ev->action == 0x7a12b || ev->action == 0x7a12c;
   if (mode != 0 && !isC)
      return false;
   if (ptrB04 && ptrB04->f20)
      return false;
   switch (ev->action)
   {
   case 0x7a130:
      axisSet((CamAxis *)axisE, ev->device, ev->fValue);
      break;
   case 0x7a132:
      axisSet((CamAxis *)axisF, ev->device, ev->fValue);
      break;
   case 0x7a131:
      axisSet((CamAxis *)axisA, ev->device, ev->fValue);
      break;
   case 0x7a12e:
   case 0x7a134:
      if (powered)
         axisSet((CamAxis *)axisB, ev->device, ev->fValue);
      break;
   case 0x7a12a:
      if (ev->device == 1)
      {
         ((CamAxis *)axisC)->sub_483fa4(tmax(tmin(ev->fValue, 1.0f), -1.0f) * 300.0f);
      }
      else
         axisSet((CamAxis *)axisC, ev->device, ev->fValue);
      break;
   case 0x7a12b:
      if (ev->device == 1)
      {
         ((CamAxis *)axisD)->sub_483fa4(tmax(tmin(ev->fValue, 1.0f), -1.0f) * 300.0f);
      }
      else
         axisSet((CamAxis *)axisD, ev->device, ev->fValue);
      break;
   case 0x7a12c:
      ((CamAxis *)axisC)->sub_4843e0(0.0f, 0.25f);
      ((CamAxis *)axisD)->sub_4843e0(0.0f, 0.25f);
      break;
   case 0x7a121:
      if (ev->fValue > 0.0f)
         flags5d4 |= 1;
      else
         flags5d4 &= ~1;
      break;
   case 0x7a133:
   case 0x7a17d:
      break;
   default:
      return baseActionEvent(ev);
   }
   return true;
}
