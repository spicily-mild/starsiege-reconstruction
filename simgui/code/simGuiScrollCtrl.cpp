//------------------------------------------------------------------------------
// Description 
//    
// $Workfile$
// $Revision$
// $Author  $
// $Modtime $
//
//------------------------------------------------------------------------------

#include "code\simGuiCtrl_sh.h"   // SHADOW (scroll_Line_H/V without the RectI argument: header change request)
#include <g_surfac.h>
#include <inspect.h>
#include "simGuiArrayCtrl.h"
#include "code\simGuiScrollCtrl_sh.h"   // SHADOW HEADER (scrollTo(Int32,Int32), int thumbAnchorPos): until the shared header takes the change request
#include "editor.strings.h"
#include "g_bitmap.h"
#include "r_clip.h"
#include "simResource.h"

namespace SimGui
{

// GUESS (retail 0x5c8b34, 84 B, called from four places in this file): the content control's child, last element, as a Control
static Control *contentChild(ScrollContentCtrl *c)
{
   if (c->empty())
      return NULL;
   return dynamic_cast<Control *>((*c)[c->size() - 1]);
}

void ScrollContentCtrl::childResized(Control *child)
{
   ((ScrollCtrl *) parent)->computeSizes();

   Parent::childResized(child);
}

void ScrollContentCtrl::removeObject(SimObject *object)
{
   Parent::removeObject(object);
   ScrollCtrl *sctrl = NULL;
   if(parent)
      sctrl = dynamic_cast<ScrollCtrl *>(parent);
   if(sctrl)
      sctrl->computeSizes();
}

void ScrollContentCtrl::setParentDisabled(bool disabled)
{
   ScrollCtrl *pCtrl = dynamic_cast<ScrollCtrl*>(parent);
   if (pCtrl) pCtrl->disabled = disabled;
}

void ScrollContentCtrl::setParentBoarder(bool on_off, BYTE color, BYTE selColor, BYTE disColor)
{
   if (parent)
   {
      parent->mbBoarder = on_off;
      parent->boarderColor = color;
      parent->selectBoarderColor = selColor;
      parent->ghostBoarderColor = disColor;
   }
}
   
void ScrollContentCtrl::setParentOpaque(bool on_off, BYTE color, BYTE selColor, BYTE disColor)
{
   if (parent)
   {
      parent->mbOpaque = on_off;
      parent->fillColor = color;
      parent->selectFillColor = selColor;
      parent->ghostFillColor = disColor;
   }
}

ScrollCtrl::ScrollCtrl()
{
   extent.set(200,200);
   borderThickness = 1;
   scrollBarThickness = 16;
   scrollBarArrowBtnLength = 16;
   stateDepressed = false;
   curHitRegion = None;
   disabled = FALSE;

   willFirstRespond = true;
   thumbAnchorPos = 0;

   forceVScrollBar = ScrollBarAlwaysOn;
   forceHScrollBar = ScrollBarAlwaysOn;

   vThumbPos = 0;
   hThumbPos = 0;

   pbaTag = IDPBA_SCROLL_DEFAULT;
   contentCtrl = NULL;
}

void ScrollCtrl::setContentBoarder(bool on_off, BYTE color, BYTE selColor, BYTE disColor)
{
   if (contentCtrl)
   {
      contentCtrl->mbBoarder = on_off;
      contentCtrl->boarderColor = color;
      contentCtrl->selectBoarderColor = selColor;
      contentCtrl->ghostBoarderColor = disColor;
   }
}
   
void ScrollCtrl::setContentOpaque(bool on_off, BYTE color, BYTE selColor, BYTE disColor)
{
   if (contentCtrl)
   {
      contentCtrl->mbOpaque = on_off;
      contentCtrl->fillColor = color;
      contentCtrl->selectFillColor = selColor;
      contentCtrl->ghostFillColor = disColor;
   }
}

void ScrollCtrl::resize(const Point2I &newPos, const Point2I &newExt)
{
   Parent::resize(newPos, newExt);
   computeSizes();
}

void ScrollCtrl::loadBitmapArray()
{
   const char *pbaName = SimTagDictionary::getString(manager, pbaTag);
   if(pbaName)
   {
      bma = SimResource::get(manager)->load(pbaName, true);
      if(bool(bma))
      {
         baseThumbSize = bma->getBitmap(BmpVerticalThumbTopCap)->getHeight() +
                        bma->getBitmap(BmpVerticalThumbBottomCap)->getHeight();
         scrollBarThickness = bma->getBitmap(BmpVerticalPage)->getWidth();
         scrollBarArrowBtnLength = bma->getBitmap(BmpUpArrow)->getHeight();
      }
   }
   computeSizes();
}

bool ScrollCtrl::onAdd()
{
   if(!Parent::onAdd())
      return false;
   if(!size())
   {
      ScrollContentCtrl *ctrl = new ScrollContentCtrl();
      ctrl->setSizingOptions(Control::horizResizeWidth, Control::vertResizeHeight);
      manager->addObject(ctrl);
      Control::addObject(ctrl);
   }
   contentCtrl = (ScrollContentCtrl *) front();

   loadBitmapArray();

   return true;
}

void ScrollCtrl::onWake()
{
   Parent::onWake();
   computeSizes();
}

void ScrollCtrl::editResized()
{
   computeSizes();
}

bool ScrollCtrl::calcChildExtents(Point2I *pos, Point2I *ext)
{
   if(!contentCtrl->size())
      return false;
   else
   {
      Control *ctrl = contentChild(contentCtrl);
      *ext = ctrl->extent;
      *pos = ctrl->position;
   }
   return true;
}

SimObject *ScrollCtrl::addObject(SimObject *object)
{
   if(contentCtrl)
   {
      SimObject *ret = contentCtrl->addObject(object);
      computeSizes();
      return ret;
   }
   else
   {
      AssertFatal(dynamic_cast<ScrollContentCtrl *>(object) != NULL,"Yikes!!");
      return Parent::addObject(object);
   }
}

void ScrollCtrl::computeSizes()
{
   Point2I pos(borderThickness, borderThickness);
   Point2I ext(extent.x - (borderThickness << 1), extent.y - (borderThickness << 1));
   Point2I cpos;
   Point2I cext;
   hBarEnabled = false;
   vBarEnabled = false;
   hasVScrollBar = (forceVScrollBar == ScrollBarAlwaysOn);
   hasHScrollBar = (forceHScrollBar == ScrollBarAlwaysOn);

   setUpdate();

   if(calcChildExtents(&cpos, &cext))
   {
      if(hasVScrollBar)
         ext.x -= scrollBarThickness;
      if(hasHScrollBar)
         ext.y -= scrollBarThickness;

      if(cext.x > ext.x && (forceHScrollBar == ScrollBarDynamic))
      {
         hasHScrollBar = true;
         ext.y -= scrollBarThickness;
      }
      if(cext.y > ext.y && (forceVScrollBar == ScrollBarDynamic))
      {
         hasVScrollBar = true;
         ext.x -= scrollBarThickness;
         // doh! ext.x changed, so check hscrollbar again
         if(cext.x > ext.x && !hasHScrollBar && (forceHScrollBar == ScrollBarDynamic))
         {
            hasHScrollBar = true;
            ext.y -= scrollBarThickness;
         }
      }
      contentCtrl->position = pos;
      contentCtrl->extent = ext;

      // see if the child controls need to be repositioned (null space in control)
      Point2I delta(0,0);

      if(cpos.x > 0)
         delta.x = -cpos.x;
      else if(ext.x > cpos.x + cext.x)
      {
         Int32 diff = ext.x - (cpos.x + cext.x);
         delta.x = min(-cpos.x, diff);
      }
      if(cpos.y > 0)
         delta.y = -cpos.y;
      else if(ext.y > cpos.y + cext.y)
      {
         Int32 diff = ext.y - (cpos.y + cext.y);
         delta.y = min(-cpos.y, diff);
      }
      // apply the deltas to the children...
      if(delta.x || delta.y)
      {
         SimGroup::iterator i;
         for(i = contentCtrl->begin(); i != contentCtrl->end();i++)
         {
            Control *ctrl = (Control *) (*i);
            ctrl->position += delta;
         }
         cpos += delta;
      }
      if(cext.x < ext.x)
         cext.x = ext.x;
      if(cext.y < ext.y)
         cext.y = ext.y;

      // enable needed scroll bars
      if(cext.x > ext.x)
         hBarEnabled = true;
      if(cext.y > ext.y)
         vBarEnabled = true;

   }
   // build all the rectangles and such...
   calcScrollRects();
   calcThumbs(cpos, cext);
}

void ScrollCtrl::calcScrollRects(void)
{
   if(hasHScrollBar)
   {
      leftArrowRect(borderThickness, extent.y - borderThickness - scrollBarThickness,
         borderThickness + scrollBarArrowBtnLength, extent.y - borderThickness);
      rightArrowRect(extent.x - borderThickness - (hasVScrollBar ? scrollBarThickness : 0) - scrollBarArrowBtnLength, extent.y - borderThickness - scrollBarThickness, 
         extent.x - borderThickness - (hasVScrollBar ? scrollBarThickness : 0), extent.y - borderThickness);
      hTrackRect(leftArrowRect.lowerR.x, leftArrowRect.upperL.y,
                     rightArrowRect.upperL.x, rightArrowRect.lowerR.y);
   }
   if(hasVScrollBar)
   {
      upArrowRect(extent.x - borderThickness - scrollBarThickness, borderThickness,
         extent.x - borderThickness, borderThickness + scrollBarArrowBtnLength);
      downArrowRect(extent.x - borderThickness - scrollBarThickness, extent.y - borderThickness - (hasHScrollBar ? scrollBarThickness : 0) - scrollBarArrowBtnLength,
         extent.x - borderThickness, extent.y - borderThickness - (hasHScrollBar ? scrollBarThickness : 0));
      vTrackRect(upArrowRect.upperL.x, upArrowRect.lowerR.y,
                     downArrowRect.lowerR.x, downArrowRect.upperL.y);
   }
}

void ScrollCtrl::calcThumbs(Point2I cpos, Point2I cext)
{
   Point2I ext = contentCtrl->extent;
   if(hBarEnabled)
   {
      float pos = -cpos.x / float(cext.x - ext.x);
      float width = ext.x / float(cext.x);

      hThumbSize = max(baseThumbSize, Int32(width * hTrackRect.len_x()));
      hThumbPos = hTrackRect.upperL.x + pos * (hTrackRect.len_x() - hThumbSize);
   }
   if(vBarEnabled)
   {
      float pos = -cpos.y / float(cext.y - ext.y);
      float width = ext.y / float(cext.y);

      vThumbSize = max(baseThumbSize, Int32(width * vTrackRect.len_y()));
      vThumbPos = vTrackRect.upperL.y + pos * (vTrackRect.len_y() - vThumbSize);
   }
}

ScrollCtrl::Region ScrollCtrl::findHitRegion(const Point2I &pt)
{
   if (vBarEnabled && hasVScrollBar)
   {
      if(rectClip(&pt, &upArrowRect))
         return UpArrow;
      else if(rectClip(&pt, &downArrowRect))
         return DownArrow;
      else if(rectClip(&pt, &vTrackRect))
      {
         if(pt.y < vThumbPos)
            return UpPage;
         else if(pt.y < vThumbPos + vThumbSize)
            return VertThumb;
         else
            return DownPage;
      }
   }
   if (hBarEnabled && hasHScrollBar)
   {
      if(rectClip(&pt, &leftArrowRect))
         return LeftArrow;
      else if(rectClip(&pt, &rightArrowRect))
         return RightArrow;
      else if(rectClip(&pt, &hTrackRect))
      {
         if(pt.x < hThumbPos)
            return LeftPage;
         else if(pt.x < hThumbPos + hThumbSize)
            return HorizThumb;
         else
            return RightPage;
      }
   }
   return None;
}

void ScrollCtrl::onMouseRepeat(const Event &event)
{
   event;

   if (stateDepressed)
   {
      scrollByRegion(curHitRegion);

      Region hit = findHitRegion(curMousePos);
      if ((curHitRegion != VertThumb) && (curHitRegion != HorizThumb))
         stateDepressed = (hit == curHitRegion);
   }
}   

bool ScrollCtrl::wantsTabListMembership()
{
   return true;
}   

bool ScrollCtrl::loseFirstResponder()
{
   setUpdate();
   return true;
}   

bool ScrollCtrl::becomeFirstResponder()
{
   setUpdate();
   if (isVisible() && (hBarEnabled || vBarEnabled))
      return willFirstRespond;
   return false;
}

void ScrollCtrl::onKeyDown(const Event &event)
{
   if (willFirstRespond)
   {
      switch(event.diKeyCode)
      {
         case DIK_RIGHT:
            scrollByRegion(RightArrow);
            return;
         case DIK_LEFT:
            scrollByRegion(LeftArrow);
            return;
         case DIK_DOWN:
            scrollByRegion(DownArrow);
            return;
         case DIK_UP:
            scrollByRegion(UpArrow);
            return;
         case DIK_PGUP:
            scrollByRegion(UpPage);
            return;
         case DIK_PGDN:
            scrollByRegion(DownPage);
            return;
      }
   }
   Parent::onKeyDown(event);
}   

void ScrollCtrl::onKeyRepeat(const Event &event)
{
   if(root->getFirstResponder() == this)
      onKeyDown(event);
}

void ScrollCtrl::onMouseDown(const Event &event)
{
   root->mouseLock(this); 
   root->makeFirstResponder(this);

   setUpdate();
   
   curMousePos = globalToLocalCoord(event.ptMouse);
   curHitRegion = findHitRegion(curMousePos);
   stateDepressed = true;

   scrollByRegion(curHitRegion);

   if(curHitRegion == VertThumb)
   {
      thumbAnchorPos = vThumbPos;
      thumbDelta = curMousePos.y - vThumbPos;
   }
   else if(curHitRegion == HorizThumb)
   {
      thumbAnchorPos = hThumbPos;
      thumbDelta = curMousePos.x - hThumbPos;
   }
}

void ScrollCtrl::onMouseUp(const Event &)
{
   if(root->getMouseLockedControl() == this)
      root->mouseUnlock();

   setUpdate();

   curHitRegion = None;
   stateDepressed = false;
}

void ScrollCtrl::onMouseDragged(const Event &event)
{
   curMousePos = globalToLocalCoord(event.ptMouse);
   setUpdate();

   if ( (curHitRegion != VertThumb) && (curHitRegion != HorizThumb) )
   {
      Region hit = findHitRegion(curMousePos);
      if (hit != curHitRegion)
         stateDepressed = false;
      else
         stateDepressed = true;
   }
   else
   {
      Point2I cext = contentCtrl->extent;
      Control *ctrl = contentChild(contentCtrl);
      Point2I ext = ctrl->extent;
      if (curHitRegion == VertThumb)
      {
         float f = (curMousePos.y - thumbDelta - vTrackRect.upperL.y) /
            float(vTrackRect.len_y() - vThumbSize);
         scrollTo(ctrl->position.x, Int32(f * (cext.y - ext.y)));
      }
      else if (curHitRegion == HorizThumb)
      {
         float f = (curMousePos.x - thumbDelta - hTrackRect.upperL.x) /
            float(hTrackRect.len_x() - hThumbSize);
         scrollTo(Int32(f * (cext.x - ext.x)), ctrl->position.y);
      }
   }
}  

void ScrollCtrl::scrollByRegion(Region reg)
{
   Point2I cext = contentCtrl->extent;
   Control *ctrl = contentChild(contentCtrl);
   if (vBarEnabled)
   {
      switch (reg)
      {
         case DownPage:
            scrollTo(ctrl->position.x, ctrl->scroll_Line_V() + (ctrl->position.y - cext.y));
            break;
         case UpPage:
            scrollTo(ctrl->position.x, (ctrl->position.y + cext.y) - ctrl->scroll_Line_V());
            break;
         case DownArrow:
            scrollTo(ctrl->position.x, ctrl->position.y - ctrl->scroll_Line_V());
            break;
         case UpArrow:
            scrollTo(ctrl->position.x, ctrl->scroll_Line_V() + ctrl->position.y);
            break;
      }
   }
   if (hBarEnabled)
   {
      switch (reg)
      {
         case RightPage:
            scrollTo(ctrl->scroll_Line_H() + (ctrl->position.x - cext.x), ctrl->position.y);
            break;
         case LeftPage:
            scrollTo((ctrl->position.x + cext.x) - ctrl->scroll_Line_H(), ctrl->position.y);
            break;
         case RightArrow:
            scrollTo(ctrl->position.x - ctrl->scroll_Line_H(), ctrl->position.y);
            break;
         case LeftArrow:
            scrollTo(ctrl->scroll_Line_H() + ctrl->position.x, ctrl->position.y);
            break;
      }
   }
}   

void ScrollCtrl::scrollTo(Int32 x, Int32 y)
{
   Point2I cext = contentCtrl->extent;
   if(contentCtrl->size())
   {
      Control *ctrl = contentChild(contentCtrl);
      Point2I ext = ctrl->extent;
      setUpdate();
      if(x < cext.x - ext.x)
         x = cext.x - ext.x;
      if(x > 0)
         x = 0;
      if(y < cext.y - ext.y)
         y = cext.y - ext.y;
      if(y > 0)
         y = 0;
      ctrl->position.set(x, y);
      calcThumbs(ctrl->position, ext);
   }
}

void ScrollCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   // draw border
   drawBorder(sfc, offset);
   
