// Reconstruction (partial file, twin integration). Retail 1.000 0x4f59c0-0x4f59ed (2 functions, 22 B each, 0x4f59d8 after 2 B nop padding, no _DATA).
// Code from recon/twins/job08.cpp (twin job08: ChatController::onDeleteNotify at 0x4f59c0 and EventManager::onDeleteNotify at
// 0x4f59d8; both verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The callees are real and declared with their real names:
// SimGui::Control::removeObject(SimObject*) (swapped simGuiCtrl.cpp, 0x5ba634) and SimSet::onDeleteNotify(SimObject*)
// (swapped simBase.cpp, 0x57fde8). The retail call targets are these; the twin's parent names are kept only as comments.
// Field offset: polledSet +0x1ac.

class SimObject;
namespace SimGui {
class Control
{
public:
   void removeObject(SimObject *object);   // real member, swapped simGuiCtrl.cpp
};
}
class SimSet
{
public:
   void onDeleteNotify(SimObject *object);   // real member, swapped simBase.cpp
};

struct ChatController_g
{
   char _pad0[0x1ac];
   SimObject *polledSet;   // +0x1ac
   void onDeleteNotify(SimObject *object);
};
struct EventManager_g
{
   char _pad0[0x1ac];
   SimObject *polledSet;   // +0x1ac
   void onDeleteNotify(SimObject *object);
};

// 0x4f59c0
void ChatController_g::onDeleteNotify(SimObject *object)
{
   if (object == polledSet)
      polledSet = 0;
   reinterpret_cast<SimGui::Control *>(this)->removeObject(object);
}

// 0x4f59d8
void EventManager_g::onDeleteNotify(SimObject *object)
{
   if (object == polledSet)
      polledSet = 0;
   reinterpret_cast<SimSet *>(this)->onDeleteNotify(object);
}
