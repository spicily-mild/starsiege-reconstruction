// Reconstruction (partial file p2 of chatScheduler.cpp, retail 1.000): functions 0x557c78, 0x557ce4. See chatScheduler.cpp for the file bounds and the evidence.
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
