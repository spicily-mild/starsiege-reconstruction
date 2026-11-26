// Reconstruction (partial file p4 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c528-0x50c780: mouse handlers, hudSlot65, getMouseCursorTag). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c528 (slot 54)
void HudBaseCtrl::onMouseDown(const Event &event)
{
   if (!hudFlag1c8 || !hudSlot62(globalToLocalCoord(event.ptMouse)))
   {
      hudFlag1d0 = false;
      Parent::onMouseDown(event);
      return;
   }
   root->mouseLock(this);
   hudFlag1d0 = true;
   dragStart = event.ptMouse;
   dragScale = hudScale;
}

// 0x50c5a8 (slot 55)
void HudBaseCtrl::onMouseUp(const Event &event)
{
   if (!hudFlag1d0)
   {
      Parent::onMouseUp(event);
      return;
   }
   if (this == root->getMouseLockedControl())
      root->mouseUnlock();
   hudFlag1d0 = false;
}

// 0x50c5dc (slot 56): a drag moves the control by the mouse travel as a fraction of the room
void HudBaseCtrl::onMouseDragged(const Event &event)
{
   if (!hudFlag1d0)
   {
      Parent::onMouseUp(event);   // retail calls 0x5bcd40 = ActiveCtrl::onMouseUp here (name by address; ActiveCtrl has no separate onMouseDragged there)
      return;
   }
   Point2I delta = event.ptMouse;
   delta -= dragStart;
   Control *content;
   if (hudFlag1bc)
      content = dynamic_cast<Control *>(manager->findObject(0x28b));
   else
      content = root->getContentControl();
   Point2I room = content->extent;
   room -= extent;
   Point2F d(delta.x / (float) room.x, delta.y / (float) room.y);
   Point2F n(dragScale.x + d.x, dragScale.y + d.y);
   hudSlot63(n);
}

// 0x50c700 (slot 65)
void HudBaseCtrl::hudSlot65(int m)
{
   hudMode = m;
}

// 0x50c708 (slot 40)
Int32 HudBaseCtrl::getMouseCursorTag()
{
   Point2I mouse = root->getCursorPos();
   if (hudFlag1d0)
      return 0x224da;
   if (hudFlag1c8)
   {
      if (hudSlot62(globalToLocalCoord(mouse)))
         return 0x224dc;
   }
   return 0;
}

}
