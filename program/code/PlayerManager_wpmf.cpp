// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): 0x41dcdc, the client's end of a mission. NOT swapped:
// compile and per-function diff only. Layout as in PlayerManager_wpma.cpp; the SimGui declarations as in PlayerManager_wpmt.cpp.
// Every name here is a GUESS (confidence in each comment); IDGUI/IDSTR names are the 1999 tags (tables/tag_refs_retail.csv).
#include "simBase.h"
#include "simSetIterator.h"
#include "console.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"

#define IDGUI_WAIT_ROOM                 0x186b3
#define IDSTR_TAB_SCOREBOARD            0x1fcd7

namespace SimGui
{
class WaitRoomDelegate : public Delegate     // retail RTTI name; members as in PlayerManager_wpmt.cpp
{
public:
   void focusControl(int tag);              // retail 0x53de1c (was wr_53de1c (stand-in), 2026-12-04; waitRoomDelegate_p.h)
};
};

class Vehicle : public SimObject         // retail RTTI: Vehicle (stub; dynamic_cast target, descriptor 0x40764c)
{
public:
   char pad04c[0x430 - 0x4c];
   bool missionEnded;                    // +0x430 (as PlayerManager_wpmm.cpp's PlayerObjRep; GUESS 0.3)
};

class DustManager : public SimObject       // was Object28e (placeholder, GUESS 0.1), 2026-12-04: the swapped dustManager_p2.cpp has clearPools 0x45c3d0 (object 0x28e)
{
public:
   static DustManager *find(SimManager *manager);   // 0x45bbb8: manager->findObject(0x28e)
   void clearPools();                             // 0x45c3d0 (was fn45c3d0 (stand-in), 2026-12-04; dustManager_p2.cpp)
};

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   char pad4c[0x4a5 - 0x4c];
   bool flag4a5;                         // +0x4a5
   char pad4a6[0x4d8 - 0x4a6];
   bool unknown4d8;                      // +0x4d8
   void enterWaitRoom();                 // 0x41dcdc
};

// reconstruction (retail 1.000, 0x41dcdc, 368 B): back to the shell resolution, the wait room with its scoreboard tab, every
// vehicle marked as out of the mission. Name GUESS (0.3).
void PlayerManager::enterWaitRoom()
{
   unknown4d8 = true;
   Console->evaluate("GoToShellRes();", true);
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (!del)
   {
      canvas->onMessage(NULL, IDGUI_WAIT_ROOM);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   }
   del->focusControl(IDSTR_TAB_SCOREBOARD);
   flag4a5 = true;
   for (SimSetIterator i(manager); *i; ++i)
   {
      Vehicle *vehicle = dynamic_cast<Vehicle *>(*i);
      if (vehicle)
         vehicle->missionEnded = true;
   }
   DustManager *obj = DustManager::find(manager);
   if (obj)
      obj->clearPools();
}
