// Reconstruction (header of chatScheduler*.cpp; vehicle_m.h includes it for the Vehicle announcements, 2026-11-26). Not a 1999 header: where the 1999 source declared
// these classes is unknown. Retail 1.000, Starsiege-only; every class name is verified by retail RTTI (ChatEvent 0x288 B, ChannelEvent 0x2c B,
// ChatDispatcher 0x5c B, ChatScheduler 0x70 B); every member and method name below is a GUESS (confidence 0.2-0.4) read off the code.
//
// Layout evidence (retail 1.000 constructors 0x557654, 0x557c34, 0x557d4c, 0x55894c and the pack/unpack/record functions):
//  ChatEvent : SimEvent, type 0x450, vtable 0x6e8e60. 0x20 fromId (sent as fromId-0x800 in 10 bits: a client/manager id of the
//    0x800 range; 0x800 itself = the server/console), 0x24 dest (12 bits: 0 = everybody, 1..15 = team bit mask, >= 0x10 = one client id),
//    0x28 kind (byte, 4 bits), 0x2c tag (16 bits; the chat message's sound/format tag), 0x30 soundTag (SimTagDictionary id of a sound; the
//    0x558b9c player plays it when non-zero), 0x34 wave[0x41] (a wave file name, flag + 6-bit length), 0x75 text[0x201] (flag + 9-bit
//    length), 0x276 hasPos, 0x278 voiceId (32 bits), 0x27c pos[3] (3 x writeSignedFloat(x * 1/65536, 24)).
//  ChannelEvent : SimEvent, type 0x46c, vtable 0x6e8e2c: 0x20 channelId (16 bits), 0x24 command (2 bits: 0 limits, 1 mute+flush, 2 flush),
//    0x28 maxSounds (byte, sent minus 1 in 2 bits), 0x29 maxQueued (byte, sent minus 1 in 3 bits). Size 0x2c.
//  ChatDispatcher : SimObject, id 0x286, vtable 0x6e8dbc; VectorPtr<ChatEvent*> pending at +0x4c (ctor: Vector(5)). Size 0x5c.
//    Slots 23/24 (0x5c, 0x60) are the handlers of ChatEvent / ChannelEvent (processEvent 0x55846c calls them through the vtable).
//  ChatScheduler : SimObject, id 0x287, vtable 0x6e8d54; VectorPtr<ChatEvent*> history at +0x4c, VectorPtr<ChatChannel*> channels at +0x5c,
//    bool notifyDone at +0x6c. Size 0x70. ChatChannel is 0x30 B: id, maxSounds, maxQueued, muted, queue +0x10, sounds +0x20 (see below).
#ifndef _CHATSCHEDULER_P_H_
#define _CHATSCHEDULER_P_H_
#include "simBase.h"
#include "simEv.h"
#include "bitstream.h"
#include "streamio.h"
#include "netPacketStream.h"
#include "tVector.h"
#include "m_point.h"
#include "m_mat3.h"

#define ChatEventType        0x450    // retail ChatEvent::t tag and constructor; GUESS name
#define ChannelEventType     0x46c    // retail ChannelEvent::t tag; GUESS name
#define ChatDispatcherId     0x286
#define ChatSchedulerId      0x287

struct ChatEvent : public SimEvent
{
   int fromId;                  // +0x20
   unsigned int dest;           // +0x24
   unsigned char kind;          // +0x28
   int tag;                     // +0x2c
   int soundTag;                // +0x30
   char wave[0x41];             // +0x34
   char text[0x201];            // +0x75
   bool hasPos;                 // +0x276
   int voiceId;                 // +0x278
   Point3F pos;                 // +0x27c

   ChatEvent();                 // 0x557654
   ChatEvent(const ChatEvent &o) { *this = o; }   // inline in retail 0x557d78 etc.: base default init, vtable, then member-wise copy (Tribes SimMessageEvent has the same form)
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x5576c0
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x557a68
   DECLARE_PERSISTENT(ChatEvent);
};

struct ChannelEvent : public SimEvent
{
   int channelId;               // +0x20
   int command;                 // +0x24
   unsigned char maxSounds;     // +0x28
   unsigned char maxQueued;     // +0x29

