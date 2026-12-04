// Reconstruction (private header of vehicle_m5*.cpp = the head of the Vehicle file A, retail 1.000 0x4679ec-0x46ab2c; nothing else includes it). Everything here is a GUESS
// (0.1-0.3) read off the retail 1.000 code at the offsets named (matcher veh10, 2026-11-21). Extends vehicle_m4.h without moving a member.
#ifndef _VEHICLE_M5_H_
#define _VEHICLE_M5_H_
#include "vehicle_m4.h"
// the damage lookup the vehicle definition's +0x180 points to (0x4688fc; veh10 GUESS 0.2): per part a Vector of node indices
typedef Vector<Vector<int> *> DmgLookup;
// inline in retail (veh10 GUESS names; 0x468e78 shows the square in a stack temporary, three times): a coordinate is nearer to 0 than 1e-6
inline bool coordZero(float a) { return a * a < 1e-12f; }
inline bool vecZero(const Point3F &v) { return coordZero(v.x) && coordZero(v.y) && coordZero(v.z); }
// the second random generator of file A (retail 0x71f870; the first is globalRandom 0x71f464); veh10 GUESS name
extern Random shakeRandom;
// a navigation marker (the Starsiege class in 0x4882a0-0x4899b0: ESNavMarker?; veh10 GUESS 0.2): only the fields Vehicle reads (0x469174)
struct NavMarker { char pad00[0x3c]; int f3c; char pad40[8]; float f48; char pad4c[0xbc - 0x4c]; Point3F pos; char pad_c8[0x194 - 0xc8]; char kind194; char pad195[3]; int index198; char pad19c[0x22c - 0x19c]; NavMarker(); /* 0x48840c */ };
// 0x488b1c is ESNavMarker::findEnabled(int, SimManager *) (esNavMarker_p.h, esNavMarker_p2.cpp swapped); was NavMarker *sub_488b1c(int, SimManager *) (stand-in), 2026-12-04
void sub_4885a8(NavMarker *n, int a);                             // 0x4885a8 (veh10 GUESS 0.1)
int sub_488cb0(int id, unsigned char team, SimManager *m);        // 0x488cb0 (veh10 GUESS 0.2: the id of the next marker of the team's list after id; -1 starts, -1 ends)
int sub_488d7c(int id, unsigned char team, SimManager *m);        // 0x488d7c (veh10 GUESS 0.2: as 0x488cb0, the other direction/list)
char sub_419534(char kind);                                       // 0x419534 (veh10 GUESS 0.3: the side bit of a side code 0xf0..0xf3, else 0)
// 0x488e58/0x488ed0/0x488ee0 are ESNavMarker::setLabel(const char *)/setNavType(unsigned char)/setTeamMask(unsigned char) (esNavMarker_p3.cpp, swapped);
// were the free stand-ins sub_488e58(NavMarker *, char *), sub_488ed0(NavMarker *, unsigned char), sub_488ee0(NavMarker *, unsigned char), 2026-12-04
unsigned char sub_4194f0(unsigned char team);                     // 0x4194f0 (veh10 GUESS 0.3: the side code 0xf0.. of a team number)
// 0x488e48 is ESNavMarker::setEnabled (esNavMarker_p.h; was the free stand-in void sub_488e48(NavMarker *n, bool on) here, veh10 GUESS 0.2; dropped by headers H-004 2026-11-30)
// Obj604 is a Vehicle seen through its type bits (0x46963c is declared as Obj604::sub_46963c, called by vehicle_m3.cpp on a vehicle): a plain cast, no local variable (a local pointer is spilled)
inline Vehicle *asVehicle(Obj604 *o) { return (Vehicle *)o; }
#endif
