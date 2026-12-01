// Reconstruction (retail 1.000), Starsiege-only: SimSoundCockpit, private header of recon/program/code/simSoundCockpit*.cpp (nothing else includes it).
// Class name verified (RTTI 0x54f00c, 84 B = 0x54, base SimObject@0 (0x4c B), vtable 0x6e7494, 23 slots). Member names are GUESSES (0.2).
// Layout (constructor 0x54ee10, read/write 0x54ef18/0x54ef60, inspectRead/Write 0x54ee44/0x54eeb4):
//   +0x4c soundIndex  int, ctor -1, inspect id 0xf6960, clamped to -1..31 by inspectRead (a sound/slot index)
//   +0x50 soundParam  int, ctor 0, inspect id 0xf695f (GUESS: a flag or volume)
// scripts/sources.py SimSoundCockpit: no Tribes class, no fork class, no 1999 debug-build name; only recon/twins/left2.cpp (processEvent 0x420).
#ifndef SIMSOUNDCOCKPIT_P_H
#define SIMSOUNDCOCKPIT_P_H
#include <simBase.h>
#include <persist.h>
#include "inspect.h"

class SimSoundCockpit : public SimObject
{
   typedef SimObject Parent;
public:
   long soundIndex;   // +0x4c
   long soundParam;   // +0x50
   static Persistent::TaggedClass<SimSoundCockpit> t;

   SimSoundCockpit();
   bool onFrameEnd(const SimEvent *ev);                   // 0x54ef0c, returns false (GUESS name)
   virtual bool processEvent(const SimEvent *ev);         // 0x54ee30 (slot 8)
   virtual void inspectRead(Inspect *insp);               // 0x54ee44 (slot 11)
   virtual void inspectWrite(Inspect *insp);              // 0x54eeb4 (slot 12)
   virtual Persistent::AbstractTaggedClass *getClass();   // 0x54ef10 (slot 5)
   virtual Persistent::Base::Error read(StreamIO &sio, int version, int user);    // 0x54ef18 (slot 0)
   virtual Persistent::Base::Error write(StreamIO &sio, int version, int user);   // 0x54ef60 (slot 1)
};
#endif
