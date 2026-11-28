// Reconstruction (private header; not a 1999 header). Reporter reporter (0x74c13c): the kill/score lists of the mission-brief file
// (reporterAddA/B 0x552f78/0x552fd0, report 0x55302c, reset 0x5531f0), called by the Vehicle and StaticShape files. One declaration since
// 2026-11-28 (was the full struct in missionBrief_p.h and report-only stand-ins in vehicle_p.h and staticShape_p.h). sources.py Reporter
// (2026-11-28): only these recon copies; no Tribes, fork or June 1999 relative. ALL NAMES ARE GUESSES (0.2-0.3).
// Size 0x20: two Vectors (0x10 each); the next global, missionBriefVolumes, is at 0x74c15c.
#ifndef _REPORTER_P_H_
#define _REPORTER_P_H_
#include "tVector.h"
class SimManager;
class SimObject;

// the element of Reporter's lists (GUESS names). The inline ctor gives retail's element temporary in reporterAddA/B 0x552f78/0x552fd0
// (mov eax,edx; mov [esp],eax): header request of missionbr2 2026-11-27d, tested identical there (was ReportCountMk in missionBrief_p2.cpp).
struct ReportCount { int id; int count; ReportCount(int i, int c) { id = i; count = c; } };
typedef char ReportCount_size_check[sizeof(ReportCount) == 8 ? 1 : -1];
struct Reporter                                   // 0x74c13c
{
   Vector<ReportCount> listA;            // +0x00 (0x552f78 adds to it)
   Vector<ReportCount> listB;            // +0x10 (0x552fd0)
   void report(SimManager *m, int victimId, SimObject *o);   // 0x55302c (veh5: reports a kill to the HUD/score lists)
   void reset();                         // 0x5531f0
};
typedef char Reporter_size_check[sizeof(Reporter) == 0x20 ? 1 : -1];
extern Reporter reporter;                 // 0x74c13c
#endif
