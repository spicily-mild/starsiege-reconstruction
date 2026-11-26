// Reconstruction (partial file p5 of chatScheduler.cpp, retail 1.000): functions 0x558760. See chatScheduler.cpp for the file bounds and the evidence.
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
