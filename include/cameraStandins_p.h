// Reconstruction (private header; not a 1999 header). SAME-SIZE STAND-INS of the four camera classes for the files that only create, delete or
// pass them: actionCoordinator.h (new: ctors 0x40454c, 0x4089ac, 0x48b694, 0x48ef14) and playerPacketStream_p.h (delete). One declaration since
// 2026-11-28 (W-045: the two copies, one with the ctor and one with the dtor declared, clashed). The real classes are in simCameraOrbit.h,
// simCameraEasy_p.h, simCameraFly_p.h and simCameraSpline_p.h, but those carry their own Vehicle and PlayerManager stand-ins that clash with
// hudManager_p.h and PlayerManager.h (a trial include on 2026-11-28 broke all 55 files that include actionCoordinator.h or playerPacketStream_p.h).
// sources.py SimCameraOrbit: recon only (the real headers above); the base is SimObject here only (sizes from the retail RTTI: 1060, 984, 1168, 176 B; real bases SimCollideable, SimObject, SimCollideable, SimObject).
#ifndef _CAMERASTANDINS_P_H_
#define _CAMERASTANDINS_P_H_
#include "simBase.h"
class SimCameraOrbit : public SimObject { public: char pad[0x424 - 0x4c]; SimCameraOrbit(); ~SimCameraOrbit(); };       // ctor 0x40454c
class SimCameraEasy : public SimObject { public: char pad[0x3d8 - 0x4c]; SimCameraEasy(); ~SimCameraEasy(); };         // ctor 0x4089ac
class SimCameraFly : public SimObject { public: char pad[0x490 - 0x4c]; SimCameraFly(); ~SimCameraFly(); };           // ctor 0x48b694
class SimCameraSpline : public SimObject { public: char pad[0xb0 - 0x4c]; SimCameraSpline(); ~SimCameraSpline(); };   // ctor 0x48ef14 (simCameraWaypoint_p2.cpp)
typedef char SimCameraOrbit_size_check[sizeof(SimCameraOrbit) == 0x424 ? 1 : -1];
typedef char SimCameraEasy_size_check[sizeof(SimCameraEasy) == 0x3d8 ? 1 : -1];
typedef char SimCameraFly_size_check[sizeof(SimCameraFly) == 0x490 ? 1 : -1];
typedef char SimCameraSpline_size_check[sizeof(SimCameraSpline) == 0xb0 ? 1 : -1];
#endif
