// Reconstruction (partial file of the HudBaseCtrl / HudSimpleText file, retail 1.000 0x51279c-0x5128a8: HudMapView::onRightMouseDragged, slot 54: drag the map inside its parent, clamped; names GUESS 0.2). Uses the hudMapZoom_p.h copy of the class header (centerInParent 0x50e35c). 153rd run wf_hudbase_b.
#include "code/hudMapZoom_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x51279c (slot 54)
void HudMapView::onRightMouseDragged(const Event &event)
{
   if (flag204 || !dragging)
   {
      dragging = false;
      Responder::onRightMouseDragged(event);
      return;
   }
   Point2I d = event.ptMouse;
   d -= dragStart;
   dragStart = event.ptMouse;
   if (parent->extent.x < extent.x)
   {
      position.x += d.x;
      if (parent->extent.x > position.x + extent.x)
         position.x = parent->extent.x - extent.x;
      if (position.x > 0)
         position.x = 0;
   }
   if (parent->extent.y < extent.y)
   {
      position.y += d.y;
      if (parent->extent.y > position.y + extent.y)
         position.y = parent->extent.y - extent.y;
      if (position.y > 0)
         position.y = 0;
   }
   centerInParent();
}

}
