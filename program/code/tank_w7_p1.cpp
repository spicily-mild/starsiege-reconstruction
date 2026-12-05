// Reconstruction (Starsiege-only; retail 1.000 0x42df2c, 288 B; no vtable slot: 0x42df24 below it is the slot 46 thunk): goes through the
// collision list of a movement step (MovementInfo +0x2c count, +0x38 array of SimCollisionInfo, 152 B each; each holds a CollisionSurfaceList
// at +0x10 whose CollisionSurface (44 B) has the plane distance at +0x1c). For every surface with distance >= 0 it takes the surface point and
// normal into world space (the list's tWorld), hands them to hullContact (0x42dafc) with the transform at info+8, and keeps the normal with the
// largest z in vCc8 (+0xcc8). Names GUESSES (0.2).
#include "tank_w7_p.h"

bool W7Tank::alwaysTrue() { return true; }   // 0x42df1c
void W7Tank::emptyHook() {}                  // 0x42df20
bool W7Tank::slot46(SimMovement::MovementInfo *info) { return sub_4316a4(info); }   // 0x42df24

bool W7Tank::surfaceLoop(SimMovement::MovementInfo *info)
{
   bool any = false;
   for (int i = 0; i < info->collisionList.size(); i++)
   {
      SimCollisionInfo &ci = info->collisionList[i];
      CollisionSurfaceList &sl = ci.surfaces;
      for (int j = 0; j < sl.size(); j++)
      {
         CollisionSurface &cs = sl[j];
         if (cs.distance < 0.0f)
            continue;
         Point3F nw, pw;
         m_mul(cs.normal, (RMat3F &)sl.tWorld, &nw);
         m_mul(cs.position, sl.tWorld, &pw);
         if (hullContact(info->transform, &nw, m_dot(nw, pw)))
         {
            if (any)
            {
               if (nw.z > vCc8.z)
                  vCc8 = nw;
            }
            else
               vCc8 = nw;
            any = true;
         }
      }
   }
   return false;
}

