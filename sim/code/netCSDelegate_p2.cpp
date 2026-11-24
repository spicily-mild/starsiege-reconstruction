// netCSDelegate part 2: retail 0x66cf14 .. end of the 1999 file (sendHeartbeat onward)
#include "netCSDelegate.h"
#include "netPacketStream.h"
#include "netGhostManager.h"
#include "netEventManager.h"
#include "console.h"
#include "link.h"


#define Heartbeat_Frequency (120)   // how often to send heartbeat, in seconds


namespace Net
{

void translateTransportAddress(const char *src, char *dest);

struct Addr
{
   char address[256];
};

extern Vector<Addr> timedoutList;
extern bool gInJoinScreen;   // 0x713dd4 (defined with JoinDelegate; GUESS 0.2)

//------------------------------------------------------------------------------

Persistent::TaggedClass<Net::CSDelegate> Net::CSDelegate::t;   // second half of IMPLEMENT_PERSISTENT (getClass is in part 1)

// retail 1.000: the definition follows IMPLEMENT_PERSISTENT (static-initialiser order, retail 0x66db09); processLists (part 1) uses it as an extern
Vector<Addr> timedoutList;

//------------------------------------------------------------------------------

void CSDelegate::sendHeartbeat()
{
   //first check the pref, see if the host is public
   if (! strcmp(Console->getVariable("Server::HostPublicGame"), ""))
      Console->setVariable("Server::HostPublicGame", "TRUE");
   
   // send another heartbeat in a couple minutes:
   SimMessageEvent::post(this, manager->getCurrentTime() + Heartbeat_Frequency, 2);
   sendingHeartbeat = true;
   
   //...unless of course we're not hosting a public game...
   // retail 1.000: a string compare against "FALSE" (Tribes: getBoolVariable)
   if (!stricmp(Console->getVariable("Server::HostPublicGame"), "FALSE"))
      return;
   
   // retail 1.000: no executef("checkMasterTranslation") here (added after 1.000)
   int i = 1;
   for(;;)
   {
      char varName[32];
      sprintf(varName, "inet::Master%d", i);
      const char *address = Console->getVariable(varName);

      if(address[0] == 0)
         break;

      Packet packet(MasterServerHeartbeat, 0);
      send(address, (UInt8 *)&packet, Packet::BaseSize);
      Console->dbprintf(2, "SimNET: Sending heartbeat to master %s.", address);
      i++;
   }
}

//------------------------------------------------------------------------------

void CSDelegate::onGameInfoPacket(const char *transportAddress, BYTE *data, int datalen)
{
   Packet *packet = reinterpret_cast<Packet *>(data);

   // check if we got the game info response:
   if (packet->version != Packet::Version)
      return;

   switch (packet->type)
   {
      case PingInfoQuery: {
         // someone is asking this server to acknowledge its existence
         if (!isServer)
            return;
         PingInfo pingInfo;
         getPingInfo(pingInfo);
         Packet outPacket(PingInfoResponse, packet->key);
         outPacket.packet_tot = pingInfo.gameType;
         outPacket.id = (pingInfo.playerCount << 8) | pingInfo.maxPlayers;
         pingInfo.name[31] = '\0';
         memcpy(outPacket.data, pingInfo.name, 32);
         send(transportAddress, (UInt8 *)&outPacket, Packet::BaseSize + 32);
         Console->dbprintf(3, "SimNET: Got ping request from %s", transportAddress);
         break;
      }

      case PingInfoResponse: {
         if (isServer)
            return;
         // got a ping back from a game server
         // retail 1.000: also skipped while the join screen is up (byte 0x713dd4, set by JoinDelegate::onAdd/onRemove; name GUESS 0.2, as in joinDelegate.cpp)
         if(!gInJoinScreen && !pingList.size())
            break; // if the broadcast has timed out, or anything's been cancelled... progress no farther
         PingEntry *pingEntry = findPingEntry(transportAddress, 0);
         if (pingEntry == NULL) {
            // An anonymous ping response, probably someone responding to a broadcast,
            // we could capture their data but we won't know their ping, so start over
            // if it was already timed out, ignore it.
            for (int i = 0; i < timedoutList.size(); i++)
               if (strcmp(timedoutList[i].address, transportAddress) == 0)
                  break;   // retail 1.000: break (Tribes: return), so the request is pushed anyway

            pushPingInfoRequest(transportAddress);
            
            break;
         }
            
         if (pingEntry->key != packet->key)
            // this must be from a retry that turned out unecessary
            return;
            
         // extract game info
         PingInfo pingInfo;
         pingInfo.gameType = packet->packet_tot;
         pingInfo.playerCount = (packet->id >> 8)&0xff;
         pingInfo.maxPlayers = packet->id&0xff;
         pingInfo.ping = GetTickCount() - pingEntry->time;
         packet->data[31] = '\0';
         memcpy(pingInfo.name, packet->data, 32);
         strcpy(pingInfo.address, transportAddress);
         // remove from ping list
         pingList.erase(pingEntry);
         // push this server onto the timedout list, so
         // we don't end up re querying it.
         // retail 1.000: no timedoutList push here (Tribes adds the answering server to the timed-out list)

         // dispatch game info
         gotPingInfo(pingInfo);
         open.pings--;
         Console->dbprintf(2, "SimNET: Got ping from %s (%s, pc:%d, mp:%d)", transportAddress,
            pingInfo.name, pingInfo.playerCount, pingInfo.maxPlayers);
         break;
      }      

      case GameInfoQuery: {
         // someone is asking for info on this server, get the info, mash it into
         // a packet and ship it out
         if (!isServer)
            return;  
         Console->dbprintf(3, "SimNET: Got server info request from %s.", transportAddress);
         GameInfo gameInfo;
         int dataLeftToRead = -1;
         do
         {
            dataLeftToRead = getGameInfo(gameInfo, Net::CSDelegate::Packet::DataSize, dataLeftToRead);
            Packet response(GameInfoResponse, packet->key);
            if (gameInfo.dataSize > 0)
               memcpy(response.data, gameInfo.data, gameInfo.dataSize);
            send(transportAddress, (UInt8 *)&response, gameInfo.dataSize + Net::CSDelegate::Packet::BaseSize);
         } while (dataLeftToRead > 0);
         break;
      }
         
      case GameInfoResponse: {
         if (isServer)
            return;
         GameEntry *entry = findGameEntry(transportAddress);
         GameInfo gameInfo;
         if (entry != NULL) {
            // we received a response from a game info query we sent earlier
            gameInfo.ping = entry->ping;
            gameList.erase(entry);
            open.requests--;
         }
         strcpy(gameInfo.address, transportAddress);
         gameInfo.key = packet->key;
         gameInfo.dataSize = datalen - Net::CSDelegate::Packet::BaseSize;
         if (gameInfo.dataSize > 0)
         {
            memcpy(gameInfo.data, packet->data, gameInfo.dataSize);
         }
         gotGameInfo(gameInfo);
         Console->dbprintf(2, "SimNET: Got server data from %s", transportAddress);
         break;
      }

      case MasterServerList: {
         if (isServer)
            return;
         // look for general entry for this server
         PingEntry *entry = findPingEntry(transportAddress, 0);
         if (entry) {
            if (packet->key != entry->key)
               return;
            // remove general entry, add entries for all the packets we expect
            // from this master server (except this packet)
            pingList.erase(entry);
            open.pings--;
            for (int i = 1; i <= packet->packet_tot; i++) 
               if (i != packet->packet_num) {
                  // we are already expecting these from the master server, so
                  // they are already open
                  // retail 1.000: pushPingInfoRequest(transportAddress, i) does the PingEntry work (Tribes builds the entry here)
                  open.pings++;
                  pushPingInfoRequest(transportAddress, i);
               }
         }
         else {
            // look for this specific ping entry, remove it
            PingEntry *entry = findPingEntry(transportAddress, packet->packet_num);
            if (entry == NULL || packet->key != entry->key)
               // this must be from a retry that turned out unecessary
               return;
            pingList.erase(entry);
            open.pings--;
         }            

         int byte = 0;
         int nameLen = 0;
         char *name = "(no-name)";
         int motdLen = 0;
         char *motd = "(no-motd)";
         if (packet->packet_num == 1) {
            // capture master server name
            nameLen = packet->data[byte++];
            if (nameLen > 0) {
               name = new char [nameLen + 1];
               memcpy(name, &(packet->data[byte]), nameLen);
               name[nameLen] = '\0';
            }
            byte += nameLen;
            // capture message of the day
            motdLen = packet->data[byte++];
            if (motdLen > 0) {
               motd = new char [motdLen + 1];
               memcpy(motd, &(packet->data[byte]), motdLen);
               motd[motdLen] = '\0';
            }
            byte += motdLen;
         }
        
         int numServers = int(packet->data[byte++]) << 8;
         numServers +=  int(packet->data[byte++]);
         Console->dbprintf(3, "SimNET: MS %s, packet %d of %d, %d servers",
            transportAddress, packet->packet_num, packet->packet_tot, numServers);

         // now add ping entries for the data we just received               
         data = &(packet->data[byte]);
         char taBuf[256];
         while(numServers--)
         {
            translateTransportAddress((char*)data, taBuf);
            // retail 1.000: no timedoutList check here (Tribes skips servers already timed out)
            Console->dbprintf(3, "SimNET: Got server %s from master.", taBuf);
            pushPingInfoRequest(taBuf);
            data += *data + 1;
         }
         
         gotMasterServer(transportAddress, name, motd, (packet->packet_num == 1));
         if (nameLen > 0) delete [] name;
         if (motdLen > 0) delete [] motd;
         
         break;
      }
   }
}

//------------------------------------------------------------------------------

void CSDelegate::pushPingInfoRequest(const char *address, int no)
{
   char newAddress[256];

   // retail 1.000: every request first forgets the timed-out servers (not in Tribes; effect: timedoutList.size() = 0)
   timedoutList.clear();
   if(!translateAddress(address, newAddress))
      return;

   // if the entry already exists
   PingEntry *entry = findPingEntry(newAddress, no);
   if (entry) return;
   
   //otherwise, push the request, and process it
   pingList.push_back(PingEntry(newAddress, no));   
   processLists();
}

//------------------------------------------------------------------------------

void CSDelegate::pushGameInfoRequest(const char *address, int ping)
{
   gameList.push_back(GameEntry(address, ping));
   processLists();
}

//------------------------------------------------------------------------------

void CSDelegate::clearPingRequestList(void)
{
   pingList.clear();
   open.pings = 0;
}

//------------------------------------------------------------------------------

void CSDelegate::clearGameRequestList(void)
{
   gameList.clear();
   open.requests = 0;
}

//------------------------------------------------------------------------------

void CSDelegate::getPingInfo(PingInfo &pingInfo)
{
   // sample routine, should be overridden in sub class
   pingInfo.gameType = 0xfe;
   pingInfo.playerCount = 5;
   pingInfo.maxPlayers = 10;
   strcpy(pingInfo.name, "The Central Scrutinizer");
}

//------------------------------------------------------------------------------

void CSDelegate::gotPingInfo(const PingInfo &pingInfo)
{
   // default behavior for receiving a ping back, just turn around and
   // ask for the game info
   pushGameInfoRequest(pingInfo.address, pingInfo.ping);
}

//------------------------------------------------------------------------------

int CSDelegate::getGameInfo(GameInfo &gameInfo, int maxDataSize, int dataLeftToRead)
{
   // app sub class should fill in this data
   maxDataSize;
   dataLeftToRead;
   gameInfo.dataSize = 0; 
   return 0;
}

//------------------------------------------------------------------------------

void CSDelegate::gotGameInfo(const GameInfo &gameInfo)
{
   // app sub class should fill in this data..
   gameInfo;
}

void CSDelegate::serverPingTimeout(const char *address)
{
   address;
}

//------------------------------------------------------------------------------

void CSDelegate::gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket)
{
   address;
   if (firstPacket)
      Console->dbprintf(2, "SimNET: master server %s says \"%s\"", name, motd);
}

};