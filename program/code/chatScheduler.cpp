// Reconstruction (retail 1.000, Starsiege-only): the chat code ChatEvent / ChannelEvent / ChatDispatcher / ChatScheduler.
// All member names are GUESSES (0.2-0.4), see chatScheduler_p.h; class names are verified by retail RTTI.
//
// FILE BOUNDS (evidence). First function: the wrapper 0x5575f8 (60 B; it calls ChatDispatcher::say 0x558490 through the manager's
// findObject(0x286)); the three siblings 0x557584 / 0x5575c0 (below the limit of this run) and 0x559f34 / 0x559f70 / 0x559fa8 are
// the same family: Borland emits the non-inlined inline members of a header (here the chat "say" helpers) around the file's code.
// Below 0x5575f8 are the Vector<T> instances (48/28/152 B triples 0x557148-0x5574ec) of the SaveGame file (SaveGame_p2.cpp says
// its Vector constructors 0x5573ec/0x5574d0 lie there), so SaveGame's file ends at 0x5575f8 at the latest. The first class code is the four
// Persistent::Base_vfunc_5 stubs 0x557634-0x55764c (they return the address of each class's static TaggedClass `t`, 0x6e89ac...), then the
// ChatEvent constructor 0x557654. Last class code before the file's static-initialiser and template tail: ChatScheduler::onDeleteNotify
// 0x55959c, processEvent 0x559674, censorString 0x5596a4; then 0x559774 (static initialiser of the four TaggedClass objects 0x6e89ac,
// 0x6e8a44, 0x6e8adc, 0x6e8b74 and of the float 1/65536), the type-descriptor blocks 0x559980 / 0x559b18, template instances
// (VectorPtr<ChatEvent*>, VectorPtr<ChatChannel*> dtors/ctors 0x559b84...) and the four TaggedClass<T> create/dump blocks up to
// 0x559e20 (+28 B = 0x559e3c); 0x559e3c (248 B, TaggedClass<ChatEvent> slot 2) and the three wrappers 0x559f34-0x559fe4 close it.
// 0x559fe4 is the file end of this run (the next function starts another file). The data used lies 0x6e89ac-0x6e8e64
// (tag objects, strings, 1/65536, vtables of the four classes).
//
// Several functions are called under other names by swapped callers: ChatEvent::ChatEvent (vehicle_m.h), ChatDispatcher::say
// (actionCoordinator.h), sub_5589e0 / sub_557958 / sub_557824 (playerPacketStream_p.h), ChatScheduler::sub_558f2c (vehicle_m.h),
// censorString (PlayerManager.cpp). The real names are the guessed ones noted on the line.
#include "chatScheduler_p.h"
#include "simGame.h"
#include "simTagDictionary.h"
#include "soundFX.h"
#include "console.h"
#include "PlayerManager.h"
#include "playerPacketStream_p.h"
#include "ircClient.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

extern const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (PlayerManager.cpp)
namespace Sfx { float convertFromLinear(float vol); }              // 0x5afa68 (soundFX.cpp)
char *nextToken(char *str, char *&token, char *delim);   // 0x662878 (ircClient.cpp)

// ---- the 'say' wrappers (0x5575f8, 0x559f34, 0x559f70, 0x559fa8; no callers in retail) ----
// 0x5575f8
void chatSayA(SimManager *m, int dest, int tag, const char *text, const char *wave, int voice, int pos)
{
   ChatDispatcher *cd = (ChatDispatcher *) m->findObject(ChatDispatcherId);
   cd->say(dest, tag, text, (int) wave, 0, 0.0f, voice, pos);
}

// ---- ChatEvent ----
static float posScale = 65536.0f;       // 0x6e8c0c
static float posInv = 1.0f / posScale;  // 0x6e8c10

