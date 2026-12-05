// Reconstruction (private header of recon/program/code/fearPlugin*.cpp; nothing else includes it). The Tribes class FearPlugin
// (tribes/program/code/FearPlugin.cpp, fork header FearPlugin.h: init/startFrame/endFrame/consoleCallback) is the retail class
// ESBasePlugin ("EarthSiege base plugin"; RTTI name verified, the file name FearPlugin.cpp is the STATUS/gap_owner name, a guess 0.5).
// Layout (retail 1.000, RTTI size 0x48c = 1164 B; constructor 0x4aed78, init 0x4aedd0):
//   +0x00 SimConsolePlugin (vptr, manager +4, console +8)      +0x0c bool (init clears it; GUESS name "frameInit" 0.2)
//   +0x0d bool postProduction  (console variable "ESBasePlugin::postProduction"; constructor clears it; startFrame tests it)
//   +0x0e..0x8f  not touched by the functions of this file (consoleCallback uses it?): kept as padding
//   +0x90 Random  (constructor: Random() = seed 0x8377 = PRIME, then setSeed(GetTickCount()); Random is 0x3fc B: 0x90+0x3fc = 0x48c)
// vtable 0x6ccaec: 0 consoleCallback 0x4afd38, 1 destructor 0x4bbdd8, 2 SimConsolePlugin::setManager, 3 init 0x4aedd0,
//   4 startFrame 0x4afbb0, 5 endFrame 0x4afc14.
#ifndef _FEARPLUGIN_P_H_
#define _FEARPLUGIN_P_H_

#include "simConsolePlugin.h"
#include "m_random.h"

class ESBasePlugin : public SimConsolePlugin
{
   typedef SimConsolePlugin Parent;
  public:
   bool initFlag;            // +0x0c
   bool postProduction;      // +0x0d
   char pad0e[0x90 - 0x0e];  // +0x0e..0x8f
   Random rand;              // +0x90
   ESBasePlugin();
   ~ESBasePlugin();
   const char *consoleCallback(CMDConsole *, int id, int argc, const char *argv[]);
   void init();
   void startFrame();
   void endFrame();
};

extern bool hercSimpleMode;      // 0x6c9a1c: console variable "suspended" (the name herc_p1/tank_p1 use is a GUESS 0.2)


// ---- The DropPod file (retail 0x4ad8a8-0x4aed78, the 1999 file before this one; vehicleOrders.cpp: "0x4ad8a8 begins the DropPod file").
// Only the parts of the classes that the written functions touch (DropPod: RTTI 308 B = 0x134, base SimNetObject; DropPodParamEvent:
// RTTI 56 B = 0x38, base SimEvent). All names GUESSES (0.4: the commands "dropPod", "setDropPodParams" in ESBasePlugin::init name them).
#include "simNetObject.h"
#include "bitstream.h"

class DropPod : public SimNetObject
{
  public:
   char pad4c[0x68 - sizeof(SimNetObject)];
   Point3F startPos;         // +0x68 (packUpdate/unpackUpdate: 12 bytes)
   char pad74[0x80 - 0x74];  // +0x74 direction Point3F (onAdd)
   Point3F endPos;           // +0x80 (12 bytes in packUpdate)
   char pad8c[0x90 - 0x8c];  // +0x8c id of the polled object (onAdd)
   SimObject *polledSet;     // +0x90 (twin job07 name; delete-notified by onAdd, cleared by onDeleteNotify)
   char pad94[0x128 - 0x94];
   bool hasEndPos;           // +0x128 (sent as a flag)
   char pad129[0x134 - 0x129];
   void onDeleteNotify(SimObject *obj);                                      // 0x4adfbc (slot 18)
   bool processQuery(SimQuery *query);                                        // 0x4ae184 (slot 9)
   bool processEvent(const SimEvent *event);                                  // 0x4ae19c (slot 8)
   bool getRenderImage(SimQuery *query);                                      // 0x4ae2e8 (GUESS name 0.2: answers the query 0x402; not written)
   bool onTrigger();                                                     // 0x4ae1b4 (GUESS name 0.2; not written)
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // 0x4ae77c
   void unpackUpdate(Net::GhostManager *gm, BitStream *stream);              // 0x4ae7c4
   DECLARE_PERSISTENT(DropPod);                                               // getClass 0x4ae774
};

class DropPodParamEvent : public SimEvent
{
  public:
   Point3F pos;       // +0x20 (12 bytes)
   float p1;          // +0x2c
   float p2;          // +0x30
   float p3;          // +0x34
   // 170th (fearcc4 B, case 043 setDropPodParams): retail stores the type 0x470 inside the null test of `new`: an inline default ctor
   DropPodParamEvent() { type = 0x470; }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x4ae834
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x4ae89c
   DECLARE_PERSISTENT(DropPodParamEvent);                                    // getClass 0x4ae82c
};

#endif
