// Reconstruction (E1 pilot, data point (b)): retail 1.000 0x41c5e4, 1096 B. NOT swapped: compile and per-function diff only.
// It cannot be a partial file alone: its literals start at 0x6b841e (not dword-aligned) and it uses two file statics
// (0x6b76cc, 0x6b76d0) that sit in the 1999 file's _DATA with others.
// Role, from the 1999 scripts (missionStdLib.cs initScoreBoard): $ScoreBoard::PlayerColumnFunction<N> and TeamColumnFunction<N>
// name script functions evaluated as fn(playerNum) / fn(team); serverInitScoreBoard tells the server to use them. This function
// polls them once per sim time and keeps each column's text, bumping a score sequence when one changes. Tribes does the same job
// the other way round (scripts push Client::setScore / Team::setScore into PlayerManager); the sequence names are Tribes'
// (curScoreSequence, scoreSequence, lastScoreSequence, and the same wrap-around reset). Function name `updateScores`: GUESS (0.4).
// All member names are guesses except the three sequence names (Tribes, confidence 0.6); offsets from retail.
#include "simBase.h"
#include "console.h"
#include "tVector.h"

struct ClientRep
{
   int id;                               // +0
   char pad04[0xd0 - 0x04];
   char **scoreColumns;                  // +0xd0, one string per player column
   int scoreSequence;                    // +0xd4
   int lastScoreSequence;                // +0xd8
};

struct TeamScoreRep
{
   char **scoreColumns;                  // +0, one string per team column
   int scoreSequence;                    // +4
   int unknown8;                         // +8
};

class PlayerManager : public SimObject
{
public:
   char padA[0x468 - sizeof(SimObject)];
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)
   int numTeamColumns;                   // +0x478
   char padB[0x48c - 0x47c];
   int numPlayerColumns;                 // +0x48c
   char padC[0x4a0 - 0x490];
   int curScoreSequence;                 // +0x4a0
   char padD[0x4ac - 0x4a4];
   TeamScoreRep teams[4];                // +0x4ac

   void updateScores();
};

static float lastScoreTime = 0;          // 0x6b76cc
static int teamIds[4] = { 1, 2, 4, 8 };  // 0x6b76d0: Starsiege's four teams as bits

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
            if (clients[i]->scoreColumns[c] || result)
            {
               if (!result)
               {
                  delete [] clients[i]->scoreColumns[c];
                  clients[i]->scoreColumns[c] = NULL;
                  clients[i]->scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
               else if (!clients[i]->scoreColumns[c] || stricmp(clients[i]->scoreColumns[c], result))
               {
                  delete [] clients[i]->scoreColumns[c];
                  clients[i]->scoreColumns[c] = strnew(result);
                  clients[i]->scoreSequence = curScoreSequence + 1;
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
         clients[i]->scoreSequence = 0;
         clients[i]->lastScoreSequence = -1;
      }
      for (i = 0; i < 4; i++)
         teams[i].scoreSequence = 0;
   }
}
