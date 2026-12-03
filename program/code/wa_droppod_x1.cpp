// Reconstruction (Starsiege-only, wa_droppod run 2026-12-03): retail 1.000 0x4ae6d8 (156 B), a DropPod helper that loads a shape by
// string tag and makes an instance and a thread (GUESS name loadShape 0.3; eax = DropPod this, edx = tag, ecx = &shape out, stack = &thread out).
// Written as a free function because DropPod's header (fearPlugin_p.h) does not declare it (header request).
#include "fearPlugin_p.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "ts_shapeInst.h"

struct DropPodLoad : public DropPod
{
   void loadShape(int tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread);
};

void DropPodLoad::loadShape(int tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread)
{
   ResourceManager *rm = SimResource::get(manager);
   const char *name = SimTagDictionary::getString(manager, tag);
   Resource<TS::Shape> res = rm->load(name, true);
   *shape = new TS::ShapeInstance(res, *rm);
   *thread = (*shape)->CreateThread();
}