// 0x557634 / 0x55763c / 0x557644 / 0x55764c: getClass() of the four classes (the definitions of the static `t` objects are at the end)
#define GETCLASS_ONLY(aClass) Persistent::AbstractTaggedClass *aClass::getClass() { return &aClass::t; }
GETCLASS_ONLY(ChatEvent)
GETCLASS_ONLY(ChannelEvent)
GETCLASS_ONLY(ChatDispatcher)
GETCLASS_ONLY(ChatScheduler)

// 0x557654
ChatEvent::ChatEvent()
{
   type = ChatEventType;
   fromId = 0;
   dest = 0;
   kind = 0;
   wave[0] = 0;
   soundTag = 0;
   text[0] = 0;
   hasPos = false;
   pos.set(0, 0, 0);
}

// 0x5576c0
void ChatEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeInt(dest, 12);
   bs->writeInt((unsigned)fromId - 0x800, 10);
   bs->writeInt(kind, 4);
   bs->writeInt(tag, 16);
   if (bs->writeFlag(wave[0] != 0))
   {
      int n = strlen(wave);
      bs->writeInt(n, 6);
      bs->write(n, wave);
   }
   if (bs->writeFlag(text[0] != 0))
   {
      int n = strlen(text);
      bs->writeInt(n, 9);
      bs->write(n, text);
   }
   if (bs->writeFlag(hasPos))
   {
      bs->writeInt(voiceId, 32);
      bs->writeSignedFloat(pos.x * posInv, 24);
      bs->writeSignedFloat(pos.y * posInv, 24);
      bs->writeSignedFloat(pos.z * posInv, 24);
   }
}

// 0x557824 (ChatEvent::writeRecord, GUESS 0.3): the recording form
void sub_557824(ChatEvent *e, StreamIO *s)
{
   int a = e->dest;
   s->write(4, &a);
   int b = e->fromId;
   s->write(4, &b);
   unsigned char c = e->kind;
   s->write(1, &c);
   int d = e->tag;
   s->write(4, &d);
   int n = strlen(e->wave);
   s->write(4, &n);
   if (strlen(e->wave) > 0)
      s->write(strlen(e->wave), e->wave);
   int m = strlen(e->text);
   s->write(4, &m);
   if (strlen(e->text) > 0)
      s->write(strlen(e->text), e->text);
   char flag = e->hasPos;
   s->write(1, &flag);
   if (e->hasPos)
   {
      int v = e->voiceId;
      s->write(4, &v);
      s->write(12, &e->pos);
   }
}

// 0x557958 (ChatEvent::readRecord, GUESS 0.3; script evidence: "recording sub 9"). Retail returns the stream status (Bool); the
// declaration in playerPacketStream_p.h says void (its caller ignores the value; the mangled name has no return type).
Bool sub_557958(ChatEvent *e, StreamIO *s)   // retail returns the status of the last read (eax); was void (2026-11-26)
{
   s->read(&e->dest);
   s->read(&e->fromId);
   s->read(&e->kind);
   s->read(&e->tag);
   int n;
   s->read(&n);
   if (n > 0)
      s->read(n, e->wave);
   e->wave[n] = 0;
   s->read(&n);
   if (n > 0)
      s->read(n, e->text);
   e->text[n] = 0;
   Bool ok = s->read(&e->hasPos);
   if (e->hasPos)
   {
      s->read(&e->voiceId);
      ok = s->read(12, &e->pos);
   }
   return ok;
}

// 0x557a68
void ChatEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   dest = bs->readInt(12);
   fromId = bs->readInt(10) + 0x800;
   kind = bs->readInt(4);
   tag = bs->readInt(16);
   if (bs->readFlag())
   {
      int n = bs->readInt(6);
      bs->read(n, wave);
      wave[n] = 0;
   }
   if (bs->readFlag())
   {
      int n = bs->readInt(9);
      bs->read(n, text);
      text[n] = 0;
   }
   if (bs->readFlag())
   {
      hasPos = true;
      voiceId = bs->readInt(32);
      pos.x = bs->readSignedFloat(24) * posScale;
      pos.y = bs->readSignedFloat(24) * posScale;
      pos.z = bs->readSignedFloat(24) * posScale;
   }
}

