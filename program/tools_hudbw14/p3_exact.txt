// Reconstruction (partial file of the HudMapView file, Starsiege-only; retail 1.000 0x50e35c-0x50e410: HudMapView::centerInParent, GUESS 0.2).
// Bounds: 0x50e2a4-0x50e35c is centerMap (draft simGuiHudBase_x2.cpp, not this run's), 0x50e410 clearSelection starts simGuiHudBase_m3.cpp (swapped).
// Resize the control to its own place (virtual resize, slot 32), centre it in the parent along an axis where the parent is larger, then refresh the
// hover state at the canvas cursor (root+0x1fc cursorPt, converted to integers) in local coordinates and request an update.
#include "hudBase_w14_p.h"
#include "simGuiCanvas.h"

namespace SimGui
{

void HudMapView::centerInParent()
{
   resize(position, extent);
   if (parent->extent.x > extent.x)
      position.x = (parent->extent.x - extent.x) / 2;
   if (parent->extent.y > extent.y)
      position.y = (parent->extent.y - extent.y) / 2;
   updateHover(true, globalToLocalCoord(root->getCursorPos()));
   setUpdate();
}

}