   // draw scroll bars
   if (hasVScrollBar)
      drawVScrollBar(sfc, offset);
   if (hasHScrollBar)
      drawHScrollBar(sfc, offset);
   if (hasVScrollBar && hasHScrollBar)
      drawScrollCorner(sfc, offset);
   // draw content and its children
   renderChildControls(sfc, offset, updateRect);
}

void ScrollCtrl::drawBorder(GFXSurface *sfc, const Point2I &offset)
{
   RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
   
   if (mbOpaque)
   {
      sfc->drawRect2d_f(&r, (!disabled ? fillColor : ghostFillColor));
   }

   if (mbBoarder)
   {
      //if (root->getFirstResponder() == this)
      //   sfc->drawRect2d(&r, 0);
      //else   
         sfc->drawRect2d(&r, (!disabled ? boarderColor : ghostBoarderColor));
   }
}   

void ScrollCtrl::drawVScrollBar(GFXSurface *sfc, const Point2I &offset)
{
   Point2I pos = offset;
   pos += upArrowRect.upperL;

   GFXBitmap *bitmap;
   bitmap = bma->getBitmap ( vBarEnabled ?
      ((curHitRegion == UpArrow && stateDepressed) ? BmpUpArrowSelected : BmpUpArrow) :
      BmpUpArrowDisabled);

   sfc->drawBitmap2d( bitmap, &pos);

   pos.y += scrollBarArrowBtnLength;
   int end;
   if(vBarEnabled)
      end = vThumbPos + offset.y;
   else
      end = downArrowRect.upperL.y + offset.y;

   bitmap = bma->getBitmap( vBarEnabled ?
      ((curHitRegion == UpPage && stateDepressed) ? BmpVerticalPageSelected : BmpVerticalPage) :
      BmpVerticalPageDisabled);
      
   if (end > pos.y)
   {
      sfc->drawBitmap2d(bitmap, &pos, &Point2I(bitmap->getWidth(), end - pos.y));
   }
   
   pos.y = end;
   if(vBarEnabled)
   {
      bool thumbSelected = (curHitRegion == VertThumb && stateDepressed && bma->getCount() > BmpVerticalThumbSelected);
      GFXBitmap *ttop = bma->getBitmap( (thumbSelected) ? BmpVerticalThumbTopCapSelected : BmpVerticalThumbTopCap );
      GFXBitmap *tmid = bma->getBitmap( (thumbSelected) ? BmpVerticalThumbSelected : BmpVerticalThumb);
      GFXBitmap *tbot = bma->getBitmap( (thumbSelected) ? BmpVerticalThumbBottomCapSelected : BmpVerticalThumbBottomCap);

      // draw the thumb
      sfc->drawBitmap2d(ttop, &pos);
      pos.y += ttop->getHeight();
      end = vThumbPos + vThumbSize - tbot->getHeight() + offset.y;

      if (end > pos.y)
      {
         sfc->drawBitmap2d(tmid, &pos, &Point2I(tmid->getWidth(), end - pos.y));
      }
      pos.y = end;
      sfc->drawBitmap2d(tbot, &pos);
      pos.y += tbot->getHeight();
      end = vTrackRect.lowerR.y + offset.y;

      bitmap = bma->getBitmap( (curHitRegion == DownPage && stateDepressed) ?
         BmpVerticalPageSelected : BmpVerticalPage);
      if (end > pos.y)
      {
         sfc->drawBitmap2d(bitmap, &pos, &Point2I(bitmap->getWidth(), end - pos.y));
      }
      pos.y = end;
   }
   bitmap = bma->getBitmap ( vBarEnabled ?
      ((curHitRegion == DownArrow && stateDepressed ) ? 
         BmpDownArrowSelected : BmpDownArrow) : BmpDownArrowDisabled);

   sfc->drawBitmap2d(bitmap, &pos);
} 

