// Reconstruction (Starsiege-only; a partial file cut from PlayerManager.cpp, retail 1.000 0x41b64c-0x41cac7: the file's start
// (without its globals, see below): ScoreRep/PlayerManager members up to onScoreBoardEvent; every name is a GUESS). Cut 160th (st_int
// report 2026-12-03 item: ~8.5 KB exact in the draft). Bounds and evidence of the whole file: PlayerManager.cpp.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
                                           // probably got them through a vehicle or terrain header, GUESS)
#include "PlayerManager_p.h"     // the declarations (moved there 2026-11-30, so single functions can go into parts)

// ---- the file's globals (_DATA 0x6b764c-0x6b76df) are DEFINED in PlayerManager.cpp, not here: retail puts every function's
// static table of the whole file (chooseTeam's {0} template 0x6b76e0, processEvent's name tables from 0x6b76f0, ...) between them and
// the literal pool, so this part's _DATA is its literals only. PlayerManager_p.h declares the globals extern; the two
// updateScores statics are declared here (static in the whole file).
extern float lastScoreTime;              // 0x6b76cc (static lastScoreTime in PlayerManager.cpp)
extern int teamIds[4];                   // 0x6b76d0 (static teamIds in PlayerManager.cpp)

// ======== PlayerManager members (retail 0x41b64c-0x420f90)

// reconstruction (retail 1.000, 0x41b64c, 64 B). Name GUESS (0.3).
void ScoreRep::alloc(int columns)
{
   free();
   numColumns = columns;
   scoreSequence = 0;
   if (numColumns)
   {
      scoreColumns = new char *[numColumns];
      for (int i = 0; i < numColumns; i++)
         scoreColumns[i] = NULL;
   }
}

// reconstruction (retail 1.000, 0x41b68c, 64 B). Name GUESS (0.3).
void ScoreRep::free()
{
   if (scoreColumns)
   {
      for (int i = 0; i < numColumns; i++)
         delete [] scoreColumns[i];
      delete [] scoreColumns;
      scoreColumns = NULL;
      numColumns = 0;
      scoreSequence = 0;
   }
}

// reconstruction (retail 1.000, 0x41b6cc, 208 B). The object id 0x273 is the PlayerManagerId of PlayerManagerEvents.h.
PlayerManager::PlayerManager()
{
   id = PlayerManagerId;
   missionSequence = 0;
   missionEnded = false;
   missionStartRun = false;
   numTeamColumns = 0;
   numPlayerColumns = 0;
   curScoreSequence = 1;
   flag4a4 = false;
   flag4a5 = false;
   missionStarted = false;
   gameInfo[0] = 0;
   unknown4d8 = true;
}

// reconstruction (retail 1.000, 0x41b79c, 268 B; retail name).
PlayerManager::~PlayerManager()
{
   while (messageQueue.size())
      dequeueMessage();
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->playerObj)
         clients[i]->playerObj->deleteObject();
      delete clients[i];
   }
}

// reconstruction (retail 1.000, 0x41b8a8, 152 B): posts a SimMessageEvent to itself, `delay` seconds from now, with a new
// number in the high word and 0xd in the low word. Name GUESS (0.2).
void PlayerManager::scheduleMessage(SimTime delay)
{
   int msg = (++messageCounter << 16) | 0xd;
   SimMessageEvent::post(this, manager->getCurrentTime() + delay, msg);
}

// reconstruction (retail 1.000, 0x41b940, 96 B). Name GUESS (0.2).
void PlayerManager::queueMessage(const char *msg)
{
   char *copy = new char[strlen(msg) + 1];
   strcpy(copy, msg);
   messageQueue.push_back(copy);
}

// reconstruction (retail 1.000, 0x41b9a0, 72 B). Name GUESS (0.2).
void PlayerManager::dequeueMessage()
{
   if (messageQueue.size())
   {
      delete [] messageQueue.front();
      messageQueue.pop_front();
   }
}

// reconstruction (retail 1.000, 0x41b9e8, 340 B): on the server, sends the offset to every client; on a client, keeps it and
// redraws (`flushTextureCache();`). Name GUESS (0.4, from HudMapViewOffsetEvent).
void PlayerManager::setMapViewOffset(Point2F offset)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      setOffset(offset);
      for (int i = 0; i < clients.size(); i++)
      {
         HudMapViewOffsetEvent *ev = new HudMapViewOffsetEvent(clients[i]->id, offset);
         manager->postCurrentEvent(ev);
      }
   }
   else
   {
      setOffset(offset);
      flushMapView();
      Console->evaluate("flushTextureCache();", false);
   }
}

