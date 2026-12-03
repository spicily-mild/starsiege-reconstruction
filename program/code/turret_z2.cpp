// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x444c78: tick, 300 B). Names are GUESSES (turret_wc.h).
#include "code/turret_wc.h"

extern bool missionStarted;       // 0x6b764c (PlayerManager.cpp)
extern char turretEv419Value;     // 0x6b9848 (turret_x5.cpp)

// 0x444c78 (GUESS name): the per-step update of a turret; each timer's trip bit gates one job
void Turret::tick()
{
   if (missionStarted && turretEv419Value == 0)
   {
      if ((bool)timers[0])
         retarget();
      if (target != 0 && (bool)timers[1])
         averageAim();
      objE64.sub_54cbf0(timeNow);
      shield.tick((TMat3F *)&getTransform(), timeNow);
      sensor.sub_54d938((Vehicle *)(void *)this, 0, getTransform().p, timeNow);
      aimWeapons();
      if (target != 0 && (bool)timers[2] && !orderFlags.test(0x400))
         fireStep();
      if ((bool)timers[3])
         setMaskBits(0x1d00080);
   }
}