// ---- ChannelEvent ----
// 0x557c34
ChannelEvent::ChannelEvent()
{
   type = ChannelEventType;
   channelId = 0;
   maxSounds = 1;
   maxQueued = 3;
}

// 0x557c78
void ChannelEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeInt(channelId, 16);
   bs->writeInt(command, 2);
   if (command == 0)
   {
      bs->writeInt(maxSounds - 1, 2);
      bs->writeInt(maxQueued - 1, 3);
   }
}

// 0x557ce4
void ChannelEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   channelId = bs->readInt(16);
   command = bs->readInt(2);
   if (command == 0)
   {
      maxSounds = bs->readInt(2) + 1;
      maxQueued = bs->readInt(3) + 1;
   }
}

// ---- ChatDispatcher ----
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp (GUESS: an inline helper)
// 0x557d4c
ChatDispatcher::ChatDispatcher()
{
   id = ChatDispatcherId;
}

// 0x557d78 (slot 23): forwards a chat event to the clients its destination names, then prints it
bool ChatDispatcher::onChatEvent(ChatEvent *ev)
{
   if (ev->dest < 0x10)
   {
      PlayerManager *pm = findPM(manager);
      for (PlayerManager::PlayerRep **it = pm->clients.begin(); it != pm->clients.end(); it++)
      {
         if ((ev->dest == 0 || (ev->dest & (*it)->team)) && ev->fromId != (*it)->id)
         {
            ChatEvent *c = new ChatEvent(*ev);
            c->flags.set(SimEvent::Guaranteed);
            c->flags.set(SimEvent::Ordered);
            c->address.set(ChatSchedulerId, (*it)->id);
            manager->postCurrentEvent(c);
         }
      }
   }
   else
   {
      ChatEvent *c = new ChatEvent(*ev);
      c->flags.set(SimEvent::Guaranteed);
      c->flags.set(SimEvent::Ordered);
      c->address.set(ChatSchedulerId, ev->dest);
      manager->postCurrentEvent(c);
   }
   printChat(ev);
   return true;
}

// 0x5580bc (slot 24): the server forwards a channel event to every client
bool ChatDispatcher::onChannelEvent(ChannelEvent *ev)
{
   SimManager *srv = SimGame::get()->getManager(SimGame::SERVER);
   if (srv == manager)
   {
      PlayerManager *pm = findPM(manager);
      for (PlayerManager::PlayerRep **it = pm->clients.begin(); it != pm->clients.end(); it++)
      {
         ChannelEvent *c = new ChannelEvent(*ev);
         c->flags.set(SimEvent::Guaranteed);
         c->flags.set(SimEvent::Ordered);
         c->address.set(ChatSchedulerId, (*it)->id);
         manager->postCurrentEvent(c);
      }
   }
   return true;
}

// 0x55822c: prints a chat event to the console (GUESS name); 0x2006c is the console prefix tag, 0x20063 "all", 0x20064 "unknown"
static inline BYTE teamBit(int i) { return (i >= 0 && i < 4) ? (1 << i) : 0; }   // the one-bit team mask of team i (inline in retail)