void ScrollCtrl::drawHScrollBar(GFXSurface *sfc, const Point2I &offset)
{
   Point2I pos = offset;
   pos += leftArrowRect.upperL;

   GFXBitmap *bitmap;
   bitmap = bma->getBitmap ( hBarEnabled ?
      ((curHitRegion == LeftArrow && stateDepressed) ? BmpLeftArrowSelected : BmpLeftArrow) :
      BmpLeftArrowDisabled);

   sfc->drawBitmap2d( bitmap, &pos);

   pos.x += scrollBarArrowBtnLength;
   int end;
   if(hBarEnabled)
      end = hThumbPos + offset.x;
   else
      end = rightArrowRect.upperL.x + offset.x;

   bitmap = bma->getBitmap( hBarEnabled ?
      ((curHitRegion == LeftPage && stateDepressed) ? BmpHorizontalPageSelected : BmpHorizontalPage) :
      BmpHorizontalPageDisabled);

   if (end > pos.x)
   {
      sfc->drawBitmap2d(bitmap, &pos, &Point2I(end - pos.x, bitmap->getHeight()));
   }
   
   pos.x = end;
   if(hBarEnabled)
   {
      bool thumbSelected = (curHitRegion == HorizThumb && stateDepressed && bma->getCount() > BmpHorizontalThumbSelected);
      GFXBitmap *ttop = bma->getBitmap( (thumbSelected) ? BmpHorizontalThumbLeftCapSelected : BmpHorizontalThumbLeftCap );
      GFXBitmap *tmid = bma->getBitmap( (thumbSelected) ? BmpHorizontalThumbSelected : BmpHorizontalThumb);
      GFXBitmap *tbot = bma->getBitmap( (thumbSelected) ? BmpHorizontalThumbRightCapSelected : BmpHorizontalThumbRightCap);

      // draw the thumb
      sfc->drawBitmap2d(ttop, &pos);
      pos.x += ttop->getWidth();
      end = hThumbPos + hThumbSize - tbot->getWidth() + offset.x;
      if (end > pos.x)
      {
         sfc->drawBitmap2d(tmid, &pos, &Point2I(end - pos.x, tmid->getHeight()));
      }
      pos.x = end;
      sfc->drawBitmap2d(tbot, &pos);
      pos.x += tbot->getWidth();
      end = hTrackRect.lowerR.x + offset.x;

      bitmap = bma->getBitmap( (curHitRegion == RightPage && stateDepressed) ?
         BmpHorizontalPageSelected : BmpHorizontalPage);

      if (end > pos.x)
      {
         sfc->drawBitmap2d(bitmap, &pos, &Point2I(end - pos.x, bitmap->getHeight()));
      }
      pos.x = end;
   }
   bitmap = bma->getBitmap ( hBarEnabled ?
      ((curHitRegion == RightArrow && stateDepressed) ? BmpRightArrowSelected : BmpRightArrow) :
      BmpRightArrowDisabled);

   sfc->drawBitmap2d(bitmap, &pos);
}   

