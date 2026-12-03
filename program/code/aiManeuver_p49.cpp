// Reconstruction (partial file p49 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d880-0x42d904 (132 B): the file's
// statics. Names are GUESSES 0.2-0.3.
// 0x42d880 push onto the ignore list (console command localNavIgnoreObject, HercPlugin 0x4a8bb0/0x4a8db5), 0x42d8b8 its clear (Vehicle::onRemove
// 0x46a63f), 0x42d8c0 the static initialiser (Random aiRandom(0x8377) at 0x71e078, then the list at 0x71e474), 0x42d8e0 its exit function,
// 0x42d8f0 a communal find instance (Flyer 0x43fe00, SimTreeView 0x575d38 call it too).
// Sources: aiManeuver_p11.cpp (push/clear exact), simGuiHeadAnimate.cpp (a static Random(0x8377)).
#include <ml.h>
#include <tvector.h>
#include <m_random.h>
#include <tAlgorithm.h>

class SimObject;

Random aiRandom;                             // retail 0x71e078
VectorPtr<SimObject *> aiObjList;           // retail 0x71e474 (name GUESS 0.3)

// 0x42d880
void sub_42d880(SimObject *x)   // was aiIntPush (p11); the callers (hercPlugin_p3.cpp) declare sub_42d880
{
   aiObjList.push_back(x);
}

// 0x42d8b8
void sub_42d8b8()   // was aiIntClear (p11); vehicle_p.h declares sub_42d8b8
{
   aiObjList.clear();
}

// 0x42d8f0: the communal ::find instance (callers: Flyer, SimTreeView; none in this file's own code), emitted by an explicit instantiation
template SimObject **find(SimObject **, SimObject **, SimObject *const &);
