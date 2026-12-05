// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49eb08, 1,204 B). Names GUESSES (0.3).
// Blend step after a ghost update: counts the step, (offline) copies the peer vehicle's state into the update slots, then either snaps
// (sub_49e8c0) or derives the velocity, heading-rate and aim-rate targets from the update. pi / -pi are doubles at 0x49efa8/0x49efb4, 2pi a float.
#include "hercf_w9_p.h"

void HercF9::sub_49eb08()
{
   flagBf1 = false;
   wv()->stepCount++;
   if (gSaveGame.flag16f0 && !flag2fd)
   {
      Peer1fc *peer = getUnk1fc();
      TMat3F *m;
      wv()->h3c = tmatHeading(m = &peer->xform94);
      wv()->h40 = peer->f1c0;
      wv()->recF60 = peer->f4f4;
      Point3F *pa;
      wv()->aimX64 = Point3F(*(pa = &peer->aim444)).x;
      wv()->aimZ68 = Point3F(*(pa = &peer->aim444)).z;
      wv()->recPos = m->p;
      wv()->recVel = peer->vel194;
      wv()->recF5c = peer->f4f0;
   }
   float now = mgr()->getCurrentTime();
   float dt = wv()->netTimeB38 - wv()->lastTimeBfc;
   if (dt < 0.01f)
      return;
   if (0.6f < dt)
   {
      wv()->stepCount = 1;
      sub_49e8c0();
      return;
   }
   if (!gSaveGame.flag16f0 && wv()->stepCount > 299)
      wv()->stepCount = 1;
   if (wv()->stepCount == 1)
   {
      sub_49e8c0();
      return;
   }
   if (wv()->stepCount != 2)
   {
      float e = now - wv()->stepTime;
      if (dt - e <= dt * 0.5f)
      {
         wv()->stepCount = 1;
         sub_49e8c0();
      }
      else
         dt = dt - e;
   }
   if (now + dt < now)
   {
      wv()->stepCount = 1;
      sub_49e8c0();
      return;
   }
   wv()->stepTime = now + dt;
   wv()->lastTimeBfc = wv()->netTimeB38;
   dt = 1.0f / dt;
   wv()->vel194.x = (wv()->recPos.x - xform.p.x) * dt;
   wv()->vel194.y = (wv()->recPos.y - xform.p.y) * dt;
   wv()->vel194.z = (wv()->recPos.z - xform.p.z) * dt;
   if (-0.1f < wv()->vel194.x && wv()->vel194.x < 0.1f)
      wv()->vel194.x = 0.0f;
   if (-0.1f < wv()->vel194.y && wv()->vel194.y < 0.1f)
      wv()->vel194.y = 0.0f;
   if (-0.1f < wv()->vel194.z && wv()->vel194.z < 0.1f)
      wv()->vel194.z = 0.0f;
   wv()->tgtVel = wv()->recVel;
   unkCcc = (wv()->recF5c - unk4f0) * dt;
   wv()->tgtC10 = wv()->recF5c;
   if (isFlagged())
   {
      bool b;
      b = flags5d8.test(0x10) || flag2fd;
      if (!b)
         goto skipAim;
   }
   wv()->rates.x = (wv()->aimX64 - aimVec.x) * dt;
   tail()->tgt1c = wv()->aimX64;
   wv()->rates.y = (wv()->aimZ68 - aimVec.z) * dt;
   tail()->tgt20 = wv()->aimZ68;
skipAim:
   if (isFlagged())
   {
      bool b = tail()->netFlag || flag2fd;
      if (!b)
         return;
   }
   float h = tmatHeading(&xform);
   float d = wv()->h3c - h;
   if (d > 3.141592653589793)
      d = d - 6.2831855f;
   else if (d < -3.141592653589793)
      d = 6.2831855f + d;
   wv()->v1b8.x = 0;
   wv()->v1b8.y = 0;
   wv()->v1b8.z = d * dt;
   wv()->tgtC0c = wv()->h40;
   unk4f8 = (wv()->recF60 - unk4f4) * dt;
   wv()->tgtC14 = wv()->recF60;
}
