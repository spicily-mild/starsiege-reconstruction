#include "hdr.h"
struct C { char pad[0x44]; Mgr *manager; char p2[0x1a8-0x48]; int exty; char p3[0x2e4-0x1ac]; Res *bma;
  void v1(int tag); void v2(int tag); };
void C::v1(int tag) {
    if (manager) { Res *r = manager->load(nm(manager, tag), true); bma = r;
      if (r) { for (int i = 0; i < bma->get()->getCount(); i++) bma->get()->getBitmap(i)->attribute |= 1;
        exty = bma->get()->getBitmap(13)->getHeight(); } } }
void C::v2(int tag) {
    if (manager) { Res *r = manager->load(nm(manager, tag), true); bma = r;
      if (r) { for (int i = 0; i < bma->get()->getCount(); i++) bma->get()->getBitmap(i)->attribute |= 1;
        } } }
