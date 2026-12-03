// Reconstruction (retail 1.000): SimGui::GuiCompList::allowedTypes, own part (agent wa_complist; GUESS name 0.3)
#include "guiCompList_p.h"

namespace SimGui
{

static inline PairB *mountOf(Vehicle *v, int i)
{
   if (i < 0 || i >= v->list718.size())
      return 0;
   return &v->list718[i];
}

// 0x4e85f0
unsigned GuiCompList::allowedTypes(int slot)
{
   PairB *m = mountOf(vehicle, slot);
   unsigned mask = m->slot->mask;
   for (int i = 0; i < 8; i++)
   {
      if (i != slot)
      {
         PairB *p = mountOf(vehicle, i);
         if (p->b != 0)
         {
            CompRec *c = findComponent(p->b);
            mask &= ~c->type;
            if (c->type & 0x10000)
               mask &= 0xfffbffff;
            if (c->type & 0x40000)
               mask &= 0xfffeffff;
         }
      }
   }
   return mask;
}

}
