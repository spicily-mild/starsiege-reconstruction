// Reconstruction (partial file m6q of the HudMapView file, Starsiege-only; retail 1.000 0x5128a8-0x5128d4: onMouseMove). 152nd run we_hudbase. updateHover is a stand-in for retail 0x50dce8 (992 B, args: this, bool in dl, Point2I on the stack; the header names 0x50e0c8 maskAt, the blockmap names 0x50dce8 maskAt: REQUEST to rename).
#include "hudBase_p.h"

namespace SimGui
{

void updateHover(HudMapView *map, bool flag, Point2I local);   // 0x50dce8 (GUESS 0.2: stand-in, not written)

// 0x5128a8 (slot 55)
void HudMapView::onMouseMove(const Event &event)
{
   updateHover(this, false, globalToLocalCoord(event.ptMouse));
   Responder::onMouseMove(event);
}

}
