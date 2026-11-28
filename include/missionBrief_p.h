// Reconstruction (private header of the mission-brief file missionBrief_p*.cpp, retail 1.000 0x5528b8-0x553650; nothing else includes
// it). ALL NAMES ARE GUESSES (0.3) except the field names, which are the names FearDynamicDataPlugin registers for the script blocks
// (registerData offsets; FearDynamicDataPlugin_p1.cpp). Every block object starts with the 0xc-byte DynDataObject header.
#ifndef _MISSIONBRIEF_P_H_
#define _MISSIONBRIEF_P_H_

#include "datRegistry_p.h"

class SimManager;
class SimObject;

#include "missionBriefInfo_p.h"         // the block structs MissionBriefObjective / MissionBriefInfo / DropPoint and gMissionBriefInfo (split out 2026-11-27)

#include "reporter_p.h"              // Reporter reporter 0x74c13c (one declaration since 2026-11-28)

extern Vector<DropPoint *> dropPoints;                  // 0x74c10c
extern Vector<MissionBriefObjective *> primaryObjectives;    // 0x74c11c
extern Vector<MissionBriefObjective *> secondaryObjectives;  // 0x74c12c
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
