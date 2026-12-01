// Private header of forceScopeHandler.cpp (retail 1.000 0x40c6a0-0x40c84c). Nothing else includes it.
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
   bool processEvent(const SimEvent *event);                 // 0x40c6a0 (vtable slot 8)
   void onDeleteNotify(SimObject *object);                   // 0x40c720 (slot 18)
};
// retail's mangled name for 0x40c798 is Object289::addSquadMember (PlayerManager_p.h, the swapped callers): the same class under the
// placeholder name. Derived here so the symbol matches; REQUEST: rename Object289 to ForceScopeHandler in PlayerManager_p.h.
class Object289 : public ForceScopeHandler
{
public:
   void addSquadMember(Vehicle *v, float range = 1.0e31f);   // 0x40c798 (GUESS name, from PlayerManager_p.h)
};
#endif
