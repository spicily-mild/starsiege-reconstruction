// Reconstruction (partial file p1 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c174-0x50c378: hudSlot63, hudSlot62). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c174 (slot 63): the position of the control as a fraction (0..1) of the room left in its parent (the HUD manager 0x28b or the canvas content control)
void HudBaseCtrl::hudSlot63(Point2F s)
{
   hudScale = s;
   if (hudScale.x < 0)
      hudScale.x = 0;
   if (hudScale.x > 1)
      hudScale.x = 1;
   if (hudScale.y < 0)
      hudScale.y = 0;
   if (hudScale.y > 1)
      hudScale.y = 1;
   Control *content = 0;
   if (hudFlag1bc)
      content = dynamic_cast<Control *>(manager->findObject(0x28b));
   else
   {
      if (root)
         content = root->getContentControl();
   }
   if (content)
   {
      Point2I room = content->extent;
      room -= extent;
      position.set((int)(hudScale.x * room.x), (int)(hudScale.y * room.y));
      if (position.x < 0)
         position.x = 0;
      if (position.y < 0)
         position.y = 0;
      if (position.x >= room.x)
         position.x = room.x - 1;
      if (position.y >= room.y)
         position.y = room.y - 1;
      Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
      if (layout && hudInt1e4)
      {
         int t = hudMeterTable[hudInt1e4].type;
         Point2F p = hudScale;
         layout->entry[t].pos = p;
      }
   }
}

// 0x50c348 (slot 62): is the point inside the control (0..extent)?
bool HudBaseCtrl::hudSlot62(Point2I pt)
{
   if (pt.x < 0 || pt.x > extent.x || pt.y < 0 || pt.y > extent.y)
      return false;
   return true;
}

}