// reconstruction (retail 1.000, 0x41bb3c, 344 B): sends a priority message to the player `playerId` and to every client
// whose mask byte (+0xa4) shares a bit with `teamMask`; optionally not to the local client. Name GUESS (0.3).
void PlayerManager::sendPriorityMessage(const char *msg, unsigned char teamMask, int playerId, bool excludeLocal)
{
   int localId;
   if (excludeLocal)
   {
      SimManager *client = SimGame::get()->getManager(SimGame::CLIENT);
      if (client)
         localId = client->getId();
      else
         excludeLocal = false;
   }
   for (int i = 0; i < clients.size(); i++)
   {
      if (excludeLocal && clients[i]->id == localId)
         continue;
      if (clients[i]->id == playerId || (clients[i]->team & teamMask))
      {
         ServerPriorityMessageEvent *ev = new ServerPriorityMessageEvent(clients[i]->id, msg);
         manager->postCurrentEvent(ev);
      }
   }
}

// reconstruction (retail 1.000, 0x41bc94, 136 B): shows a priority message locally (the event is processed at once).
// Name GUESS (0.3).
void PlayerManager::showPriorityMessage(const char *msg)
{
   ServerPriorityMessageEvent ev(manager->getId(), msg);
   processEvent(&ev);
}

// reconstruction (retail 1.000, 0x41bd1c, 148 B). Name GUESS (0.3).
void PlayerManager::removeAllClients()
{
   missionStartRun = false;
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->playerObj)
         clients[i]->playerObj->deleteObject();
      delete clients[i];
   }
   clients.setSize(0);
   clearScoreBoard();
   unknown4d8 = true;
}

// reconstruction (retail 1.000, 0x41bdb0, 276 B; retail name). On the server: two messages to itself at fixed times
// (475170 and 475200 s: the raw floats 0x48e80440, 0x48e80800) and the scoreboard.
bool PlayerManager::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      SimMessageEvent::post(this, 475170.0f, 5);
      SimMessageEvent::post(this, 475200.0f, 6);
      initScoreBoard();
   }
   return true;
}

// reconstruction (retail 1.000, 0x41bec4, 48 B; retail name).
void PlayerManager::onRemove()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      missionStarted = false;
   clearScoreBoard();
   Parent::onRemove();
}

// reconstruction (retail 1.000, 0x41bef4, 220 B). Name GUESS (0.5).
void PlayerManager::clearScoreBoard()
{
   int i;
   curScoreSequence = 0;
   if (teamColumnHeaders.size())
   {
      for (i = 0; i < teamColumnHeaders.size(); i++)
         delete [] teamColumnHeaders[i];
      teamColumnHeaders.clear();
   }
   numTeamColumns = 0;
   if (playerColumnHeaders.size())
   {
      for (i = 0; i < playerColumnHeaders.size(); i++)
         delete [] playerColumnHeaders[i];
      playerColumnHeaders.clear();
   }
   numPlayerColumns = 0;
   for (i = 0; i < 4; i++)
      teams[i].free();
   for (i = 0; i < clients.size(); i++)
   {
      clients[i]->scores.free();
      clients[i]->lastScoreSequence = -1;
   }
   flag4a5 = false;
}

