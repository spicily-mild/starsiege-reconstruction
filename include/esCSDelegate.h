// Reconstruction (retail 1.000), Starsiege-only: ESCSDelegate, the game's client/server delegate (private header of
// recon/program/code/esCSDelegate*.cpp; nothing else includes it).
// File name esCSDelegate.h/.cpp is a GUESS (confidence 0.4: the class name is from the retail RTTI "ESCSDelegate", the Tribes
// counterpart is FearCSDelegate in tribes/program/code/FearCSDelegate.cpp).
// Layout from retail: RTTI ESCSDelegate 488 B (0x1e8), base Net::CSDelegate (212 B = 0xd4, recon/include/netCSDelegate.h),
// vtable 0x6c4330 (44 slots), secondary vtable 0x6c43e8 (the DNet::Session base at +0x4c). Members (names GUESSES, 0.3-0.5):
//   +0xd4  PlayerManager *playerManager   (processArguments 0x45c838 stores the new PlayerManager (alloc 0x4ec = 1260 B))
//   +0xd8  char address[256]              (simConnect 0x45e0cc copies the connect address here; onConnectionRejected/-Dropped
//                                          compare the dropped connection's address with it; simDisconnect clears the first byte)
//   +0x1d8 bool prefsChanged              (set by 0x45dff8 when the packet prefs were switched for a LOOPBACK connection, cleared by
//                                          0x45e084 which restores them; the constructor 0x4609f0 clears it)
//   +0x1dc int savedPacketRate, +0x1e0 int savedPacketSize   ($pref::PacketRate / $pref::PacketSize before the switch)
//   +0x1e4 UInt32 serverKey               (read by onAdd's call 0x460cc4 (a "random key" generator, not in this file), sent in the
//                                          server info packet and the query reply)
#ifndef _ESCSDELEGATE_H_
#define _ESCSDELEGATE_H_

#include "simBase.h"
#include "console.h"
#include "netCSDelegate.h"
#include "netPacketStream.h"
#include "netGhostManager.h"
#include "bitstream.h"
#include "tVector.h"
#include "PlayerManager.h"
#include <string.h>

class ESCSDelegate : public Net::CSDelegate
{
   typedef Net::CSDelegate Parent;
public:
   // the game info record a client keeps per server (RTTI ESCSDelegate::GameInfo, 184 B = 0xb8, with ESCSDelegate::GameInfo::PlayerInfo,
   // 28 B); filled by readGameInfo (0x45f6c8) from a game info reply or by gotPingInfo (0x45fbf8) from a ping reply, handed to the join /
   // recruit screen (object 0x281, 0x537104). Member names GUESSES (0.3); offsets from the readers/ctor in gotGameInfo 0x45fa54.
   struct GameInfo
   {
      struct PlayerInfo                  // 28 B
      {
         char name[0x17];                // +0 (the server cuts it to 22 characters)
         BYTE team;                      // +0x17
         int vehicle;                    // +0x18 (the player's vehicle definition id; sent by the game info reply, not the query reply)
      };
      char version[0x17];                // +0 (the game version the server sent: "V 001.000r"; `match` compares it with ours)
      char serverName[0x17];             // +0x17
      char address[41];                  // +0x2e (strcpy of the transport address; the constructor clears the first 22 bytes); 41, not 42: retail copies 41 bytes (rep movsd x10 + movsb at 0x536f32, 0x5375ce; joindel 2026-11-22); ping stays at +0x58 by alignment
      int ping;                          // +0x58
      bool valid;                        // +0x5c (the constructor sets it)
      bool pingOnly;                     // +0x5d (gotPingInfo sets it: the entry comes from a ping reply, no game info yet)
      bool b5e, b5f, b60;                // +0x5e..0x60
      char mission[0x17];                // +0x61 (the mission name; the game info reply has it, the ping reply does not)
      int cpuSpeed;                      // +0x78 (the server's +0x1e4)
      bool match;                        // +0x7c (same game version as ours)
      int flags;                         // +0x80 (bits: 1 password, 2 dedicated, 4 drop in progress, 8 mission started, 0x10 dynamix,
                                         //        0x20 won; from the ping reply's status byte or the game info reply's flags word)
      BYTE teamPlay;                     // +0x84 (2 = team play, else 1)
      int spawnLimit;                    // +0x88
      int fragLimit;                     // +0x8c
      int timeLimit;                     // +0x90
      int maxPlayers;                    // +0x94
      int numPlayers;                    // +0x98
      int techLevelLimit;                // +0x9c
      int combatValueLimit;              // +0xa0
      int massLimit;                     // +0xa4
      Vector<PlayerInfo> players;        // +0xa8

      GameInfo() : players(5)
      {
         valid = true;
         pingOnly = false;
         b5e = false;
         b5f = false;
         b60 = false;
         memset(version, 0, 22);
         memset(serverName, 0, 22);
         memset(mission, 0, 22);
         memset(address, 0, 22);
         ping = 0;
         cpuSpeed = 0;
         match = false;
         flags = 0;
         teamPlay = 0;
         spawnLimit = 0;
         fragLimit = 0;
         timeLimit = 0;
         maxPlayers = 0;
         numPlayers = 0;
         techLevelLimit = 0;
         combatValueLimit = 0;
         massLimit = 0;
      }
   };

   PlayerManager *playerManager;         // +0xd4
   char address[256];                    // +0xd8
   bool prefsChanged;                    // +0x1d8
   int savedPacketRate;                  // +0x1dc
   int savedPacketSize;                  // +0x1e0
   UInt32 cpuSpeed;                      // +0x1e4

   ~ESCSDelegate();
   bool processArguments(int argc, const char **argv);
   void addStreamClients(Net::PacketStream *ps);
   bool playDemo(const char *fileName);
   void simDisconnect();
   bool simConnect(const char *transportAddress);
   void onConnectionRequested(DNet::VC *vc, BYTE *data, int datalen);
   void onConnectionRejected(DNet::VC *vc, BYTE *data, int datalen);
   void onConnectionDropped(DNet::VC *vc, BYTE *data, int datalen, bool timeout);
   void onGameInfoPacket(const char *transportAddress, BYTE *data, int datalen);
   void kick(int playerId, const char *reason);
   bool onAdd();
   void onGhostAlwaysDone(Net::PacketStream *pstream);
   void onConnectionAccepted(DNet::VC *vc, BYTE *data, int datalen);
   void onConnectionError(Net::PacketStream *stream, const char *errorString);
   void getPingInfo(PingInfo &pingInfo);
   int getGameInfo(Parent::GameInfo &gameInfo, int maxDataSize, int dataLeftToRead);
   void gotPingInfo(const PingInfo &pingInfo);
   void gotGameInfo(const Parent::GameInfo &gameInfo);
   void gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket);
   void serverPingTimeout(const char *address);

   // non-virtual members (retail 0x45cecc, 0x45dff8, 0x45e084, 0x45f380, 0x45f6c8, 0x46040c, 0x460454; names GUESSES 0.3)
   void sendConnectInfo(DNet::VC *vc);
   void useLoopbackPrefs();
   void restorePrefs();
   void writeGameInfo(BitStream *bs, BYTE *start);
   void banKick(int playerId, int minutes, const char *reason);
   int readGameInfo(const Parent::GameInfo &in, GameInfo &out);
   bool findTransport(const char *name);
   bool activateTransport(const char *name, int port);

   DECLARE_PERSISTENT(ESCSDelegate);
};

#endif
