#include "code/projectile_zb.h"
#include "staticShape_p.h"
#include <m_dot.h>
#include <m_base.h>

void Projectile::applyDamage(Point3F *pos)
{
   SimDamageEvent ev;
   ev.origin = shooterId;
   ev.damageType = 0;
   ev.projectileId = datId;
   ev.damageValue = *(float *)((char *)data + 0x120) * f3d8;
   Point3F at = *pos;
   Point3F dir = getLinearVelocity();
   float l2 = m_dot(getLinearVelocity(), getLinearVelocity());
   if (l2 > 0.1f)
   {
      float s = 0.25f / m_sqrt(l2);
      dir.x *= s; dir.y *= s; dir.z *= s;
      at.x -= dir.x; at.y -= dir.y; at.z -= dir.z;
   }
   ssRadiusDamage(&at, getLinearVelocity(), ssDamageTable, *(float *)((char *)data + 0x140), *(float *)((char *)data + 0x68), &ev, id, manager);
}
