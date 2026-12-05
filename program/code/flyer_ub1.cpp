// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x438428: onSimActionEvent). Names are GUESSES (see flyer_rb.h).
// Twin of Tank::onSimActionEvent (tank_p1.cpp), with the Flyer's extra axes axisE/axisF (+0xd60/+0xd64) on actions 0x7a130 and 0x7a132.
#include "code/flyer_ub.h"

// The axis helpers 0x483d68/0x483fa4/0x4843e0 belong to CamAxis (taggedClassESDestroyEvent.cpp, swapped); declarations only, as flyer_rb1.cpp does
// (taggedClassESDestroyEvent_p.h clashes with vehicle_p.h). The member names are those of that file.
struct CamAxis { void sub_483fa4(float v); void sub_4843e0(float a, float b); };
extern void axisSet(CamAxis *axis, int device, float value);   // 0x483d68

template <class T> inline const T &tmin(const T &a, const T &b) { return (a < b) ? a : b; }   // GUESS: the stdlib min/max shape (as tank_p1.cpp)
template <class T> inline const T &tmax(const T &a, const T &b) { return (a > b) ? a : b; }

// 0x438428 (processEvent case 0x40b; GUESS 0.4: the actions 0x7a121.. are the vehicle controls)
// 0x438428 moved to flyer_ub8.cpp (exact, 183rd: agent spelling round sr-near-drafts, lead re-check and preflight)
