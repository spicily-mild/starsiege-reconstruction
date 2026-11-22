// Reconstruction (retail 1.000), Starsiege-only, PART 2 of esCSDelegate.cpp (retail 0x45fa54-0x45fdf7: ESCSDelegate::gotGameInfo, getGameInfo,
// gotPingInfo; 932 B, no literal data). The whole file (every function of the class) is recon/program/code/esCSDelegate.cpp, which holds the
// bounds evidence, the layout (recon/include/esCSDelegate.h) and the functions that do not match yet. Names are GUESSES (see the header).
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


extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp: the game version "V 001.000r")
extern char protocolTag[];               // 0x6c3ba7 ("es3a")

class Object281 : public SimObject       // the object 0x281 of the manager: the join / recruit screen's delegate (GUESS 0.2)
{
public:
   void sub_537104(ESCSDelegate::GameInfo *info);   // 0x537104
};

// 0x45fa54 (Tribes FearCSDelegate has no gotGameInfo): a game info reply arrived: read it and hand it to the join screen
void ESCSDelegate::gotGameInfo(const Parent::GameInfo &gameInfo)
{
   Object281 *screen = (Object281 *) manager->findObject(0x281);
   if (screen)
   {
      GameInfo info;
      if (readGameInfo(gameInfo, info) < 2)
         screen->sub_537104(&info);
   }
}

// 0x45fb84
int ESCSDelegate::getGameInfo(Parent::GameInfo &gameInfo, int maxDataSize, int dataLeftToRead)
{
   BitStream bs(gameInfo.data, maxDataSize);
   writeGameInfo(&bs, gameInfo.data);
   gameInfo.dataSize = bs.getBytePtr() - gameInfo.data;
   return 0;
}

// 0x45fbf8: a ping reply arrived (the first byte 0xfd, the name area holds "es3a", the status flags, the version and the host name):
// copy what it says into a GameInfo, ask for the full game info when the version matches, and hand it to the join screen
void ESCSDelegate::gotPingInfo(const PingInfo &pingInfo)
{
   if (pingInfo.gameType == 0xfd)
   {
      const char *name = pingInfo.name;
      if (!memcmp(name, protocolTag, 4))
      {
         GameInfo info;
         memcpy(info.version, name + 5, 10);
         info.version[10] = 0;
         memcpy(info.serverName, name + 0xf, 0x11);
         strcpy(info.address, pingInfo.address);
         info.ping = pingInfo.ping;
         info.numPlayers = pingInfo.playerCount;
         info.maxPlayers = pingInfo.maxPlayers;
         info.flags = (BYTE) name[4];
         info.pingOnly = true;
         if (!strcmp(info.version, versionString))
         {
            pushGameInfoRequest(pingInfo.address, pingInfo.ping);
            info.match = true;
         }
         else
            info.match = false;
         Object281 *screen = (Object281 *) manager->findObject(0x281);
         if (screen)
            screen->sub_537104(&info);
      }
   }
}
