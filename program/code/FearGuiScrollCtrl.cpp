// Reconstruction (retail 1.000), Starsiege-only back-port attempt of tribes/program/code/FearGuiScrollCtrl.cpp: the unit SimGui::GuiScrollCtrl.
// Bounds (evidence): the file starts with the constructor 0x4deb00 (the only user of vtable 0x6d6f14, xref.py), right behind the
// Responder thunks 0x4deaa0-0x4deaf8 that end guiSlider.cpp. Functions 0x4deb1c getMouseCursorTag, 0x4dec10 onRender, 0x4decec onWake, then
// the eight Responder thunks 0x4ded54-0x4ded8c (this - 0x6c, jumps into ScrollCtrl) end the file; 0x4ded94 is the next file's header helper set.
// The Tribes file does not apply: retail has no strings, no bitmap members (size 612 = ScrollCtrl) and none of onAdd/drawBorder/
// inspect*/read/write. Only getMouseCursorTag is a relative (Tribes: hand cursor, region switch).
// This part holds 0x4deb1c-0x4ded54 (the constructor 0x4deb00 is outside the brief's range and emits vtable and thunks, C30).
#include "fearGuiScrollCtrl_p.h"
#include "simGuiCanvas.h"
#include "g_surfac.h"
#include "g_barray.h"
#include "g_bitmap.h"

namespace SimGui
{

GuiScrollCtrl::GuiScrollCtrl()
{
}

// 0x4deb1c (slot 40): the hand cursor over a scroll bar that is enabled (0x224d6), else 0. Region groups: vertical = 0,1,4,5,8
// (up/down arrow, up/down page, vertical thumb) look at vBarEnabled (0x1c1), horizontal = 2,3,6,7,9 at hBarEnabled (0x1c0).
Int32 GuiScrollCtrl::getMouseCursorTag()
{
   Point2I cursorPos = root->getCursorPos();
   if (stateDepressed)
   {
      switch (curHitRegion)
      {
         case LeftArrow: case RightArrow: case LeftPage: case RightPage: case HorizThumb:
            if (hBarEnabled)
               return 0x224d6;
            break;
         case UpArrow: case DownArrow: case UpPage: case DownPage: case VertThumb:
            if (vBarEnabled)
               return 0x224d6;
      }
   }
   switch (findHitRegion(globalToLocalCoord(cursorPos)))
   {
      case LeftArrow: case RightArrow: case LeftPage: case RightPage: case HorizThumb:
         if (hBarEnabled)
            return 0x224d6;
         break;
      case UpArrow: case DownArrow: case UpPage: case DownPage: case VertThumb:
         if (vBarEnabled)
            return 0x224d6;
   }
   return 0;
}

// 0x4dec10 (slot 30): ScrollCtrl::onRender with a frame around the control first
void GuiScrollCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (mbBoarder)
   {
      RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d(&r, boarderColor);
      r.upperL.x++; r.upperL.y++; r.lowerR.x--; r.lowerR.y--;
   }
   if (hasVScrollBar)
      drawVScrollBar(sfc, offset);
   if (hasHScrollBar)
      drawHScrollBar(sfc, offset);
   if (hasVScrollBar && hasHScrollBar)
      drawScrollCorner(sfc, offset);
   renderChildControls(sfc, offset, updateRect);
}

// 0x4decec (slot 44): the resize-box bitmap (index 24) becomes transparent
void GuiScrollCtrl::onWake()
{
   if (bool(bma))
      bma->getBitmap(24)->attribute |= BMA_TRANSPARENT;
   Parent::onWake();
}

};
