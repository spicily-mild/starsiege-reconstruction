// Reconstruction (partial file p8 of chatScheduler.cpp, retail 1.000): functions 0x559328, 0x5594bc, 0x55959c, 0x559674. See chatScheduler.cpp for the file bounds and the evidence.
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
