// Reconstruction (Starsiege-only; a partial file cut from esCSDelegate.cpp, retail 1.000 0x45ff3c-0x46009a; every name is a GUESS). Its one function is exact
// (scripts/part_move.py, 2026-12-05: early return on !firstPacket, a manager local and strncat (180th, lead; tools_lead_escs/gms.py)). Bounds and evidence of the whole file: esCSDelegate.cpp.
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
#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
#include "playerPacketStream_p.h"   // PlayerPacketStreamClient (2026-11-29: was the stand-in `class PlayerPSC` with PlayerPSC(bool) 0x4199e4 and sub_41a4dc 0x41a4dc;
#define IDSTR_UNKNOWN                   0x1fc77
#define IDSTR_MASTER_MOTD               0x1fd84
#define IDSTR_NEWER_VER_OF_STARSIEGE    0x1fd83

// 0x45ff3c (Tribes FearCSDelegate has none): a master server answered with its message of the day. Its first packet carries the
// newest game version ("V 001.000r" style) in the motd: when that is newer than ours the player is told; the rest of the motd is shown
extern const char *versionFormat;        // 0x6b76c8 (PlayerManager.cpp, GUESS 0.3)
void ESCSDelegate::gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket)
{
   if (!firstPacket)
      return;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && motd)
   {
      int major, minor, newMajor, newMinor;
      if (sscanf(versionString, versionFormat, &major, &minor) == 2)
      {
         if (sscanf(motd, versionFormat, &newMajor, &newMinor) == 2)
         {
            if (newMajor > major || (newMajor == major && newMinor > minor))
               playerManager->showPriorityMessage(SimTagDictionary::getString(IDSTR_NEWER_VER_OF_STARSIEGE));
         }
         if (strlen(motd) >= 10)
         {
            char buf[512];
            if (!name)
            {
               SimManager *m = manager;   // retail loads the manager before the tag id (strict 99.1% -> SAME-SHAPE, 180th, tools_lead_escs/gms.py)
               name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);
            }
            sprintf(buf, SimTagDictionary::getString(manager, IDSTR_MASTER_MOTD), name);
            int len = strlen(buf);
            const char *p = motd + 10;
            while (*p && isspace(*p))
               p++;
            if (*p)
            {
               strncat(buf + len, p, 511 - len);   // retail calls strncat (0x6a68f0, CW32MT strncat.ASM), not strncpy (180th: preflight)
               buf[511] = 0;
               playerManager->showPriorityMessage(buf);
            }
         }
      }
   }
}
