// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4404ac: sub_4404ac, 1,328 B). The Flyer twin of Tank::sub_43579c (tank_p3.cpp): when the
// step time has moved on by 1/60 s the heading euler angles and the angular velocity are quantised to 16 bits, the velocity to 12 bits, and the changed
// groups collected into a net mask (0x1000 angles, 0x400/0x800 position code, 0x2000 velocity). Names GUESSES (0.2-0.3), see flyer_vi.h.
#include "code/flyer_vi.h"

// 0x4404ac (GUESS name updateNetState, 0.3; called by tick when the vehicle is a simple server vehicle)
void Flyer::sub_4404ac()
{
   if (lastStep - sentTimeB78 >= 0.0167f)
   {
      sentTimeB78 = lastStep;
      DWORD mask = 0;
      curBac = (int)(lastStep * 256.0f);
      EulerF e;
      e.set(xform);
      float f1 = (e.x + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curA.x = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      float f2 = (e.y + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curA.y = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      float f3 = (e.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curA.z = (int)((f3 > 1.0f ? f3 - (int)f3 : f3 < -1.0f ? f3 - ((int)f3 - 1) : f3) * 65534.0f + 0.5f);
      const Point3F &vel = aVelocity;
      float f4 = (vel.x + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB.x = (int)((f4 > 1.0f ? f4 - (int)f4 : f4 < -1.0f ? f4 - ((int)f4 - 1) : f4) * 65534.0f + 0.5f);
      float f5 = (vel.y + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB.y = (int)((f5 > 1.0f ? f5 - (int)f5 : f5 < -1.0f ? f5 - ((int)f5 - 1) : f5) * 65534.0f + 0.5f);
      float f6 = (vel.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB.z = (int)((f6 > 1.0f ? f6 - (int)f6 : f6 < -1.0f ? f6 - ((int)f6 - 1) : f6) * 65534.0f + 0.5f);
      if (curA != sentA || curB != sentB)
      {
         sentA = curA;
         sentB = curB;
         mask |= 0x1000;
      }
      char moved, zoneChanged;
      pos5dc.sub_49045c(&xform.p, &moved, &zoneChanged);
      if (moved)
      {
         mask |= 0x400;
         if (zoneChanged)
            mask |= 0x800;
      }
      curVel.x = (int)((lVelocity.x + 64.0f) * 32.0f);
      curVel.y = (int)((lVelocity.y + 64.0f) * 32.0f);
      curVel.z = (int)((lVelocity.z + 64.0f) * 32.0f);
      if (curVel != sentVel)
      {
         sentVel = curVel;
         mask |= 0x2000;
      }
      setMaskBits(mask);
   }
}
