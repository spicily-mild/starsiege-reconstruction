// Reconstruction (partial file 2 of the HercPlugin file, retail 1.000 0x4a8eb0-0x4a8fb4): the file's one static helper, called five times by
// consoleCallback (0x4a79e4, 0x4a7bb7, 0x4a7d72, 0x4a7f1b, 0x4a7f71): given the local SimCameraEasyEvent consoleCallback filled in, it
// registers the event's two objects as squad members of manager object 0x289 (range 30.0), posts a copy of the event to the PlayerManager
// (object 0x273) a quarter second later. Name and the 0x289 class are GUESSES (0.3).
// Bounds evidence: consoleCallback ends at 0x4a8eb0 (0x4a5268 + 15432); 0x4a8fb0 is this function's float constant (0.25f), then
// 0x4a8fb4-0x4a9160 is type-descriptor data (no code), so the file's code ends here. The 1999 file runs past it (RTTI data).
#include <simCameraEvents_p.h>
#include <simBase.h>

class Vehicle;
class Object289 : public SimObject
{
public:
   static Object289 *find(SimManager *manager) { return (Object289 *) manager->findObject(0x289); }
   void addSquadMember(Vehicle *v, float range = 1.0e31f);   // 0x40c798 (PlayerManager.cpp's twin)
};

// 0x4a8eb0 (GUESS name 0.3)
void postCameraEasyEvent(SimManager *manager, const SimCameraEasyEvent &src)
{
   Object289 *squad = Object289::find(manager);
   if (src.obj1)
      squad->addSquadMember((Vehicle *) src.obj1, 30.0f);
   if (src.obj2)
      squad->addSquadMember((Vehicle *) src.obj2, 30.0f);
   SimCameraEasyEvent *ev = new SimCameraEasyEvent;
   *ev = src;
   ev->time = manager->getCurrentTime() + 0.25f;
   ev->address.set(0x273);
   manager->postEvent(ev);
}
