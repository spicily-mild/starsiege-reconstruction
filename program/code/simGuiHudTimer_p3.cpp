// Reconstruction (partial file p3 of the HUD timer label, HudMtrTimer). Retail 1.000 0x526710-0x5269a8 (updateClock, with its switch table).
// Cut from recon/program/code/simGuiHudTimer.cpp (the work draft). Name updateClock is a GUESS (0.3), see simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x526710 (GUESS 0.3): advances the clock and rewrites the second line when the shown second changes
void HudMtrTimer::updateClock()
{
   float prev = curTime;
   float dt = manager->getCurrentTime() - lastTime;
   lastTime = manager->getCurrentTime();
   switch (timerState)
   {
      case 2:
         curTime += dt;
         if (hudFlag1c8)
            return;
         if (curTime > 3.0f)
         {
            clearDisplay();
            hudSlot67();
            return;
         }
         setVisible(((int) (curTime * 2.0f) % 2) == 1);
         return;
      case 1:
         curTime += dt;
         if (curTime > duration)
         {
            curTime = duration;
            timerState = 2;
         }
         break;
      case 0:
         curTime -= dt;
         if (curTime < 1.0f)
         {
            curTime = 0;
            timerState = 2;
         }
         break;
      case 3:
         return;
   }
   int now = (int) curTime;
   curTime = (timerState == 2) ? 0.0f : curTime;
   if (now != (int) prev || dirty)
   {
      dirty = false;
      TextWrap *line = lineAt(1);
      char buf[64];
      if (duration < 60.0f)
      {
         if ((float) now < 10.0f)
            sprintf(buf, ":0%i", now);
         else
            sprintf(buf, ":%i", now);
      }
      else if (now < 600)
         sprintf(buf, "0%i:%i%i", now / 60, (now % 60) / 10, now % 10);
      else
         sprintf(buf, "%i:%i%i", now / 60, (now % 60) / 10, now % 10);
      line->setText(buf);
   }
}

};
