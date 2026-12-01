// Reconstruction (retail 1.000), Starsiege-only: the ESPalette file, retail 0x4bd620-0x4bd928 (brief range 0x4bd620-0x4bd8f8).
// Bounds and evidence (palette, 2026-12-01): 0x4bd620 is ESPalette's vtable slot 5 (getClass), the first function after the swapped
// esShapeInstance2_p3 (ends 0x4bd620). The file ends with the TaggedClass<ESPalette> functions: static init/dtor pair 0x4bd71c/0x4bd764,
// type descriptors 0x4bd774-0x4bd7c7 and 0x4bd7f0-0x4bd8b7, the create thunk 0x4bd8b8, dump 0x4bd8dc, initFields 0x4bd8f8 (jmp to
// SimPalette::initPersistFields) and the TaggedClass deleting dtor 0x4bd900-0x4bd924. 0x4bd928 (436 B, float fade code, no relation to
// SimPalette) starts the next file. Tag FOURCC('E','S','p','t') (0x74705345 stored at 0x6ccc18), tag2 0x110 (0x6ccc1c).
// ESPalette::open (slot 28) differs from Tribes' SimPalette::open: load flag 1 and the member order below (see the functions).
#include "esPalette_p.h"

Persistent::AbstractTaggedClass *ESPalette::getClass()
{
   return &ESPalette::t;
}

bool ESPalette::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (manager != SimGame::get()->getManager(SimGame::SERVER))
      manager->assignId(this, 0x27d);
   return true;
}

bool ESPalette::processArguments(int argc, const char **argv)
{
   if (argc == 1)
      return SimPalette::open(argv[0]);   // retail 0x57e90c called directly (SimPalette::open), not through the vtable
   return true;
}

bool ESPalette::open(const char *file, bool /*forceLoad*/)
{
   if (manager)
   {
      if (fileName != file)
         fileName = stringTable.insert(file);
      palette = SimResource::get(manager)->load(fileName, true);
      return true;
   }
   return false;
}

void ESPalette::setInGame()
{
   if (bool(palette))
      SimGame::get()->getWorld()->setPalette(palette);
}

// the static (0x4bd71c init, 0x4bd764 dtor): TaggedClass<ESPalette>(FOURCC('E','S','p','t'), 0x110)
Persistent::TaggedClass<ESPalette> ESPalette::t(FOURCC('E','S','p','t'), 0x110);