// reconstruction (retail 1.000, 0x41bfd0, 108 B): tells every client about one player. Name GUESS (0.4).
void PlayerManager::sendPlayerInfo(PlayerRep *cr)
{
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *dest = clients[i];
      PlayerInfoEvent *ev = new PlayerInfoEvent(dest->id, cr->id, cr->name, cr->squad, cr->team);
      eventTarget()->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41c03c, 524 B): the console command serverInitScoreBoard ends here (1999 scripts,
// missionStdLib.cs initScoreBoard). Counts $ScoreBoard::PlayerColumnHeader<N> / TeamColumnHeader<N>, keeps the header
// strings, sizes each client's and team's score record and sends the board to every client. Name GUESS (0.5).
void PlayerManager::initScoreBoard()
{
   char buf[256];
   int i, n;
   const char *header;

   clearScoreBoard();

   for (n = 1; ; )
   {
      sprintf(buf, "$ScoreBoard::PlayerColumnHeader%d", n++);
      header = Console->getVariable(buf);
      if (!header || !*header)
         break;
      playerColumnHeaders.push_back(strnew(header));
      if (playerColumnHeaders.size() >= 49)
         break;
   }
   numPlayerColumns = playerColumnHeaders.size();
   if (numPlayerColumns)
      for (i = 0; i < clients.size(); i++)
         clients[i]->scores.alloc(numPlayerColumns);

   if (teamPlay)
   {
      for (n = 1; ; )
      {
         sprintf(buf, "$ScoreBoard::TeamColumnHeader%d", n++);
         header = Console->getVariable(buf);
         if (!header || !*header)
            break;
         teamColumnHeaders.push_back(strnew(header));
         if (teamColumnHeaders.size() >= 49)
            break;
      }
      numTeamColumns = teamColumnHeaders.size();
      if (numTeamColumns)
         for (i = 0; i < 4; i++)
            teams[i].alloc(numTeamColumns);
   }

   for (i = 0; i < clients.size(); i++)
      sendScoreBoard(clients[i]->id);
}

// reconstruction (retail 1.000, 0x41c248, 176 B): sends the column data to one client, as many events as it takes
// (each event reports how many columns it carried), then forces a full score update for that client. Name GUESS (0.4).
void PlayerManager::sendScoreBoard(int id)
{
   int first;
   ScoreColumnInfoEvent *ev;

   first = 0;
   do
   {
      ev = new ScoreColumnInfoEvent(id, this, true, first);
      eventTarget()->postCurrentEvent(ev);
      if (ev->columnCount + first >= numPlayerColumns)
         break;
      first += ev->columnCount;
   } while (1);
   first = 0;
   do
   {
      ev = new ScoreColumnInfoEvent(id, this, false, first);
      eventTarget()->postCurrentEvent(ev);
      if (ev->columnCount + first >= numTeamColumns)
         break;
      first += ev->columnCount;
   } while (1);
   PlayerRep *cr = findClient(id);
   if (cr)
      cr->lastScoreSequence = -1;
}

// reconstruction (retail 1.000, 0x41c2f8, 72 B): a received score event is applied to the client's or the team's record.
// Name GUESS (0.4).
void PlayerManager::onScoreEvent(const ScoreRowInfoEvent *ev)
{
   if (ev->isPlayer)
   {
      PlayerRep *cr = findClient(ev->id);
      if (cr)
         ev->getRow(&cr->scores);
   }
   else if (teamPlay)
      ev->getRow(&teams[ev->id]);
}

// reconstruction (retail 1.000, 0x41c340, 288 B): sends one client every score record that changed since the sequence it
// last saw (Tribes keeps the same per-client lastScoreSequence). Name GUESS (0.4).
void PlayerManager::sendScores(int id)
{
   int i;
   PlayerRep *cr = findClient(id);
   if (!cr)
      return;
   updateScores();
   if (numPlayerColumns)
      for (i = 0; i < clients.size(); i++)
         if (clients[i]->scores.scoreSequence > cr->lastScoreSequence)
         {
            ScoreRowInfoEvent *ev = new ScoreRowInfoEvent(id, true, clients[i]->id, &clients[i]->scores);
            eventTarget()->postCurrentEvent(ev);
         }
   if (numTeamColumns)
      for (i = 0; i < 4; i++)
         if (teams[i].scoreSequence > cr->lastScoreSequence)
         {
            ScoreRowInfoEvent *ev = new ScoreRowInfoEvent(id, false, i, &teams[i]);
            eventTarget()->postCurrentEvent(ev);
         }
   cr->lastScoreSequence = curScoreSequence;
}

// reconstruction (retail 1.000, 0x41c460, 188 B): unless flag4a5 is set, posts a ScoreInfoRequestEvent carrying the event target's id
// (+0x3c of the object at +0x44) and the given id. Name GUESS (0.2).
void PlayerManager::sendScoreInfoRequest(int id)
{
   if (flag4a5)
      return;
   ScoreInfoRequestEvent *ev = new ScoreInfoRequestEvent(eventTarget()->getId(), id);
   eventTarget()->postCurrentEvent(ev);
}

// reconstruction (retail 1.000, 0x41c51c, 200 B): when $pref::preLoad is true (the default), posts a PreLoadEvent with an empty
// string and the event target's id to object 0x273 on the server manager. Name GUESS (0.3).
void PlayerManager::sendPreLoadEvent()
{
   if (Console->getBoolVariable("$pref::preLoad", true))
   {
      PreLoadEvent *ev = new PreLoadEvent(eventTarget()->getId(), "");
      ev->address.set(0x273, ServerManagerId);
      eventTarget()->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41c5e4, 1096 B; was PlayerManager_wip.cpp). Name GUESS (0.4).
void PlayerManager::updateScores()
{
   if (lastScoreTime == manager->getCurrentTime())
      return;
   lastScoreTime = manager->getCurrentTime();

   bool changed = false;
   char buf[256];
   int i, c;
   const char *fn, *result;

   if (numPlayerColumns)
   {
      for (i = 0; i < clients.size(); i++)
      {
         for (c = 0; c < numPlayerColumns; c++)
         {
            sprintf(buf, "ScoreBoard::PlayerColumnFunction%d", c + 1);
            fn = Console->getVariable(buf);
            result = NULL;
            if (fn && *fn)
            {
               sprintf(buf, "%s(%d);", fn, clients[i]->id);
               result = Console->evaluate(buf, false);
            }
            if (clients[i]->scores.scoreColumns[c] || result)
            {
               if (!result)
               {
                  delete [] clients[i]->scores.scoreColumns[c];
                  clients[i]->scores.scoreColumns[c] = NULL;
                  clients[i]->scores.scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
               else if (!clients[i]->scores.scoreColumns[c] || stricmp(clients[i]->scores.scoreColumns[c], result))
               {
                  delete [] clients[i]->scores.scoreColumns[c];
                  clients[i]->scores.scoreColumns[c] = strnew(result);
                  clients[i]->scores.scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
            }
         }
      }
   }
   if (numTeamColumns)
   {
      for (i = 0; i < 4; i++)
      {
         for (c = 0; c < numTeamColumns; c++)
         {
            sprintf(buf, "ScoreBoard::TeamColumnFunction%d", c + 1);
            fn = Console->getVariable(buf);
            result = NULL;
            if (fn && *fn)
            {
               sprintf(buf, "%s(%d);", fn, teamIds[i]);
               result = Console->evaluate(buf, false);
            }
            if (teams[i].scoreColumns[c] || result)
            {
               if (!result)
               {
                  delete [] teams[i].scoreColumns[c];
                  teams[i].scoreColumns[c] = NULL;
                  teams[i].scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
               else if (!teams[i].scoreColumns[c] || stricmp(teams[i].scoreColumns[c], result))
               {
                  delete [] teams[i].scoreColumns[c];
                  teams[i].scoreColumns[c] = strnew(result);
                  teams[i].scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
            }
         }
      }
   }
   if (changed && curScoreSequence++ > curScoreSequence)
   {
      // the sequence wrapped: start again (Tribes resets the same way)
      curScoreSequence = 0;
      for (i = 0; i < clients.size(); i++)
      {
         clients[i]->scores.scoreSequence = 0;
         clients[i]->lastScoreSequence = -1;
      }
      for (i = 0; i < 4; i++)
         teams[i].scoreSequence = 0;
   }
}

// reconstruction (retail 1.000, 0x41ca2c, 156 B): a received scoreboard (column header) event. The first event of a run
// (firstColumn 0) resets the board and sizes the score records; then the event stores its headers. Name GUESS (0.4).
void PlayerManager::onScoreBoardEvent(const ScoreColumnInfoEvent *ev)
{
   int i;
   if (ev->isPlayer)
   {
      if (!ev->firstColumn)
      {
         clearScoreBoard();
         numPlayerColumns = ev->numColumns;
         if (numPlayerColumns)
            for (i = 0; i < clients.size(); i++)
               clients[i]->scores.alloc(numPlayerColumns);
      }
   }
   else
   {
      if (!ev->firstColumn)
      {
         numTeamColumns = ev->numColumns;
         for (i = 0; i < 4; i++)
            teams[i].alloc(numTeamColumns);
      }
   }
   ev->addColumns(this);
   flag4a4 = true;
}