void ChatDispatcher::printChat(ChatEvent *ev)
{
   if (ev->fromId != 0x800)
   {
      PlayerManager *pm = findPM(manager);
      PlayerManager::PlayerRep *from = pm->findClient(ev->fromId);
      const char *fromName = from ? from->name : SimTagDictionary::getString(0x20064);
      char teams[0x40];
      const char *destName;
      if (ev->dest < 0x10)
      {
         if (ev->dest == 0xf || ev->dest == 0)
            destName = SimTagDictionary::getString(0x20063);
         else
         {
            teams[0] = 0;
            destName = teams;
            for (int i = 0; i < 4; i++)
            {
               if (teamBit(i) & ev->dest)
               {
                  if (teams[0])
                     strcat(teams, ",");
                  strcat(teams, getTeamName(teamBit(i), manager));
               }
            }
         }
      }
      else
      {
         PlayerManager *pm2 = findPM(manager);
         PlayerManager::PlayerRep *to = pm2->findClient(ev->dest);
         destName = to ? to->name : SimTagDictionary::getString(0x20064);
      }
      const char *prefix = SimTagDictionary::getString(0x2006c);
      if (ev->text[0] && ev->soundTag)
         Console->printf("%s %s->%s: (%s) %s", prefix, fromName, destName, SimTagDictionary::getString(ev->soundTag), ev->text);
      if (ev->text[0] && ev->wave[0])
         Console->printf("%s %s->%s: (%s) %s", prefix, fromName, destName, ev->wave, ev->text);
      else if (ev->text[0])
         Console->printf("%s %s->%s: %s", prefix, fromName, destName, ev->text);
      else if (ev->soundTag)
         Console->printf("%s %s->%s: (%s)", prefix, fromName, destName, SimTagDictionary::getString(ev->soundTag));
      else if (ev->wave[0])
         Console->printf("%s %s->%s: (%s)", prefix, fromName, destName, ev->wave);
   }
}

// 0x55846c (slot 8)
bool ChatDispatcher::processEvent(const SimEvent *e)
{
   switch (e->type)
   {
      case ChatEventType: return onChatEvent((ChatEvent *) e);
      case ChannelEventType: return onChannelEvent((ChannelEvent *) e);
   }
   return SimObject::processEvent(e);
}

// 0x558490. The declaration is the one actionCoordinator.h's callers link against (sender, target, text, p4, p5, delay, p7, p8); in retail
// (read off the code) the roles are: sender = dest (team mask or client id), target = tag, text, p4 = wave name (a const char *), p5 = soundTag,
// delay, p7 = voiceId, p8 = a Point3F * position (or 0). The two pointers are passed as int and cast back here.
void ChatDispatcher::say(int sender, int target, const char *text, int p4, int p5, float delay, int p7, int p8)
{
   IRCClient *irc;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      split(sender, manager->getId(), 0, target, text, (const char *) p4, p5, p7, (Point3F *) p8);
      while (pending.size() != 0)
      {
         if (delay == 0.0f)
         {
            onChatEvent(pending.first());
            delete pending.first();
         }
         else
         {
            pending.first()->flags.set(SimEvent::Guaranteed);
            pending.first()->flags.set(SimEvent::Ordered);
            pending.first()->address.set(ChatDispatcherId, 0x800);
            pending.first()->time = manager->getCurrentTime() + delay;
            manager->postEvent(pending.first(), false);
         }
         pending.pop_front();
      }
   }
   else if (text && *text == '/' && (irc = (IRCClient *) manager->findObject(0x2e)))
   {
      char buf[0x201];
      char *rest;
      strncpy(buf, text + 1, 0x200);
      buf[0x200] = 0;
      irc->send(nextToken(buf, rest, " /"), rest);
   }
   else
   {
      BYTE team = 0;
      PlayerManager *pm = findPM(manager);
      PlayerManager::PlayerRep *me = pm->findClient(manager->getId());
      if (me)
         team = me->team;
      split(sender, manager->getId(), team, target, text, (const char *) p4, p5, p7, (Point3F *) p8);
      while (pending.size() != 0)
      {
         ChatEvent *ev = pending.first();
         pending.pop_front();
         if (isdigit(ev->wave[0]))
         {
            ev->soundTag = atoi(ev->wave);
            ev->wave[0] = 0;
         }
         ((ChatScheduler *) manager->findObject(ChatSchedulerId))->sub_558f2c(ev);
         if (ev->dest != ev->fromId)
         {
            ev->flags.set(SimEvent::Guaranteed);
            ev->flags.set(SimEvent::Ordered);
            ev->address.set(ChatDispatcherId, 0x800);
            ev->time = manager->getCurrentTime() + delay;
            manager->postCurrentEvent(ev);
            if (ev->dest > 0xf || ev->dest == 0 || (team & ev->dest))
            {
               PlayerPacketStreamClient *pps = (PlayerPacketStreamClient *) manager->findObject(0x27c);
               if (pps)
                  pps->recordChat(ev);
            }
         }
      }
   }
}

