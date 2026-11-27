// Reconstruction (retail 1.000 0x552f78-0x553650, part 2 = the rest of the mission-brief file after missionBrief_p1.cpp). FILE AND NAMES
// ARE GUESSES (0.3), see missionBrief_p1.cpp. sources.py MissionBrief Reporter: nothing in tribes, forks or the June 1999 debug build.
// Bounds: starts at 0x552f78 where part 1 ends (the pair-vector add helpers are used only by Reporter::report 0x55302c); Reporter::report
// reads the global 0x74c13c that the static constructor 0x5531fc (with 0x74c10c, 0x74c11c, 0x74c12c, 0x74c15c: the globals of part 1) builds.
#include "missionBrief_p2.h"
#include <string.h>

Vector<DropPoint *> dropPoints;                  // 0x74c10c
Vector<MissionBriefObjective *> primaryObjectives;    // 0x74c11c
Vector<MissionBriefObjective *> secondaryObjectives;  // 0x74c12c
Reporter reporter;                               // 0x74c13c
Vector<StringTableEntry> missionBriefVolumes;    // 0x74c15c

// ReportCount (missionBrief_p.h) has no constructor there; retail builds the element in a temporary through its register (an inline
// constructor): a derived temporary does the same (HEADER REQUEST: ReportCount(int, int) in missionBrief_p.h would replace this).
struct ReportCountMk : ReportCount { ReportCountMk(int i, int c) { id = i; count = c; } };

// 0x552f78 / 0x552fd0 (GUESS names 0.2): count one more report for the id in list A / list B.
static void reporterAddA(Reporter *r, int id)
{
   int i;
   for(i = 0; i < r->listA.size(); i++)
      if(r->listA[i].id == id)
      {
         r->listA[i].count++;
         return;
      }
   r->listA.push_back(ReportCountMk(id, 1));
}

static void reporterAddB(Reporter *r, int id)
{
   int i;
   for(i = 0; i < r->listB.size(); i++)
      if(r->listB[i].id == id)
      {
         r->listB[i].count++;
         return;
      }
   r->listB.push_back(ReportCountMk(id, 1));
}

static inline bool isHostileTo(char a, unsigned char b)
{
   if(a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// 0x55302c: counts the object in the hostile list or the other one, by the side of the local player's team (campaign +0xfe88).
void Reporter::report(SimManager *m, int victimId, SimObject *obj)
{
   unsigned char b = 0;
   char team = sub_419414(gSaveGame.campaign->playerTeam, m);
   if((obj->getType() & 0x4000))
   {
      ReportObj *veh = (ReportObj *) obj;
      ReportDef *def = veh->def;
      b = veh->team428;
      if(b)
      {
         if(isHostileTo(team, b))
            reporterAddB(this, def->id);
         else
            reporterAddA(this, def->id);
      }
   }
   if((obj->getType() & 0x20))
   {
      StaticShape *ss = (StaticShape *) obj;
      b = ss->team360;
      if(b)
      {
         if(isHostileTo(team, b))
            reporterAddB(this, ss->sub_4573b8());
         else
            reporterAddA(this, ss->sub_4573b8());
      }
   }
   if((obj->getType() & 0x4000))
   {
      if(isHostileTo(team, b))
      {
         SimObject *v = m->findObject(victimId);
         if(v && (v->getType() & 0x200))
         {
            int pid = ((ReportObj *) v)->pilotId;
            if(pid == -1)
               gSaveGame.pilot.kills18++;
            else
               for(int i = 1; i <= 3; i++)
                  if(gSaveGame.current[i] && gSaveGame.current[i]->id == pid)
                  {
                     gSaveGame.current[i]->kills18++;
                     return;
                  }
         }
      }
   }
}

// 0x5531f0
void Reporter::reset()
{
   listA.clear();
   listB.clear();
}
