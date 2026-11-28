// Reconstruction (retail 1.000), Starsiege-only: the mission-brief block objects (split out of recon/include/missionBrief_p.h on 2026-11-27,
// unchanged, for the headers that only read gMissionBriefInfo: vehCustController_p.h, recruitDelegate_p.h). The field names are the names
// FearDynamicDataPlugin registers for the script blocks (registerData offsets; FearDynamicDataPlugin_p1.cpp); struct names GUESSES (0.3).
#ifndef _MISSIONBRIEFINFO_P_H_
#define _MISSIONBRIEFINFO_P_H_

#include "dynDataObject_p.h"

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
   bool debriefed;                       // +0x4d: set once the debrief screen ran (retail 0x542e3c, 0x542600 read/write it; GUESS name 0.3, debrief run 2026-11-28)
   const char *preDebriefRec;            // +0x50
};

struct DropPoint : DynDataObject                  // block "DropPoint", registry type 6
{
   const char *name;                     // +0x0c
   const char *desc;                     // +0x10
};

extern MissionBriefInfo *gMissionBriefInfo;             // 0x6e8448

#endif