// 0x558760: builds the ChatEvents for one message (text longer than 0x200 is cut at a space) into `pending`. The argument order is
// read off the retail code (stack arguments pushed in declaration order: kind first, pos last).
void ChatDispatcher::split(int dest, int fromId, BYTE kind, int tag, const char *text, const char *wave, int soundTag, int voiceId, Point3F *pos)
{
   pending.clear();
   ChatEvent *ev;
   while (text && strlen(text) > 0x200)
   {
      ev = new ChatEvent;
      char *cut;
      for (cut = (char *) text + 0x200; cut > text && *cut != ' '; cut--)
         ;
      if (cut == text)
      {
         strncpy(ev->text, text, 0x200);
         ev->text[0x200] = 0;
         text += 0x200;
      }
      else
      {
         strncpy(ev->text, text, cut - text);
         ev->text[cut - text] = 0;
         text = cut + 1;
      }
      ev->dest = dest;
      ev->fromId = fromId;
      ev->tag = tag;
      ev->kind = kind;
      pending.push_back(ev);
   }
   ev = new ChatEvent;
   ev->dest = dest;
   ev->fromId = fromId;
   ev->tag = tag;
   ev->kind = kind;
   if (soundTag)
      ev->soundTag = soundTag;
   else if (wave)
      strcpy(ev->wave, wave);
   if (text)
      strcpy(ev->text, text);
   if (pos)
   {
      ev->hasPos = true;
      ev->voiceId = voiceId;
      ev->pos = *pos;
   }
   pending.push_back(ev);
}

// ---- ChatScheduler ----
static inline Sfx::Manager *findSfx(SimManager *m) { return (Sfx::Manager *) m->findObject(0x15); }   // GUESS: an inline helper
// 0x55894c
ChatScheduler::ChatScheduler()
{
   id = ChatSchedulerId;
   notifyDone = false;
}

// 0x55898c
ChatScheduler::~ChatScheduler()
{
}

// 0x5589cc
void ChatScheduler::onRemove()
{
   SimObject::onRemove();
   sub_5589e0(this);
}

// 0x5589e0: deletes every channel with its queued events and playing sounds, and the history
void sub_5589e0(ChatScheduler *s)
{
   while (s->channels.size() != 0)
   {
      ChatScheduler::ChatChannel *ch = s->channels.last();
      while (ch->queue.size() != 0)
      {
         delete ch->queue.last();
         ch->queue.decrement();
      }
      Sfx::Manager *sfx = findSfx(s->manager);
      while (ch->sounds.size() != 0)
      {
         sfx->selectHandle(ch->sounds.last());
         sfx->stop();
         ch->sounds.decrement();
      }
      delete s->channels.last();
      s->channels.decrement();
   }
   while (s->history.size() != 0)
   {
      delete s->history.last();
      s->history.decrement();
   }
}

// the timer event the scheduler posts to itself (an inline helper in retail: the arguments are evaluated before the allocation)
static inline void postTimer(SimObject *obj, SimTime when, int msg)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->time = when;
   ev->message = msg;
   obj->postEvent(ev, false);
}

// 0x558b08 (slot 15)
void ChatScheduler::onGroupAdd()
{
   SimObject::onGroupAdd();
   postTimer(this, manager->getCurrentTime() + 2.0f, (int) this);
}

