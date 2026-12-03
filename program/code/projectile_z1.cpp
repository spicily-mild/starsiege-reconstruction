#include "code/projectile_w.h"
#include "m_collision.h"

// the object hit (as BeamVictim, esBeamRenderImage_p.h): the shield object at +0xa04
class ProjVictim : public SimContainer
{
public:
   char pad_s[0xa04 - sizeof(SimContainer)];
   ShieldState shield;
};
struct HitInfo2 { int pad0; ProjVictim *obj; char pad8[0x1c - 8]; CollisionSurface *surf; TMat3F mat; };

void __fastcall projCollide(Projectile *self, HitInfo2 *info, char flag)
{
   if (!self->b484)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == self->getManager() && self->data->f140 <= 0.0f)
         self->hitTarget((ProjHit *)info);
      info->surf->transform(info->mat);
      int def = *(int *)((char *)self->data + 0x44);
      ProjVictim *v = info->obj;
      BitSet32 t2 = v->getType();
      if ((t2 & 0x200) && v->shield.getLevelFraction() > 0.4f)
      {
         def = *(int *)((char *)self->data + 0x48);
         flag = 0;
      }
      int id = info->obj ? info->obj->getId() : 0;
      self->explode(&info->surf->normal, &info->surf->position, &def, id, flag);
   }
}
