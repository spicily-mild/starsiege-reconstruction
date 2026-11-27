// Reconstruction (private header of the mission-brief file missionBrief_p*.cpp, retail 1.000 0x5528b8-0x553650; nothing else includes
// it). ALL NAMES ARE GUESSES (0.3) except the field names, which are the names FearDynamicDataPlugin registers for the script blocks
// (registerData offsets; FearDynamicDataPlugin_p1.cpp). Every block object starts with the 0xc-byte DynDataObject header.
#ifndef _MISSIONBRIEF_P_H_
#define _MISSIONBRIEF_P_H_

#include "datRegistry_p.h"

class SimManager;
class SimObject;

struct MissionBriefObjective : DynDataObject      // block "MissionBriefObjective", registry type 2
{
   const char *shortTxt;                 // +0x0c
   const char *longTxt;                  // +0x10
   const char *bmpName;                  // +0x14
   const char *status;                   // +0x18
   bool isPrimary;                       // +0x1c
};

struct MissionBriefInfo : DynDataObject           // block "MissionBriefInfo", registry type 3; retail calls it MissionBrief::Info
{
   const char *title;                    // +0x0c
   const char *planet;                   // +0x10
   const char *location;                 // +0x14
   const char *campaign;                 // +0x18
   const char *shortDesc;                // +0x1c
   const char *longDescRichText;         // +0x20
   const char *successDescRichText;      // +0x24
   const char *failDescRichText;         // +0x28
   const char *successWavFile;           // +0x2c
   const char *media;                    // +0x30
   int dateOnMissionEnd;                 // +0x34
   const char *nextMission;              // +0x38
   bool scrambleNextMission;             // +0x3c
   const char *endCinematicRec;          // +0x40
   const char *endCinematicSmk;          // +0x44
   const char *soundVol;                 // +0x48
   bool allowSalvage;                    // +0x4c
   const char *preDebriefRec;            // +0x50
};

struct DropPoint : DynDataObject                  // block "DropPoint", registry type 6
{
   const char *name;                     // +0x0c
   const char *desc;                     // +0x10
};

struct ReportCount { int id; int count; };
struct Reporter                                   // 0x74c13c (vehicle_p.h, staticShape_p.h: Reporter::report 0x55302c)
{
   Vector<ReportCount> listA;            // +0x00 (0x552f78 adds to it)
   Vector<ReportCount> listB;            // +0x10 (0x552fd0)
   void report(SimManager *m, int victimId, SimObject *o);   // 0x55302c
   void reset();                         // 0x5531f0
};

extern MissionBriefInfo *gMissionBriefInfo;             // 0x6e8448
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
