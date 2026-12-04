// Reconstruction (retail 1.000), Starsiege-only, part ul1 of esCSDelegate.cpp (kick 0x46009c, slot 37, exact). Names are GUESSES (see esCSDelegate.cpp).
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal of the code (C38)
#include "grdFile.h"
#include "simAction.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "tString.h"
#include "stringTable.h"
#include "m_point.h"
#include "m_qsort.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include "simNetObject.h"
#include "PlayerManager.h"
#include "esCSDelegate.h"
#include "memstrm.h"
#include <string.h>
#include <stdlib.h>


#define IDSTR_KICKED_MESG 0x1ff11
#define IDSTR_NONE_GIVEN 0x1ff12
#define IDSTR_NOT_SERVER 0x1ff13
#define IDSTR_BANNED_MSG 0x1ff14
#include "netPacketStream.h"
struct BanEntry { char *address; float expires; };
extern Vector<BanEntry> banList;
void addBan(const char *address, SimObject *object, int seconds, float expires);
// 0x46009c, slot 37 (Tribes has kick(playerId, reason)): disconnect a player with a message; the server only
void ESCSDelegate::kick(int playerId, const char *reason)
{
   if (isServer)
   {
      SimObject *obj = manager->findObject(playerId);
      Net::PacketStream *ps;
      if ((ps = dynamic_cast<Net::PacketStream *>(obj)) != 0)
      {
         playerManager->removeClient(playerId);
         if (!reason || !*reason)
            reason = SimTagDictionary::getString(IDSTR_NONE_GIVEN);
         char buf[512];
         sprintf(buf, SimTagDictionary::getString(IDSTR_KICKED_MESG), reason);
         ps->getVC()->disconnect((BYTE *) buf, strlen(buf) + 1);
         ps->connectionDied();
         ps->deleteObject();
      }
   }
   else
      Console->printf(SimTagDictionary::getString(IDSTR_NOT_SERVER));
}

