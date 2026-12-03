// netCSDelegate part bl1: processLists, retail 0x66c950 (1476 B). Leftover of the 1999 file between p1 and p2.
#include "netCSDelegate.h"
#include "netPacketStream.h"
#include "netGhostManager.h"
#include "netEventManager.h"
#include "console.h"
#include "link.h"


#define Heartbeat_Frequency (120)   // how often to send heartbeat, in seconds



namespace Net
{

bool isBroadcastAddress(const char *address);   // defined in part 1 (0x66c8b4?)
struct Addr { char address[256]; };
extern Vector<Addr> timedoutList;

// processLists best state: 96% -S, frame -0xdd0 vs retail -0xdd4 (retail 1476 B, ours 1448)
void CSDelegate::processLists()
{
   unsigned int time = GetTickCount();

   // process the ping list
   // retail 1.000: no seenPings/seenQueries counters and no early break (Tribes has them)
   int i = 0;
   while (i < pingList.size()) {
      PingEntry *entry = &pingList[i];
      bool sendPacket = false;
      if (entry->tries == 0) {
         if (open.pings < prefs.maxConcurrentPings) {
            open.pings++;                                   // ping for 1st time
            sendPacket = true;
         }
      }
      else { // we've tried to send this packet before, has it timed out?
         if (entry->time + prefs.pingTimeoutTime < time) {   // this ping timed out
            if (entry->tries > prefs.pingRetryCount) {       // no more retrys
               // The user may push another ping request in their serverPingTimeout
               // handler, and pushPingInfoRequest calls processList, resulting in
               // a possible nasty ordering problem.  So delete this entry before 
               // calling serverPingTimeout, to avoid multiple timeout reports for 
               // the same packet
               char szAddress[256];
               char *src = entry->address;
               strcpy(szAddress, src);
               Addr a;
               strcpy(a.address, src); // add it to the timeout list
               timedoutList.push_back(a);
               pingList.erase(entry);  
               open.pings--;
               Console->dbprintf(2, "SimNET: Ping to server %s timed out, no %s retries", szAddress, prefs.pingRetryCount > 0 ? "more" : "");
               serverPingTimeout(szAddress);
               continue;
            }
            else {                                          // retry ping
               Console->dbprintf(2, "SimNET: Ping to server %s timed out, retrying", entry->address);
               sendPacket = true;
            }
         } else {
            // Has not timed out...
         }
      }

      if (sendPacket) {
         // send the ping it out the door
         entry->key = queryKey++;
         send(entry->address, (UInt8 *)&Packet(PingInfoQuery, entry->key, entry->no), Packet::BaseSize);
         entry->time = GetTickCount();
         entry->tries++;
         if (isBroadcastAddress(entry->address)) {
            // don't expect broadcasts to come back, they're a one time show
            Console->dbprintf(2, "SimNET: Broadcasting %s", entry->address);
            pingList.erase(entry);
            open.pings--;
            continue;
         }
         Console->dbprintf(2, "SimNET: Pinging server %s (try %d).", entry->address, entry->tries);
      }
      i++;
   }

   // if we're done doing pings, we can start requesting info from servers
   if (open.pings == 0) {
      // process the server list
      int i = 0;
      while (i < gameList.size()) {
         GameEntry *entry = &gameList[i];
         bool sendPacket = false;
         if (entry->tries == 0) {
            if (open.requests < prefs.maxConcurrentRequests) {
               open.requests++;           // request info for the 1st time
               sendPacket = true;
            }
         }
         else { // we've tried to send this packet before, has it timed out?
            if (entry->time + prefs.requestTimeoutTime < time) {    // info timed out
               if (entry->tries > prefs.requestRetryCount) {        // no more retrys
                  Console->dbprintf(2, "SimNET: Info request to server %s timed out, no %s retries", entry->address, prefs.requestRetryCount > 0 ? "more" : "");
                  serverPingTimeout(entry->address);
                  gameList.erase(entry);
                  open.requests--;
                  continue;
               }
               else {                                              // retry request
                  Console->dbprintf(2, "SimNET: Info request to server %s timed out, retrying", entry->address);
                  sendPacket = true;
               }
            } else {
               // Has not timed out...
            }
         }
         
         if (sendPacket) {            
            // send the query it out the door
            send(entry->address, (UInt8 *)&Packet(GameInfoQuery, queryKey++), Packet::BaseSize);
            entry->time = GetTickCount();
            entry->tries++;
            Console->dbprintf(2, "SimNET: Querying server %s (try %d).", entry->address, entry->tries);
         }
         i++;
      }
   }
   
   if (open.pings > 0 || open.requests > 0)
      SimMessageEvent::post(this, manager->getCurrentTime() + .03, 1);
}
   
//------------------------------------------------------------------------------


}