   ChannelEvent();              // 0x557c34 (inline in retail)
   ChannelEvent(const ChannelEvent &o) { *this = o; }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x557c78
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x557ce4
   DECLARE_PERSISTENT(ChannelEvent);
};

class ChatDispatcher : public SimObject
{
public:
   VectorPtr<ChatEvent *> pending;     // +0x4c

   ChatDispatcher();                                           // 0x557d4c
   virtual bool onChatEvent(ChatEvent *ev);                    // slot 23, 0x557d78
   virtual bool onChannelEvent(ChannelEvent *ev);              // slot 24, 0x5580bc
   void printChat(ChatEvent *ev);                              // 0x55822c
   bool processEvent(const SimEvent *e);                       // slot 8, 0x55846c
   // 0x558490: the arguments are named by what actionCoordinator.h's callers pass (that header's declaration is the one the swapped
   // callers link against); in retail the sixth stack argument is a Point3F * and the fourth a wave name. p4/p5/p7/p8 see the cpp.
   void say(int dest, int tag, const char *text, int wave, int soundTag, float delay, int voiceId, int pos);   // was (sender, target, text, p4, p5, delay, p7, p8); retail types: wave is a const char *, pos a Point3F * (chatsch 2026-11-26), kept int so the callers' mangled name stays
   void split(int dest, int fromId, BYTE kind, int tag, const char *text, const char *wave, int soundTag, int voiceId, Point3F *pos);   // 0x558760 (argument order read off the retail code)
   DECLARE_PERSISTENT(ChatDispatcher);
};

class ChatScheduler : public SimObject
{
public:
   struct ChatChannel
   {
      int id;                              // +0x00 (the ChatEvent tag the channel serves)
      int maxSounds;                       // +0x04 (1)
      int maxQueued;                       // +0x08 (3)
      bool muted;                          // +0x0c
      VectorPtr<ChatEvent *> queue;        // +0x10
      VectorPtr<void *> sounds;            // +0x20 (sound handles)
      ChatChannel(int in_id) { id = in_id; maxSounds = 1; maxQueued = 3; muted = false; }   // retail: the vectors are constructed first, then the fields are stored
      ~ChatChannel() {}
   };
   VectorPtr<ChatEvent *> history;         // +0x4c
   VectorPtr<ChatChannel *> channels;      // +0x5c
   bool notifyDone;                        // +0x6c

   ChatScheduler();                        // 0x55894c
   ~ChatScheduler();                       // 0x55898c, slot 7
   bool processEvent(const SimEvent *e);   // slot 8, 0x559674 (twin ChatScheduler_559674.cpp)
   void onRemove();                        // slot 14, 0x5589cc
   void onGroupAdd();                      // slot 15, 0x558b08
   void onDeleteNotify(SimObject *obj);    // slot 18, 0x55959c
   void playQueued(ChatChannel *ch);       // 0x558b9c
   bool sub_558f2c(ChatEvent *ev);         // 0x558f2c (name used by vehicle_m.h's declaration)
   bool onChannelEvent(const ChannelEvent *ev);   // 0x559328
   bool onTimer(const SimMessageEvent *ev);       // 0x5594bc
   static ChatScheduler *find(SimManager *manager);   // inline (GUESS 0.5, 2026-11-30): the Tribes form `X::find(SimManager*)` (simInput.h:178);
                                                      // retail PlayerPacketStreamClient::onRemove 0x419e0c copies the manager into esi first,
                                                      // as an inline's parameter (the plain findObject call does not)
   DECLARE_PERSISTENT(ChatScheduler);
   friend void sub_5589e0(ChatScheduler *s);
};

inline ChatScheduler *ChatScheduler::find(SimManager *manager)
{
   return static_cast<ChatScheduler *>(manager->findObject(ChatSchedulerId));
}

// free functions of other files link under these names (swapped callers): see the cpp
void sub_5589e0(ChatScheduler *s);                 // 0x5589e0
Bool sub_557958(ChatEvent *e, StreamIO *s);        // 0x557958 (ChatEvent::readRecord; returns the stream status)
void sub_557824(ChatEvent *e, StreamIO *s);        // 0x557824 (ChatEvent::writeRecord)
void censorString(char *text);                     // 0x5596a4

#endif
