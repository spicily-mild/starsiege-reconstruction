// Reconstruction (E1 pilot): declarations shared by the partial files PlayerManager_p1/_p2/_p3.cpp (WORK_PACKAGES F1).
// Not a 1999 header: in the 1999 file these classes were probably declared in the .cpp or a game header (unknown).
#ifndef _PLAYERMANAGEREVENTS_H_
#define _PLAYERMANAGEREVENTS_H_
#include "simBase.h"
#include "bitstream.h"
#include "netPacketStream.h"

// Partial file: IMPLEMENT_PERSISTENT_TAG without the definition of `t` (see the note at the top).
#define IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(aClass) \
   Persistent::AbstractTaggedClass * aClass::getClass() { return &aClass::t; }

#define PlayerManagerId                 SimRangeNum(AppIdRange, 115)     // 0x273, guessed name
#define MissionEndNotifyEventType       SimRangeNum(AppTypeRange, 44)    // 0x45e, guessed name
#define PlayerSelectVehicleEventType    SimRangeNum(AppTypeRange, 37)    // 0x457, guessed name
#define MissionInfoEventType            SimRangeNum(AppTypeRange, 41)    // 0x45b, guessed name
#define PlayerInfoEventType             SimRangeNum(AppTypeRange, 38)    // 0x458, guessed name
#define PlayerAddEventType              SimRangeNum(AppTypeRange, 27)    // 0x44d (Tribes: AppTypeRange + 9)
#define PlayerRemoveEventType           SimRangeNum(AppTypeRange, 28)    // 0x44e (Tribes: AppTypeRange + 10)
#define ServerManagerId                 2048                             // 0x800, guessed name (VehicleCreateRequestEvent::unpack)

class GameStatusEvent : public SimEvent
{
public:
   DECLARE_PERSISTENT(GameStatusEvent);
};

class PlayerResumeEvent : public SimEvent
{
public:
   PlayerResumeEvent() {}
   // inline in retail 0x41fbd8 (PlayerManager_wpmh.cpp): type 0x462, guaranteed, ordered, to the PlayerManager of `managerId`
   PlayerResumeEvent(int managerId)
   {
      type = 0x462;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(PlayerManagerId, managerId);
   }
   DECLARE_PERSISTENT(PlayerResumeEvent);
};

class ServerPriorityMessageEvent : public SimEvent
{
public:
   char message[256];                    // +0x20, guess: a byte length is sent, so at most 255 characters and the terminator

   ServerPriorityMessageEvent() {}
   // inline in retail 0x41bb3c and 0x41bc94 (PlayerManager_wpma.cpp): guaranteed, ordered, to the PlayerManager of `managerId`
   ServerPriorityMessageEvent(int managerId, const char *msg)
   {
      type = 0x465;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(PlayerManagerId, managerId);
      strncpy(message, msg, 255);
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ServerPriorityMessageEvent);
};

class MissionEndNotifyEvent : public SimEvent
{
public:
   char *message;                        // +0x20, allocated by the ctor and unpack; freed by the dtor (0x423ef4)

   MissionEndNotifyEvent(int destManagerId = 0, const char *msg = NULL);
   ~MissionEndNotifyEvent() { delete [] message; }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(MissionEndNotifyEvent);
};

class VehicleCreateRequestEvent : public SimEvent
{
public:
   int vehicleId;                        // +0x20, sent as an 8-bit int biased by 2 (so -2..253), guessed name
   int sourceId;                         // +0x24, the sending packet stream's object id (unpack), guessed name

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(VehicleCreateRequestEvent);
};

class PlayerSuicideEvent : public SimEvent
{
public:
   int playerId;                         // +0x20, guessed name

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerSuicideEvent);
};

class PlayerSelectVehicleEvent : public SimEvent
{
public:
   int dataSize;                         // +0x20, guessed name
   char *data;                           // +0x24, guessed name (a block of at most 255 bytes: the size is sent in 8 bits)
   int vehicle;                          // +0x28, guessed name; the event is 0x2c B (post allocates 0x2c)

   PlayerSelectVehicleEvent(int destManagerId = 0, int vehicle = 0, const void *data = NULL, int size = 0);
   ~PlayerSelectVehicleEvent() { delete [] data; }
   // retail 0x421370 (named PlayerManager::postSelectVehicle at confidence 55 before): its `this` is a SimManager whose
   // postCurrentEvent it calls, and it sits right after the ctor, where Tribes puts the events' static post(): a guess.
   static void post(SimManager *manager, int destManagerId, int vehicle, const void *data, int size);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerSelectVehicleEvent);
};

class MissionInfoEvent : public SimEvent
{
public:
   char name[64];                        // +0x20, guessed name; the event is 0x60 B

   MissionInfoEvent(int destManagerId = 0, const char *name = NULL);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(MissionInfoEvent);
};

class PlayerInfoEvent : public SimEvent
{
public:
   char name[64];                        // +0x20, guessed name
   char name2[64];                       // +0x60, guessed name
   BYTE byteValue;                       // +0xa0, guessed name
   int playerId;                         // +0xa4, guessed name; the event is 0xa8 B

   PlayerInfoEvent(int destManagerId = 0, int playerId = 0, const char *name = NULL, const char *name2 = NULL, BYTE byteValue = 0);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerInfoEvent);
};

// The 1999 PlayerManager's player record, as far as PlayerAddEvent::post reads it (all names guessed; Tribes:
// MainPlayerManager::PlayerRep {id, name, player}). A file that declares the whole class defines PLAYERMANAGER_CLASS first.
#ifndef PLAYERMANAGER_CLASS
class PlayerManager
{
public:
   struct PlayerRep
   {
      int id;                            // +0
      char name[96];                     // +0x04
      char name2[64];                    // +0x64
      BYTE byteValue;                    // +0xa4
      int value1;                        // +0xa8
      int value2;                        // +0xac
   };
};
#endif

class PlayerAddEvent : public SimEvent
{
public:
   int pid;                              // +0x20 (Tribes name)
   char name[64];                        // +0x24 (Tribes name)
   char name2[64];                       // +0x64, guessed name
   int value1;                           // +0xa4, guessed name
   int value2;                           // +0xa8, guessed name
   int unused;                           // +0xac, neither sent nor set here
   BYTE byteValue;                       // +0xb0, guessed name; the event is 0xb4 B

   PlayerAddEvent();

   static void post(SimManager *manager, PlayerManager::PlayerRep *pr, int destManagerId);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerAddEvent);
};

class PlayerRemoveEvent : public SimEvent
{
public:
   int pid;

   PlayerRemoveEvent();

   static void post(SimManager *manager, int removeId, int destManagerId);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerRemoveEvent);
};

#endif
