// Reconstruction (private header of esPalette*.cpp, retail 1.000 0x4bd620-0x4bd928; nothing else includes it). Not a 1999 header.
// ESPalette: retail RTTI 112 B = 0x70, base SimPalette (Tribes simPalette.h: Resource<GFXPalette> palette +0x68, fileName +0x6c; SimPalette
// is 0x70 B in retail too, the TaggedClass create thunk 0x4bd8b8 calls the SimPalette ctor 0x57e824 and then stores vtable 0x6ccc5c), so
// ESPalette adds no member. Overrides (vtable 0x6ccc5c): slot 5 getClass, 7 ~ESPalette, 10 processArguments, 13 onAdd, 28 open.
// Method names are Tribes SimPalette's (sources.py SimPalette); "ESPalette" itself is verified by RTTI.
#ifndef _ESPALETTE_P_H_
#define _ESPALETTE_P_H_
#include <simBase.h>
#include <simGame.h>
#include <simResource.h>
#include <stringTable.h>
#include <simPalette.h>
#include "persist.h"

class ESPalette : public SimPalette
{
   typedef SimPalette Parent;
public:
   DECLARE_PERSISTENT(ESPalette);
   // ~ESPalette is implicit (retail 0x4bd7c8 stores no vtable pointer before calling ~SimPalette)
   bool onAdd();
   bool processArguments(int argc, const char **argv);
   bool open(const char *filename, bool forceLoad = false);
   void setInGame();
   // initPersistFields is SimPalette's (retail TaggedClass<ESPalette>::initFields 0x4bd8f8 calls 0x57eb10 directly)
};

#endif
