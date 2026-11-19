// Reconstruction (partial file e4 of the guessed 1999 "PlayerManager.cpp"): declarations for PlayerManager_e4.cpp.
// Not a 1999 header: in the 1999 file these classes were probably declared in the .cpp or a game header (unknown).
// Class names are from the retail vtable-override names; member names and event-type names are guesses.
#ifndef _PLAYERMANAGER_E4_H_
#define _PLAYERMANAGER_E4_H_
#include "PlayerManagerEvents.h"

#define HostilitiesChangedEventType     SimRangeNum(AppTypeRange, 54)    // 0x468, guessed name

// retail 1.000 0x4222b0-0x422364. Two ints after SimEvent; no constructor or post() in this run.
class ScoreInfoRequestEvent : public SimEvent
{
public:
   int value1;                           // +0x20, guessed name (confidence 0.2)
   int value2;                           // +0x24, guessed name (confidence 0.2); unpack reads it through a local

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreInfoRequestEvent);
};

// retail 1.000: vtable 0x6b8b2c (getClass 0x4223e4, pack 0x4223ec, unpack 0x4223fc); the event is 0x20 B (post allocates
// 0x20), so it has no members of its own. Only what post() (0x422364) needs is declared here; the constructor is inline
// in retail (expanded inside post).
class HostilitiesChangedEvent : public SimEvent
{
public:
   HostilitiesChangedEvent()
   {
      type = HostilitiesChangedEventType;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
   }

   // retail 0x422364: unnamed in retail; `this` register is a SimManager whose postCurrentEvent it calls, and it sits
   // right before the class's getClass: a static post() is a guess (confidence 0.6).
   static void post(SimManager *manager, int destManagerId);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HostilitiesChangedEvent);
};

#endif
