// Reconstruction (wb_droppod 2026-12-03): retail 1.000 0x4ae6d8 DropPod::loadShape (GUESS name), from draft wa_droppod_x1.cpp.
#include "code/dropPod_p.h"
#include "simTagDictionary.h"
#include "simResource.h"

void DropPod::loadShape(int tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread)
{
   ResourceManager *rm = SimResource::get(manager);
   const char *name = SimTagDictionary::getString(manager, tag);
   Resource<TS::Shape> res = rm->load(name, true);
   *shape = new TS::ShapeInstance(res, *rm);
   *thread = (*shape)->CreateThread();
}