// 0x558b9c (name GUESS 0.4, 2026-11-30: build 0230 0x52e78c prints "ChatScheduler::updateChannel: %i/%s", same call shape; was playQueued): plays queued events of one channel while it has free sound slots
void ChatScheduler::playQueued(ChatChannel *ch)
{
   Sfx::Manager *sfx = findSfx(manager);
   for (void **it = ch->sounds.begin(); it != ch->sounds.end(); )
   {
      sfx->selectHandle(*it);
      if (sfx->isDone())
         ch->sounds.erase(it);
      else
         it++;
   }
   while (ch->sounds.size() < ch->maxSounds && ch->queue.size() != 0)
   {
      ChatEvent *ev = ch->queue.first();
      ch->queue.pop_front();
      if (ev->wave[0] || ev->soundTag)
      {
         void *h;
         if (ev->soundTag == 0)
         {
            const char *name = stringTable.lookup(ev->wave, false);
            if (ev->hasPos)
            {
               TMat3F tm;
               tm.identity();
               Point3F v(0, 0, 0);
               tm.p = ev->pos;
               h = sfx->playAt(name, 1.0f, sfx->findProfile(ev->voiceId), tm, v);
            }
            else
               h = sfx->play(name, 1.0f, sfx->findProfile(0x6ddd1));
            if (h)
            {
               sfx->selectHandle(h);
               sfx->setVolume(Sfx::convertFromLinear(Sfx::Manager::sm_2dVolumeAtten));
            }
         }
         else
         {
            h = sfx->play((DWORD) ev->soundTag);
            if (h)
            {
               sfx->selectHandle(h);
               sfx->setVolume(Sfx::convertFromLinear(Sfx::Manager::sm_2dVolumeAtten));
            }
         }
         if (h)
            ch->sounds.push_back(h);
      }
      if (ev->text[0] == 0)
         delete ev;
      else
      {
         if (Console->getBoolVariable("$pref::ChatCensor", false))
            censorString(ev->text);
         history.push_front(ev);
         if (history.size() > 30)
         {
            delete history.last();
            history.decrement();
         }
         SimObject *hud = manager->findObject(0x27f);
         if (!hud)
            hud = manager->findObject(0x27a);
         (void) hud;
      }
   }
}

// 0x558f2c (called by Vehicle::announce and the dispatcher): queues a chat event on its channel
bool ChatScheduler::sub_558f2c(ChatEvent *ev)
{
   ChatChannel *ch = 0;
   for (ChatChannel **it = channels.begin(); it != channels.end(); it++)
   {
      if (ev->tag == (*it)->id)
      {
         ch = *it;
         break;
      }
   }
   if (ch && ch->muted)
      return true;
   if (!ch)
   {
      ch = new ChatChannel(ev->tag);
      channels.push_back(ch);
   }
   if (ch->queue.size() < ch->maxQueued)
      ch->queue.push_back(new ChatEvent(*ev));
   else
   {
      ChatEvent *last = ch->queue.last();
      bool same;
      if (ev->soundTag == 0)
         same = strcmp(ev->wave, last->wave) == 0;
      else
         same = ev->soundTag == last->soundTag;
      if (same && strcmp(ev->text, last->text) == 0)
         return true;
      if (ch->queue.first())
         delete ch->queue.first();
      ch->queue.pop_front();
      ch->queue.push_back(new ChatEvent(*ev));
   }
   playQueued(ch);
   return true;
}

