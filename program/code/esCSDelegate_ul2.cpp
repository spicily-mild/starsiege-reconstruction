// Reconstruction (retail 1.000), Starsiege-only, part ul2 of esCSDelegate.cpp (addBan 0x4602b8, exact (the BanEntry copy of the address is a strnew-like inline)). Names are GUESSES (see esCSDelegate.cpp).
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
inline char *dupStr(const char *s) { if (!s) return 0; return strcpy(new char[strlen(s) + 1], s); }
void addBan(const char *address, SimObject *object, int seconds, float expires)
{
   BanEntry e;
   e.address = dupStr(address);
   e.expires = expires;
   banList.push_back(e);
}
