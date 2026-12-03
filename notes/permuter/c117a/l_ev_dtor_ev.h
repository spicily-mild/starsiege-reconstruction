// Reconstruction (new private header of aiManeuver_p32..p34.cpp: the two events the AI pilot (Navigator) posts to its vehicle).
// Retail RTTI (tables/rtti_classes_retail.csv): LocalNavigationTimedOutEvent (0x42d904, 36 B, vtable 0x6b905c, 10 slots) and
// LocalNavigationArrivedEvent (0x42d988, 36 B, vtable 0x6b9090), both SimEvent + one int at +0x20 (the Navigator's int at +0x178; the vehicle's
// onLocalNavigationTimedOut/Arrived 0x4abc90/0x4abc30 read it as `waypoint`, vehicleOrders.h VehicleNavEvent). Types 0x467 (timed out) and 0x455
// (arrived) are the values retail's inline constructors store. Both are built ON THE STACK and posted with a virtual call (SimObject slot 8,
// processEvent-like, offset 0x20 = SimObject::postEvent?? see the .cpp). Names are the retail RTTI names; the member name is a GUESS 0.4.
// No DECLARE_PERSISTENT (lead, 2026-12-02, was in the first draft): retail's two vtables (retdata.py 0x6b9050 0x70) hold Persistent::Base's own
// slot 5 (0x565208, getClass) and SimEvent's pack/unpack/dump; the only slot of their own is the destructor (slot 9: TimedOut 0x42d96c,
// Arrived 0x42d9ec; the two 28-byte bodies are identical, so only the vtables say which is whose). Neither event travels the net.
#ifndef _AIMANEUVEREV_P_H_
#define _AIMANEUVEREV_P_H_
#include "simBase.h"
#include "persist.h"
class LocalNavigationTimedOutEvent : public SimEvent
{
public:
   int waypoint;                // +0x20
   LocalNavigationTimedOutEvent(int w = 0) { type = 0x467; waypoint = w; }
   virtual ~LocalNavigationTimedOutEvent() {}
};
class LocalNavigationArrivedEvent : public SimEvent
{
public:
   int waypoint;                // +0x20
   LocalNavigationArrivedEvent(int w = 0) { type = 0x455; waypoint = w; }
   virtual ~LocalNavigationArrivedEvent() {}
};
#endif