// 0x559328
bool ChatScheduler::onChannelEvent(const ChannelEvent *ev)
{
   ChatChannel **it;
   for (it = channels.begin(); it != channels.end(); it++)
      if (ev->channelId == (*it)->id && !(*it)->muted)
         break;
   if (it == channels.end())
      return true;
   switch (ev->command)
   {
      case 0:
         (*it)->maxSounds = ev->maxSounds;
         (*it)->maxQueued = ev->maxQueued;
         break;
      case 1:
         while ((*it)->queue.size() != 0)
         {
            delete (*it)->queue.last();
            (*it)->queue.decrement();
         }
         while ((*it)->sounds.size() != 0)
         {
            Sfx::Manager *sfx = findSfx(manager);
            sfx->selectHandle((*it)->sounds.last());
            sfx->stop();
            (*it)->sounds.decrement();
         }
         (*it)->muted = true;
         break;
      case 2:
         while ((*it)->queue.size() != 0)
         {
            delete (*it)->queue.last();
            (*it)->queue.decrement();
         }
         while ((*it)->sounds.size() != 0)
         {
            Sfx::Manager *sfx = findSfx(manager);
            sfx->selectHandle((*it)->sounds.last());
            sfx->stop();
            (*it)->sounds.decrement();
         }
         break;
   }
   return true;
}

// 0x5594bc
bool ChatScheduler::onTimer(const SimMessageEvent *ev)
{
   bool r;
   if (ev->message != (int) this)
      r = false;
   else
   {
      if (!notifyDone)
      {
         SimObject *pps = manager->findObject(0x27c);
         if (pps)
         {
            pps->deleteNotify(this);
            notifyDone = true;
         }
      }
      for (ChatChannel **it = channels.begin(); it != channels.end(); it++)
         playQueued(*it);
      postTimer(this, manager->getCurrentTime() + 2.0f, (int) this);
      r = true;
   }
   return r;
}

// 0x55959c (slot 18)
void ChatScheduler::onDeleteNotify(SimObject *obj)
{
   SimObject::onDeleteNotify(obj);
   if (obj->getId() == 0x27c)
   {
      while (channels.size() != 0)
      {
         ChatChannel **last = channels.end() - 1;
         while ((*last)->queue.size() != 0)
         {
            delete (*last)->queue.last();
            (*last)->queue.decrement();
         }
         while ((*last)->sounds.size() != 0)
         {
            Sfx::Manager *sfx = findSfx(manager);
            sfx->selectHandle((*last)->sounds.last());
            sfx->stop();
            (*last)->sounds.decrement();
         }
         channels.decrement();
      }
   }
}

// 0x559674 (the twin recon/twins/int/code/ChatScheduler_559674.cpp holds the same function)
bool ChatScheduler::processEvent(const SimEvent *e)
{
   switch (e->type)
   {
      case 0x401: return onTimer((const SimMessageEvent *) e);
      case ChatEventType: return sub_558f2c((ChatEvent *) e);
      case ChannelEventType: return onChannelEvent((const ChannelEvent *) e);
   }
   return SimObject::processEvent(e);
}

// 0x5596a4: replaces every word of $censor::word0, 1, ... in the text by symbols of "%!#@&;*^~" (callers: PlayerManager.cpp)
void censorString(char *text)
{
   const char *sym = "%!#@&;*^~";
   int symLen = strlen(sym);
   int k = 0;
   for (int w = 0; ; w++)
   {
      char name[80];
      sprintf(name, "$censor::word%d", w);
      const char *word = Console->getVariable(name);
      if (!*word)
         return;
      for (char *p = text; *p; p++)
      {
         char *t = p;
         const char *wp = word;
         while (*wp && *t && tolower(*t) == *wp)
         {
            wp++;
            t++;
         }
         if (!*wp)
         {
            for (wp = word, t = p; *wp; wp++)
               *t++ = sym[k++ % symLen];
            p = t;
         }
         if (!*t)
            break;
      }
   }
}

// the four TaggedClass objects (static initialiser 0x559774; data 0x6e89ac, 0x6e8a44, 0x6e8adc, 0x6e8b74)
Persistent::TaggedClass<ChatEvent> ChatEvent::t(ChatEventType);
Persistent::TaggedClass<ChannelEvent> ChannelEvent::t(ChannelEventType);
Persistent::TaggedClass<ChatDispatcher> ChatDispatcher::t(ChatDispatcherId);
Persistent::TaggedClass<ChatScheduler> ChatScheduler::t(ChatSchedulerId);
