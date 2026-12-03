// Reconstruction (partial file, Starsiege-only; wd_weapon 2026-12-03). Retail 1.000 0x497a78: a Weapon helper that loads a flash shape by name,
// sibling of DropPod::loadShape (dropPod_x4.cpp, same shape: SimResource::get(manager), rm->load(name, true), new ShapeInstance, CreateThread);
// it also keeps the resource in +0x88 (flashRes) and starts the thread at time scale 1.0 and position 0. Name and signature GUESSES (0.2);
// the member is declared in the local copy code/Weapon_z.h of Weapon.h (header request: declare it in Weapon.h).
#include "code/Weapon_z.h"
#include "simResource.h"

void Weapon::loadFlashShape(const char *name, TSShapeInstance **shape, TSShapeInstance::Thread **thread)
{
   ResourceManager *rm = SimResource::get(manager);
   ((Resource<TS::Shape> &)flashRes) = rm->load(name, true);
   *shape = new TS::ShapeInstance((Resource<TS::Shape> &)flashRes, *rm);
   *thread = (*shape)->CreateThread();
   (*thread)->setTimeScale(1.0f);
   (*thread)->SetPosition(0.0f);
   (*shape)->animateRoot();
}
