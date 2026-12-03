// Reconstruction (partial file zb2 of projectile, Starsiege-only): retail 1.000 0x44db44. See projectile.cpp and projectile_zb.h.
#include "code/projectile_zb.h"
#include "simResource.h"

// 0x44db44 (guess 0.2): loads the shape of a file name into *res, builds its instance and, for a definition with b78 on a client, its animation
// thread (position set to the sequence's duration slot, +0x18 = +8 of the sequence) and runs the root animation. Form of DropPod::loadShape (0x4ae6d8).
void Projectile::loadShape(const char *tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread, Resource<TS::Shape> *res)
{
   ResourceManager *rm = SimResource::get(manager);
   *res = rm->load(tag, true);
   *shape = new TS::ShapeInstance(*res, *rm);
   if (data->b78 && !manager->isServer())
   {
      *thread = (*shape)->CreateThread();
      (*thread)->setTimeScale((*thread)->getSequence().fDuration);
      (*shape)->animateRoot();
   }
}
