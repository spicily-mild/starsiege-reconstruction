// Private header of forceScopeHandler.cpp (retail 1.000 0x40c6a0-0x40c84c). Included by PlayerManager_p.h and the files that call addSquadMember (H-018, 2026-12-01: was Object289 there).
// Layout (retail evidence: RTTI ForceScopeHandler 92 B, base SimObject; esMain.cpp ctor 0x402004 sets id 0x289 and uses the VectorPtr member at +0x4c
// (lea edi,[esi+0x4c]); the code at 0x40c6a0.. reads count +0x4c, capacity +0x50, data +0x58). Name ForceScopeHandler: RTTI; role GUESS 0.3
// (a list of objects it watches by deleteNotify; processEvent case 0x401 = SimMessageEvent drops the listed object whose pointer is the message).
#ifndef _FORCESCOPEHANDLER_P_H_
#define _FORCESCOPEHANDLER_P_H_
#include <simBase.h>
#include <simEv.h>
class Vehicle;
class ForceScopeHandler : public SimObject
{
public:
   VectorPtr<SimObject *> list;      // +0x4c
   static ForceScopeHandler *find(SimManager *manager) { return (ForceScopeHandler *) manager->findObject(0x289); }
   void addSquadMember(Vehicle *v, float range = 1.0e31f);   // 0x40c798 (GUESS name, from the old stand-in Object289 of PlayerManager_p.h; H-018)
   bool processEvent(const SimEvent *event);                 // 0x40c6a0 (vtable slot 8)
   void onDeleteNotify(SimObject *object);                   // 0x40c720 (slot 18)
};
#endif
