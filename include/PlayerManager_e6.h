// Reconstruction (retail 1.000, 0x4224b8-0x42275c): declarations for the partial file PlayerManager_e6.cpp.
// Not a 1999 header. GameInfoEvent's class and member-function names are from the retail vtable-override names;
// data member names, the event-type define names and the handler class/function names are guesses (see each comment).
#ifndef _PLAYERMANAGER_E6_H_
#define _PLAYERMANAGER_E6_H_
#include "PlayerManagerEvents.h"
#include "netGhostManager.h"

#define GameInfoEventType               SimRangeNum(AppTypeRange, 61)    // 0x46f (tables/event_types.csv), guessed name
#define SimCameraOrbitEventType         SimRangeNum(AppTypeRange, 19)    // 0x445 (ctor 0x40726c), guessed name
#define SimCameraEasyEventType          SimRangeNum(AppTypeRange, 21)    // 0x447 (ctor 0x40b754), guessed name

// retail: the event is 1056 B (tables/class_diff_retail_1004.csv), so the text buffer is 0x420 - 0x20 = 1024 B.
class GameInfoEvent : public SimEvent
{
public:
   char info[1024];                      // +0x20, guessed name (confidence 40); sent as an int length (strlen + 1) and the bytes

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(GameInfoEvent);
};

// The two camera events the handlers at 0x422578 / 0x422680 copy. Class names from RTTI (tables/rtti_classes_retail.csv:
// SimCameraOrbitEvent 48 B vtable 0x6b5188, SimCameraEasyEvent 76 B vtable 0x6b5494). Their constructors are inline in a
// 1999 header that is not reconstructed (retail copies at 0x40726c and 0x40b754, in another file); here they are only
// declared, so the object calls them as externals. Member names are placeholders (confidence 10): retail copies them one
// dword at a time, which is all these functions show of them.
class SimCameraOrbitEvent : public SimEvent
{
public:
   int m20;                              // +0x20
   int m24;                              // +0x24
   int m28;                              // +0x28
   int m2c;                              // +0x2c; the event is 0x30 B

   SimCameraOrbitEvent();
};

class SimCameraEasyEvent : public SimEvent
{
public:
   int m20;                              // +0x20
   int m24;                              // +0x24
   int m28;                              // +0x28
   int m2c;                              // +0x2c
   int m30;                              // +0x30
   int m34;                              // +0x34 (the ctor takes the address of +0x34 and +0x40: probably two Point3F)
   int m38;                              // +0x38
   int m3c;                              // +0x3c
   int m40;                              // +0x40
   int m44;                              // +0x44
   int m48;                              // +0x48; the event is 0x4c B

   SimCameraEasyEvent();
};

// Stand-in for the SimObject-derived class of the 1999 file that owns the two handlers (probably PlayerManager, confidence 50;
// PlayerManagerEvents.h already declares that name without a base class, so a placeholder name is used until the file is whole).
// Retail evidence: `this`+0x44 is read as a SimManager (SimObject::manager), findObject / postCurrentEvent are called on it.
class PlayerManager_e6 : public SimObject
{
public:
   bool onSimCameraEasyEvent(const SimCameraEasyEvent *event);     // 0x422578, guessed name (confidence 30)
   bool onSimCameraOrbitEvent(const SimCameraOrbitEvent *event);   // 0x422680, guessed name (confidence 30)
};

#endif
