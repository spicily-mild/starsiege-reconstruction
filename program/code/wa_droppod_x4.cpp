// Reconstruction (Starsiege-only, wa_droppod run 2026-12-03): retail 1.000 0x4adf54 (104 B), DropPod::onRemove (slot 14; name
// verified by the vtable slot's position, the call to SimNetObject::onRemove). Deletes the two owned objects at +0x114/+0x118 (virtual
// destructor, slot 0, flag 3; their classes are unknown: GUESS SimRenderImage 0.3: DropPod ctor stores the fxRenderImage vtable), clears their companion words, frees the
// carried-object name at +0x8c, then the base onRemove. Layout re-declared locally (wa_droppod_x2.cpp).
#include "fearPlugin_p.h"
#include "fxRenderImage.h"

struct DropPodRemove : public SimNetObject
{
   char pad4c[0x8c - sizeof(SimNetObject)];
   char *carriedName;         // +0x8c
   char pad90[0x114 - 0x90];
   SimRenderImage *objA;    // +0x114
   SimRenderImage *objB;    // +0x118
   int wordA;                 // +0x11c
   int wordB;                 // +0x120
   void onRemove();
};

void DropPodRemove::onRemove()
{
   delete objA;
   objA = 0;
   wordA = 0;
   delete objB;
   objB = 0;
   wordB = 0;
   delete carriedName;
   carriedName = 0;
   SimNetObject::onRemove();
}
