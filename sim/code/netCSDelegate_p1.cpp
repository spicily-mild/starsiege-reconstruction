// netCSDelegate part 1: retail 0x66bf94 .. 0x66c950 (processLists excluded: retail frame/event expansion not matched, see recon note)
#include "netCSDelegate.h"
#include "netPacketStream.h"
#include "netGhostManager.h"
#include "netEventManager.h"
#include "console.h"
#include "link.h"

DeclareLink(netCSDelegate)

#define Heartbeat_Frequency (120)   // how often to send heartbeat, in seconds

// IMPLEMENT_PERSISTENT(Net::CSDelegate) split: retail 1.000 has getClass at the top of the file (0x66be98) but the static
// TaggedClass t is initialised with the file's other statics at its end (retail 0x66db09, part 2).
Persistent::AbstractTaggedClass *Net::CSDelegate::getClass() { return &Net::CSDelegate::t; }


namespace Net
{

extern bool gInJoinScreen;   // 0x713dd4 (defined with JoinDelegate; GUESS 0.2)

struct Addr
{
   char address[256];
};

extern Vector<Addr> timedoutList;

//------------------------------------------------------------------------------

void CSDelegate::onConnection(DNet::VC *virtualConnection, DNet::Session::ConnectionNotifyType con, BYTE *data, int datalen)
{
   switch(con)
   {
      case DNet::Session::ConnectionRequested:
         onConnectionRequested(virtualConnection, data, datalen);
         break;
      case DNet::Session::ConnectionAccepted:
         onConnectionAccepted(virtualConnection, data, datalen);
         break;
      case DNet::Session::ConnectionRejected:
         onConnectionRejected(virtualConnection, data, datalen);
         break;
      case DNet::Session::TimedOut:
         onConnectionDropped(virtualConnection, data, datalen, true);
         break;
      case DNet::Session::Disconnected:
         onConnectionDropped(virtualConnection, data, datalen, false);
         break;
   }
}


//------------------------------------------------------------------------------

const char *CSDelegate::getConnectionString(SimObjectId packetStreamId)
{
   PacketStream *pStream = static_cast<PacketStream *>(manager->findObject(packetStreamId));
   if (pStream != NULL)
      for (int i = 0; i < transportList.size(); i++) {
         const Vector<DNet::VC *> &vcList = transportList[i]->getVCList();
         for (int j = 0; j < vcList.size(); j++)
            if ((PacketStream *)vcList[j]->userData == pStream)
               return vcList[j]->getAddressString();
      }
   return NULL;
}

//------------------------------------------------------------------------------

void CSDelegate::onReceive(DNet::VC *conn, const char *transportAddress, BYTE *data, int datalen)
{
   lastReceivedTick = GetTickCount();
   if(conn)
   {
      // retail 1.000: no null check of the stream
      PacketStream *pStream = (PacketStream *) conn->userData;
      pStream->handlePacket(data, datalen);
   }
   else
      onGameInfoPacket(transportAddress, data, datalen);
}

//------------------------------------------------------------------------------

void CSDelegate::onNotify(DNet::VC *conn, DWORD notifyKey, bool recvd)
{
   // retail 1.000: no null check of the stream
   PacketStream *pStream = (PacketStream *) conn->userData;
   pStream->handleNotify(notifyKey, recvd);
}

//------------------------------------------------------------------------------

bool CSDelegate::onAdd()
{
   prefs.maxConcurrentPings    = Console->getIntVariable("pref::maxConcurrentPings", 20);
   prefs.pingTimeoutTime       = Console->getIntVariable("pref::pingTimeoutTime", 1500);
   prefs.pingRetryCount        = Console->getIntVariable("pref::pingRetryCount", 2);
   prefs.maxConcurrentRequests = Console->getIntVariable("pref::maxConcurrentRequests", 10);
   prefs.requestTimeoutTime    = Console->getIntVariable("pref::requestTimeoutTime", 2000);
   prefs.requestRetryCount     = Console->getIntVariable("pref::requestRetryCount", 2);
   return Parent::onAdd();
}   

//------------------------------------------------------------------------------

CSDelegate::CSDelegate() : DNet::Session(GetModuleHandle(NULL))
{
   id = SimCSDelegateId;
   managerIdGenerator.addBlock(ManagerIdRange);
   queryKey = 0;
   memset(&prefs, 0, sizeof(prefs));
   open.pings = 0;
   open.requests = 0;
   lastReceivedTick = 0;
   sendingHeartbeat = false;      
}

//------------------------------------------------------------------------------

CSDelegate::~CSDelegate()
{
}

//------------------------------------------------------------------------------

void CSDelegate::onGhostAlwaysDone(PacketStream *pstream)
{
   pstream;
}

void CSDelegate::onConnectionError(PacketStream *stream, const char* /*errorString*/)
{
   // MUST at least disconnect/delete the stream...
   // if not, bad things will happen (error will leave ghost/net managers in bad state)
   stream->disconnect();
   stream->deleteObject();
}

//------------------------------------------------------------------------------

bool CSDelegate::processEvent(const SimEvent *evt)
{
   switch(evt->type)
   {
      case SimMessageEventType:
         int message;
         message = ((SimMessageEvent *)evt)->message;
         switch(message)
         {
            case 0:
               process();
               break;
            case 1:
               processLists();
               break;
            case 2:
               sendHeartbeat();
               break;
         }
         return true;
      default:
         return Parent::processEvent(evt);
   }
}

//------------------------------------------------------------------------------

bool CSDelegate::processArguments(int argc, const char **argv)
{
   CMDConsole *console = CMDConsole::getLocked();
   if(argc < 1)
      return false;

   // first argument is server flag
   isServer = (argv[0][0] == 't' || argv[0][0] == 'T' || argv[0][0] == '1');
   
   // the rest of the arguments are pairs of transport types and port #'s
   // transport names are "LOOP", "IPX", "IP", "COMn", and "TAPI"

   bool usingIP = false;   
   bool activated = false;
   for (int i = 1; i + 1 < argc; i += 2) {
      // attempt to activate the requested transport
      if(activate(argv[i], atoi(argv[i + 1])))
         activated = true;
      if (strcmp(argv[i], "IP") == 0 && activated)
         usingIP = true;

      console->dbprintf(2, "SimNET: Session (%s): transport %s on port %d: %s", isServer ? "server" : "client",
         argv[i], atoi(argv[i + 1]), activated ? "Ok" : "ERROR");
   }
   if (!activated)
      return (false);
    
   if(isServer && manager->getId() == 0)
   {
      SimGroupObjectIdEvent event1( managerIdGenerator.alloc() );
      manager->processEvent( &event1 );
   }
   if (usingIP && isServer && !console->getBoolVariable("SinglePlayer", false))
      sendHeartbeat();
   return true;
}

//------------------------------------------------------------------------------

DNet::Transport *CSDelegate::activate(const char *transportName, int port)
{
   
	// Altimor: not anymore
/*#ifdef _MSC_VER
   // microsoft has error in compiler here - need to call through ptr to member function
   DNet::Transport * (DNet::Session::*fp)(const char *, int) = DNet::Session::activate;
   DNet::Transport * transport = (this->*fp)(transportName, port);
#else*/
   DNet::Transport *transport = DNet::Session::activate(transportName, port);
   // retail 1.000: activate itself starts the heartbeat of a server on "IP" (read from retail 0x66c3c0; Tribes has none here)
   if (isServer && strcmp(transportName, "IP") == 0 && transport && !sendingHeartbeat)
      sendHeartbeat();
   return transport;
}

//------------------------------------------------------------------------------

bool CSDelegate::simConnect(const char *vcAddress)
{
   return CSDelegate::connect(vcAddress, NULL, 0) != NULL;
}

//------------------------------------------------------------------------------

void CSDelegate::onConnectionRequested(DNet::VC *vc, BYTE *data, int datalen)
{
   data;
   datalen;

   // some default behavior here...
   if(isServer)
      acceptConnection(vc);
   else
      vc->reject(NULL, 0);
}

//------------------------------------------------------------------------------

void CSDelegate::addStreamClients(PacketStream *ps)
{
   EventManager *em = new EventManager;
   manager->addObject(em);
   ps->addObject(em);
}

//------------------------------------------------------------------------------

void CSDelegate::simDisconnect()
{
   // see if we have a packet stream corresponding to a server

   PacketStream *pstream = (PacketStream *) manager->findObject(ServerManagerId);
   if(pstream)
   {
      pstream->disconnect();
      pstream->deleteObject();
   }
   else
   {
      CMDConsole *con = CMDConsole::getLocked();
      con->printf("disconnect: not connected.");
   }
}

//------------------------------------------------------------------------------

void CSDelegate::acceptConnection(DNet::VC *vc)
{
   PacketStream *pstream = new PacketStream(vc, PacketStream::ReplyMode, NULL);

   int id = managerIdGenerator.alloc();

   manager->addObject(pstream, id);
   
   BitStream bs(vc->getDataBuffer(), 100);
   bs.writeInt(id, 32);
   bs.writeInt(manager->getId(), 32);

   vc->accept(vc->getDataBuffer(), 8);

   addStreamClients(pstream);
   vc->userData = (DWORD) pstream;
}

//------------------------------------------------------------------------------

bool CSDelegate::playDemo(const char *fileName)
{
   PacketStream *pstream = new PacketStream(NULL, PacketStream::PlaybackMode, fileName);
   manager->addObject(pstream);
   addStreamClients(pstream);
   return true;
}

// retail 1.000: no CSDelegate::timeDemo (the class has no such virtual: recon/include/netCSDelegate.h; the Tribes function is added later).

//------------------------------------------------------------------------------

void CSDelegate::onConnectionAccepted(DNet::VC *vc, BYTE *data, int datalen)
{
   BitStream bs(data, datalen);
   UInt32 manId = bs.readInt(32);
   UInt32 remoteId = bs.readInt(32);

   // construct a new packet stream and stuff...

   SimGroupObjectIdEvent event1( manId );
   manager->processEvent( &event1 );
   
   CMDConsole *con = CMDConsole::getLocked();
   const char *demoFileName = con->getVariable("recorderFileName");
   PacketStream *pstream;

   if(demoFileName[0])
      pstream = new PacketStream(vc, PacketStream::RecordMode, demoFileName);
   else
      pstream = new PacketStream(vc, PacketStream::NormalMode, NULL);

   manager->addObject(pstream, remoteId);

   addStreamClients(pstream);
   vc->userData = (DWORD) pstream;
}

//------------------------------------------------------------------------------

void CSDelegate::onConnectionRejected(DNet::VC *vc, BYTE *data, int datalen)
{
   vc;
   datalen;

   CMDConsole *con = CMDConsole::getLocked();
   con->dbprintf(2, "SimNET: Connection Rejected: %s", data);
}

//------------------------------------------------------------------------------

void CSDelegate::onConnectionDropped(DNet::VC *vc, BYTE *data, int datalen, bool timeout)
{
   data; datalen; timeout;

   Net::PacketStream *pstream = (Net::PacketStream *) vc->userData;
   if(pstream)
   {
      if(isServer)
         managerIdGenerator.free(pstream->getId());

      pstream->connectionDied();
      pstream->deleteObject();
   }
}

//------------------------------------------------------------------------------

void translateTransportAddress(const char *src, char *dest)
{
   if (src[0] == 0x6) {
   BYTE *data = (BYTE *)src;
      sprintf(dest, "IP:%d.%d.%d.%d:%d", (int)data[1], (int)data[2], (int)data[3],
         (int)data[4], (int)(((int)(data[6]) << 8) | (int)data[5]));
   }
   else
      strcpy(dest, src);
}

//------------------------------------------------------------------------------

CSDelegate::PingEntry *CSDelegate::findPingEntry(const char *address, int no)
{
   for (int i = 0; i < pingList.size(); i++)
      if (strcmp(pingList[i].address, address) == 0 && no == pingList[i].no)
         return &(pingList[i]);
   return NULL;
}

//------------------------------------------------------------------------------

CSDelegate::GameEntry *CSDelegate::findGameEntry(const char *address)
{
   for (int i = 0; i < gameList.size(); i++)
      if (strcmp(gameList[i].address, address) == 0)
         return &(gameList[i]);
   return NULL;
}

//------------------------------------------------------------------------------

bool isBroadcastAddress(const char *address)
{
   if (strnicmp(address, "IP:", 3) == 0) {
      if (strnicmp(&(address[3]), "broadcast", 9) == 0)
         return true;
   }
   else 
      if (strnicmp(address, "IPX:", 4) == 0)
         if (strnicmp(&(address[4]), "broadcast", 9) == 0)
            return true;
   return false;
}


};
