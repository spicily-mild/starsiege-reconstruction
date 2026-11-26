// Reconstruction (partial file p3 of chatScheduler.cpp, retail 1.000): functions 0x557d78. See chatScheduler.cpp for the file bounds and the evidence.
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
