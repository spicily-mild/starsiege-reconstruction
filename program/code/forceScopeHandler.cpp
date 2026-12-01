// Reconstruction (Starsiege-only; class ForceScopeHandler (RTTI, 92 B, base SimObject, vtable 0x6b4a04 emitted by the ctor 0x402004 in esMain.cpp's file),
// retail 1.000 0x40c6a0-0x40c84c: processEvent, onDeleteNotify, addSquadMember (0x40c798, name from PlayerManager_p.h, GUESS 0.3). No literals, no data.
// Bounds: starts at 0x40c6a0 (after the GridEdgeTable type-descriptor block 0x40c4f0.., a file end by the hint); 0x40c84c is the SimMessageEvent type
// descriptor (communal, pinned, of the inputConfig file: its comment) and 0x40c8a4 is the SimMessageEvent deleting-dtor thunk (vtable slot 9): not ours.
// The ctor is not here (0x402004, esMain.cpp), so this is a small separate file/part with only three non-virtual-emitting functions.
// processEvent form: Ghidra 0x40c6a0; the list element erase is the VectorPtr erase (0x6a66c8).
#include "forceScopeHandler_p.h"

// 0x40c6a0 (slot 8)
bool ForceScopeHandler::processEvent(const SimEvent *event)
{
   if (event->type == SimMessageEventType)
   {
      int msg = ((const SimMessageEvent *) event)->message;
      for (int i = 0; i < list.size(); i++)
         if (msg == (int) list[i])
         {
            list.erase(&list[i]);
            return true;
         }
   }
   return SimObject::processEvent(event);
}

// 0x40c720 (slot 18)
void ForceScopeHandler::onDeleteNotify(SimObject *object)
{
   int i = 0;
   while (i < list.size())
   {
      if (list[i] == object)
         list.erase(&list[i]);
      else
         i++;
   }
}

// 0x40c798 (GUESS)
void ForceScopeHandler::addSquadMember(Vehicle *v, float range)
{
   list.push_back((SimObject *) v);
   deleteNotify((SimObject *) v);
   SimMessageEvent::post(this, manager->getCurrentTime() + range, (int) v);
}
