// Reconstruction (retail 1.000), Starsiege-only, PART 3 of esCSDelegate.cpp (retail 0x460350-0x460453: the banned-address helpers
// expireBans 0x460350 and findBan 0x4603c8 and ESCSDelegate::findTransport 0x46040c; 260 B, no literal data; addBan 0x4602b8 does not match yet). The whole file is
// recon/program/code/esCSDelegate.cpp (bounds evidence, layout, the functions that do not match yet). Names are GUESSES (see the header).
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


struct BanEntry { char *address; float expires; };
extern Vector<BanEntry> banList;         // 0x71eee8 (defined in esCSDelegate.cpp's static data; GUESS 0.4)

// 0x4602b8 (name GUESS 0.4; the second and third arguments are not used by the body)
// 0x460350 (GUESS 0.4): removes the bans that ran out
void expireBans(float now)
{
   for (int i = banList.size() - 1; i >= 0; i--)
   {
      if (banList[i].expires <= now)
      {
         delete [] banList[i].address;
         banList.erase(i);
      }
   }
}

// 0x4603c8 (GUESS 0.4): is the address banned (the expiry time comes back)
bool findBan(const char *address, float &expires)
{
   for (int i = 0; i < banList.size(); i++)
   {
      if (!stricmp(banList[i].address, address))
      {
         expires = banList[i].expires;
         return true;
      }
   }
   return false;
}

// 0x46040c (name GUESS 0.3; called by the recruit and join screens): is a transport of that name active
bool ESCSDelegate::findTransport(const char *name)
{
   for (int i = 0; i < transportList.size(); i++)
   {
      if (!strcmp(name, transportList[i]->getName()))
         return true;
   }
   return false;
}