void ScrollCtrl::drawScrollCorner(GFXSurface *sfc, const Point2I &offset)
{
   Point2I pos = offset;
   pos.x += rightArrowRect.lowerR.x;
   pos.y += rightArrowRect.upperL.y;
   sfc->drawBitmap2d(bma->getBitmap(BmpResizeBox), &pos);
}   

void ScrollCtrl::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_PBA_TAG, true, "IDPBA_SCROLL*", pbaTag);
   insp->write(IDITG_HANDLE_ARROW_KEYS, (bool)willFirstRespond);
   insp->writeSimTagPairList(IDITG_HORIZ_BAR, forceHScrollBar, 3, 
      IDITG_SBAR_ALWAYS_ON, ScrollBarAlwaysOn,
      IDITG_SBAR_ALWAYS_OFF, ScrollBarAlwaysOff,
      IDITG_SBAR_DYNAMIC, ScrollBarDynamic);
   insp->writeSimTagPairList(IDITG_VERT_BAR, forceVScrollBar, 3,
      IDITG_SBAR_ALWAYS_ON, ScrollBarAlwaysOn,
      IDITG_SBAR_ALWAYS_OFF, ScrollBarAlwaysOff,
      IDITG_SBAR_DYNAMIC, ScrollBarDynamic);
}   
                
