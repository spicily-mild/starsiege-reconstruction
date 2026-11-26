// Reconstruction (partial file p1 of chatScheduler.cpp, retail 1.000): functions 0x5576c0, 0x557824, 0x557958, 0x557a68. See chatScheduler.cpp for the file bounds and the evidence.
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
#include <stdlib.h>

extern const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (PlayerManager.cpp)
namespace Sfx { float convertFromLinear(float vol); }              // 0x5afa68 (soundFX.cpp)
char *nextToken(char *str, char *&token, char *delim);   // 0x662878 (ircClient.cpp)
extern float posScale;   // 0x6e8c0c (65536.0f); defined in the file's data
extern float posInv;     // 0x6e8c10 (1.0f / posScale, set by the static initialiser 0x559774)
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp (GUESS: an inline helper)
static inline Sfx::Manager *findSfx(SimManager *m) { return (Sfx::Manager *) m->findObject(0x15); }   // GUESS: an inline helper
static inline void postTimer(SimObject *obj, SimTime when, int msg)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->time = when;
   ev->message = msg;
   obj->postEvent(ev, false);
}
static inline BYTE teamBit(int i) { return (i >= 0 && i < 4) ? (1 << i) : 0; }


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
