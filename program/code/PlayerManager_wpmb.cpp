// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): seven member functions, 0x41d54c-0x41d86c and
// 0x41d98c. NOT swapped: compile and per-function diff only (the functions use the 1999 file's literals at 0x6b84eb..).
// No Tribes counterpart file; sibling for intent and names is tribes/program/code/PlayerManager.cpp (findClient,
// findBaseRep, clientDropped). All names are guesses (confidence in each comment) unless marked; offsets from retail.
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"

// reconstruction (retail 1.000, 0x41b68c): the member at ClientRep+0xcc is {count, strings}; 0x41b68c deletes each string
// and the array. The same pair is PlayerManager_wip.cpp's scoreColumns at +0xd0. Names: GUESS (0.4).
struct ScoreRep     // was ScoreColumns (GUESS 0.4), 2026-12-04: the swapped definition of 0x41b68c is @ScoreRep@free (PlayerManager_pa.cpp); only the first 8 B are declared here
{
   int count;                            // +0
   char **strings;                       // +4
   void free();                          // 0x41b68c (was clear (stand-in), 2026-12-04)
   ~ScoreRep() { free(); }
};

struct ClientRep
{
   int id;                               // +0     (0x41d760 compares it with the player id)
   char name[0xa8 - 0x04];               // +4     (0x41d7cc: stricmp(name, arg)); length is a guess
   int unknownA8;                        // +0xa8  (0x41d98c clears it)
   int unknownAC;                        // +0xac  (0x41d98c clears it)
   char padB0[0xbc - 0xb0];
   SimObject *playerObj;                 // +0xbc  (0x41d61c deletes it; 0x41d794 searches by it). GUESS (0.4)
   char padC0[0xcc - 0xc0];
   ScoreRep scoreColumns;            // +0xcc
   int scoreSequence;                    // +0xd4
   int lastScoreSequence;                // +0xd8
   int unknownDC;                        // +0xdc
   char *unknownE0;                      // +0xe0  (delete[] in the destructor)
   ~ClientRep() { delete [] unknownE0; }
};

// reconstruction (retail 1.000, 0x421afc): name from the recon tables (PlayerRemoveEvent::post, exact recon).
class PlayerRemoveEvent
{
public:
   static void post(SimManager *manager, int removedId, int toId);
};

// reconstruction (retail 1.000, 0x421b90): event type 0x456, 0x2c bytes, constructor (address, manager id, flag).
// Class name from tables/event_types.csv (0x456 = PlayerReadyEvent, persist tag); member names: GUESS (0.3).
class PlayerReadyEvent : public SimEvent
{
public:
   int managerId;                        // +0x20
   bool ready;                           // +0x24
   int unknown28;                        // +0x28
   PlayerReadyEvent(int address, int managerId, bool ready);
};

// reconstruction (retail 1.000, 0x477ac8): called on ClientRep+0xbc before deleteObject. Name: GUESS (0.2).
class Vehicle : public SimObject   // was PlayerObj (GUESS 0.2), 2026-12-04: 0x477ac8 is Vehicle::sub_477ac8 (vehicle_p0a.cpp)
{
public:
   void sub_477ac8();                    // 0x477ac8 (was unlink (stand-in), 2026-12-04)
};

class PlayerManager : public SimObject
{
public:
   char padA[0x468 - sizeof(SimObject)];
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)

   void makeUniqueName(const char *name, char *out);   // 0x41d54c  GUESS (0.5)
   void removeClient(int id);                          // 0x41d61c  Tribes: removeClient / clientDropped (0.5)
   ClientRep *findClient(int id);                      // 0x41d760  Tribes: findClient (0.6)
   ClientRep *findClient(SimObject *obj);              // 0x41d794  GUESS (0.4)
   ClientRep *findClient(const char *name);            // 0x41d7cc  GUESS (0.5)
   void sendReady(bool ready);                         // 0x41d818  GUESS (0.4)
   void resetKills();                                  // 0x41d98c (was resetUnknownA8 (GUESS 0.2), 2026-12-04: swapped as PlayerManager::resetKills)
};

// reconstruction (retail 1.000, 0x41d54c): copies the name (63 chars), and while a player of that name exists appends
// 2..99 to its first 59 chars; an empty name becomes tag string 0x1fc77
// (IDSTR_UNKNOWN, "unknown": Gui.Strings.cs 00130167).
void PlayerManager::makeUniqueName(const char *name, char *out)
{
   if (name && *name)
   {
      char buf[64];
      char base[64];
      strncpy(buf, name, 63);
      buf[63] = 0;
      for (int i = 2; findClient(buf) && i < 100; i++)
      {
         strncpy(base, name, 59);
         base[59] = 0;
         sprintf(buf, "%s%d", base, i);
      }
      strcpy(out, buf);
   }
   else
      strcpy(out, SimTagDictionary::getString(0x1fc77));
}

// reconstruction (retail 1.000, 0x41d61c): a player leaves. Prints tag string 0x2006f (IDSTR_CONSOLE_DROP,
// tables/tag_refs_retail.csv) and the id, calls the script
// player::onRemove(%playerNum), deletes the player's object and rep; every other client gets a PlayerRemoveEvent.
void PlayerManager::removeClient(int id)
{
   Vector<ClientRep *>::iterator i;
   for (i = clients.begin(); i != clients.end(); )
   {
      if ((*i)->id == id)
      {
         Console->printf("%s %d", SimTagDictionary::getString(0x2006f), id);
         if (Console->isFunction("player::onRemove"))
         {
            char buf[64];
            sprintf(buf, "%d", (*i)->id);
            Console->executef(2, "player::onRemove", buf);
         }
         if ((*i)->playerObj)
         {
            ((Vehicle *) (*i)->playerObj)->sub_477ac8();
            (*i)->playerObj->deleteObject();
         }
         delete *i;
         clients.erase(i);
      }
      else
      {
         PlayerRemoveEvent::post(manager, id, (*i)->id);
         i++;
      }
   }
}

ClientRep *PlayerManager::findClient(int id)
{
   if (!id)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->id == id)
         return clients[i];
   return NULL;
}

ClientRep *PlayerManager::findClient(SimObject *obj)
{
   if (!obj)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
         return clients[i];
   return NULL;
}

ClientRep *PlayerManager::findClient(const char *name)
{
   if (!name)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (!stricmp(clients[i]->name, name))
         return clients[i];
   return NULL;
}

// reconstruction (retail 1.000, 0x41d818): on a client (this manager is not the server manager) posts a PlayerReadyEvent (type
// 0x456) with the flag to address 0x800.
void PlayerManager::sendReady(bool ready)
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      PlayerReadyEvent *ev = new PlayerReadyEvent(0x800, manager->getId(), ready);
      manager->postCurrentEvent(ev);
   }
}

void PlayerManager::resetKills()
{
   for (int i = 0; i < clients.size(); i++)
   {
      clients[i]->unknownA8 = 0;
      clients[i]->unknownAC = 0;
   }
}
