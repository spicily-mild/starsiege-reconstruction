// Reconstruction (private header, not a 1999 header; W-049, headers agent 2026-11-28). The two camera events the player manager copies and the cameras
// handle, in one place: simCameraOrbit.h, simCameraEasy.cpp and PlayerManager.h include it. Until W-049 SimCameraOrbitEvent stood in simCameraOrbit.h and
// SimCameraEasyEvent in simCameraEasy.cpp, and PlayerManager.h held same-size stand-ins of both (int m20..m48) that clashed with them once a file
// included the camera header and PlayerManager.h together (simCameraOrbit.cpp, and every file of actionCoordinator.h with PlayerManager.h).
// sources.py SimCameraOrbitEvent / SimCameraEasyEvent: recon only (these classes, the PlayerManager.h / PlayerManager_e6.h stand-ins); Tribes and the forks
// have neither. Sizes from the retail RTTI: SimCameraOrbitEvent 48 B (0x30), SimCameraEasyEvent 76 B (0x4c), both base SimEvent (0x20 B).
// Member names are GUESSES (0.3), as in the camera headers.
#ifndef _SIMCAMERAEVENTS_P_H_
#define _SIMCAMERAEVENTS_P_H_
#include <simBase.h>
#include <simEv.h>
#include <simNetObject.h>
#include <netPacketStream.h>
#include <bitstream.h>
#include <persist.h>
#include <m_point.h>

// the type numbers: SimCameraOrbitEventType 0x445 (simCameraOrbit.h, PlayerManager.h), SimCameraEasyEventType 0x447 (PlayerManager.h)

class SimCameraOrbitEvent : public SimEvent
{
public:
   SimNetObject *obj;       // +0x20 the vehicle to look at (sent as a ghost index; 0 when the ghost is unknown)
   Point3F p;               // +0x24, +0x28, +0x2c (GUESS: dist, azimuth, elevation of the camera, as restoreTarget takes them)
   SimCameraOrbitEvent();   // 0x40726c
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x4072b8
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x407348
   DECLARE_PERSISTENT(SimCameraOrbitEvent);
};
typedef char SimCameraOrbitEvent_size_check[sizeof(SimCameraOrbitEvent) == 0x30 ? 1 : -1];

// retail RTTI SimCameraEasyEvent, 76 B, type 0x447; ctor 0x40b754, pack 0x40b7c8, unpack 0x40b8b0 (simCameraEasy.cpp).
// GUESS 0.3: posted by the console/mission code to start one of the camera modes; the fields mirror the camera's EasyAim block (mode, two objects, int, float, two points).
class SimCameraEasyEvent : public SimEvent
{
public:
   int     mode;       // +0x20 (0..6: which starter 0x40b5d0 calls)
   SimNetObject *obj1; // +0x24 (sent as a ghost index)
   SimNetObject *obj2; // +0x28
   int     e4;         // +0x2c (4 bits)
   float   e8;         // +0x30
   Point3F pa;         // +0x34
   Point3F pb;         // +0x40
   SimCameraEasyEvent();   // 0x40b754
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x40b7c8
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x40b8b0
   DECLARE_PERSISTENT(SimCameraEasyEvent);
};
typedef char SimCameraEasyEvent_size_check[sizeof(SimCameraEasyEvent) == 0x4c ? 1 : -1];
#endif