void ScrollCtrl::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   
   insp->read(IDITG_PBA_TAG, NULL, NULL, pbaTag); 
   insp->read(IDITG_HANDLE_ARROW_KEYS, (bool)willFirstRespond);
   insp->readSimTagPairList(IDITG_HORIZ_BAR, forceHScrollBar);
   insp->readSimTagPairList(IDITG_VERT_BAR, forceVScrollBar);
   loadBitmapArray();
}   

Persistent::Base::Error ScrollCtrl::write( StreamIO &sio, int version, int user )
{
   sio.write(pbaTag);
   sio.write(willFirstRespond);
   sio.write(forceHScrollBar);
   sio.write(forceVScrollBar);
   sio.write(false);   // retail 1.000 still writes one constant-0 bool here (0x5cab50): a leftover of the dropped constant-thumb flag (GUESS)
   
   return Parent::write(sio, version, user);
}

Persistent::Base::Error ScrollCtrl::read( StreamIO &sio, int version, int user)
{
   sio.read(&pbaTag);
   sio.read(&willFirstRespond);
   sio.read(&forceHScrollBar);
   sio.read(&forceVScrollBar);
   bool unusedFlag;   // GUESS (name): retail 0x5cabec reads and drops one bool; retail keeps its store, bcc here drops it (3 B differ)
   sio.read(&unusedFlag);

   return Parent::read(sio, version, user);
}

};
