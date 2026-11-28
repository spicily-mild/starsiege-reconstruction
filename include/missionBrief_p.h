// Reconstruction (private header of the mission-brief file missionBrief_p*.cpp, retail 1.000 0x5528b8-0x553650; nothing else includes
// it). ALL NAMES ARE GUESSES (0.3) except the field names, which are the names FearDynamicDataPlugin registers for the script blocks
// (registerData offsets; FearDynamicDataPlugin_p1.cpp). Every block object starts with the 0xc-byte DynDataObject header.
#ifndef _MISSIONBRIEF_P_H_
#define _MISSIONBRIEF_P_H_

#include "datRegistry_p.h"

class SimManager;
class SimObject;

#include "missionBriefInfo_p.h"         // the block structs MissionBriefObjective / MissionBriefInfo / DropPoint and gMissionBriefInfo (split out 2026-11-27)

// the element of Reporters lists (GUESS names). The inline ctor gives retails element temporary in reporterAddA/B 0x552f78/0x552fd0
// (mov eax,edx; mov [esp],eax): header request of missionbr2 2026-11-27d, tested identical there (was ReportCountMk in missionBrief_p2.cpp).
struct ReportCount { int id; int count; ReportCount(int i, int c) { id = i; count = c; } };
typedef char ReportCount_size_check[sizeof(ReportCount) == 8 ? 1 : -1];
struct Reporter                                   // 0x74c13c (vehicle_p.h, staticShape_p.h: Reporter::report 0x55302c)
{
   Vector<ReportCount> listA;            // +0x00 (0x552f78 adds to it)
   Vector<ReportCount> listB;            // +0x10 (0x552fd0)
   void report(SimManager *m, int victimId, SimObject *o);   // 0x55302c
   void reset();                         // 0x5531f0
};

extern Vector<DropPoint *> dropPoints;                  // 0x74c10c
extern Vector<MissionBriefObjective *> primaryObjectives;    // 0x74c11c
extern Vector<MissionBriefObjective *> secondaryObjectives;  // 0x74c12c
extern Reporter reporter;                               // 0x74c13c
extern Vector<StringTableEntry> missionBriefVolumes;    // 0x74c15c
extern Vector<StringTableEntry> netVolumes;             // 0x71eef8 (another file, near Net::CSDelegate; GUESS 0.1)
bool isVolumeOpen(SimManager *manager, StringTableEntry name);    // 0x460ed4 (another file; GUESS 0.1)
void closeNetVolume(SimManager *manager, StringTableEntry name);  // 0x460fa8 (another file; GUESS 0.1)

void missionBriefSetVolumes(SimManager *manager);       // 0x5528b8
void missionBriefLoad();                                // 0x5529fc
void missionBriefFlush();                               // 0x552b34
void missionBriefReload();                              // 0x552bc8
void missionBriefEcho();                                // 0x552c48

#endif
