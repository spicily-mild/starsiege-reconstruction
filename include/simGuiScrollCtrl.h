//------------------------------------------------------------------------------
// Description 
//    
// $Workfile$
// $Revision$
// $Author  $
// $Modtime $
//
//------------------------------------------------------------------------------

#ifndef _SIMGUISCROLLCTRL_H_
#define _SIMGUISCROLLCTRL_H_

#include "simGuiActiveCtrl.h"
#include "g_barray.h"
#include "darkstar.strings.h"

namespace SimGui
{

// the function of the scroll content control class
// is to notify the parent class that children have resized.
// basically it just calls it's parent (enclosing) control's
// childResized method which turns around and computes new sizes
// for the scroll bars

class ScrollContentCtrl : public Control
{
private:
   typedef Control Parent;
protected:
   void childResized(Control *child);
   void removeObject(SimObject *object);

public:
	void setParentDisabled(bool disabled);
	void setParentBoarder(bool on_off, BYTE color, BYTE selColor, BYTE disColor);
	void setParentOpaque(bool on_off, BYTE color, BYTE selColor, BYTE disColor);

   DECLARE_PERSISTENT(ScrollContentCtrl);
};

class ScrollCtrl : public Control
{
private:
   typedef Control Parent;

protected:
   // the scroll control uses a bitmap array to draw all its
   // stuff... these are the bitmaps it needs:
   Resource<GFXBitmapArray> bma;

   enum BitmapIndices
   {
      BmpUpArrowDisabled = 0,
      BmpUpArrowSelected,
      BmpUpArrow,
      BmpDownArrowDisabled,
      BmpDownArrowSelected,
      BmpDownArrow,
      BmpLeftArrowDisabled,
      BmpLeftArrowSelected,
      BmpLeftArrow,
      BmpRightArrowDisabled,
      BmpRightArrowSelected,
      BmpRightArrow,
      BmpHorizontalThumb,
      BmpHorizontalThumbLeftCap,
      BmpHorizontalThumbRightCap,
      BmpVerticalThumb,
      BmpVerticalThumbBottomCap,
      BmpVerticalThumbTopCap,
      BmpHorizontalPageDisabled,
      BmpHorizontalPageSelected,
      BmpHorizontalPage,
      BmpVerticalPageDisabled,
      BmpVerticalPageSelected,
      BmpVerticalPage,
      BmpResizeBox,
      BmpHorizontalThumbSelected,
      BmpHorizontalThumbLeftCapSelected,
      BmpHorizontalThumbRightCapSelected,
      BmpVerticalThumbSelected,
      BmpVerticalThumbBottomCapSelected,
      BmpVerticalThumbTopCapSelected,      
   };

   ScrollContentCtrl *contentCtrl;  // always have a pointer to the content control

   Int32 borderThickness;           // this gets set per class in the constructor

   // note - it is implicit in the scroll view that the buttons all have the same
   // arrow length and that horizontal and vertical scroll bars have the
   // same thickness

   Int32 scrollBarThickness;        // determined by the width of the vertical page bmp
   Int32 scrollBarArrowBtnLength;   // determined by the height of the up arrow

   bool hBarEnabled;
   bool vBarEnabled;
   bool hasHScrollBar;
   bool hasVScrollBar;

   // retail 1.000: no hBarThumbPos/hBarThumbWidth/vBarThumbPos/vBarThumbWidth floats. Retail ctor 0x5c8c68 zeroes the int
   // thumb positions at 0x1c8 and 0x1d0; hit test 0x5c96f8 reads 0x1c8+0x1c4 and 0x1d0+0x1cc as pos+size; hThumbSize at 0x1c4.

   Int32 hThumbSize;
   Int32 hThumbPos;
   
   Int32 vThumbSize;
   Int32 vThumbPos;

   Int32 baseThumbSize;

   RectI upArrowRect;
   RectI downArrowRect;
   RectI leftArrowRect;
   RectI rightArrowRect;
   RectI vTrackRect;
   RectI hTrackRect;

   // retail 1.000: no line_V/line_H/page_V/page_H (retail ctor 0x5c8c68 sets no 0.1f/0.2f; stateDepressed is at 0x238, right
   // after hTrackRect 0x228-0x237). With the four thumb floats: 32 B, retail sizeof 612 (type descriptor 0x4cddcc).


   //--------------------------------------
   // for determing hit area   
public:		//called by the ComboPopUp class
   enum Region 
   { 
      UpArrow, 
      DownArrow,
      LeftArrow,
      RightArrow, 
      UpPage, 
      DownPage, 
      LeftPage,
      RightPage,
      VertThumb,
      HorizThumb,
      None,
   };
   Region findHitRegion(const Point2I &);

protected:
   Bool stateDepressed;
   Region curHitRegion;
public:
   // reconstruction (retail 1.000): public (H-011). Tribes has it protected; retail MapViewDelegate::onKeyDown 0x547438 calls
   // 0x5c9bfc on a GuiScrollCtrl (sources.py scrollByRegion: Tribes and Tribes 2 protected, no other outside caller).
   void scrollByRegion(Region reg);
protected:

   virtual bool calcChildExtents(Point2I *pos, Point2I *ext);
	virtual void calcScrollRects(void);
   void calcThumbs(Point2I cpos, Point2I cext);
   
   //--------------------------------------
   
   Point2I curMousePos;

   //--------------------------------------
   // for mouse dragging the thumb
   Int32 thumbAnchorPos;     // reconstruction (retail 1.000): 0x248 is an int copy of the thumb pos (0x5c9960), not a float (W-005)
   int thumbDelta;
   //--------------------------------------

public:
	bool disabled;

	void setContentBoarder(bool on_off, BYTE color, BYTE selColor, BYTE disColor);
	void setContentOpaque(bool on_off, BYTE color, BYTE selColor, BYTE disColor);

   void scrollTo(Int32 x, Int32 y);   // reconstruction (retail 1.000): Int32 arguments (0x5c9d98; callers 0x4da581, 0x52b604, 0x52b672; W-005)
   void computeSizes();

   enum {
      ScrollBarAlwaysOn = 0,
      ScrollBarAlwaysOff = 1,
      ScrollBarDynamic = 2,
   };
   // you can change the bitmap array dynamically.
   void loadBitmapArray();

   Int32 forceHScrollBar;
   Int32 forceVScrollBar;
   Int32 pbaTag;

   // retail 1.000: no useConstantHeightThumb (retail inspectWrite 0x5ca900 writes pbaTag 0x25c and one bool 0x260 only).
   Bool willFirstRespond;     // for automatically handling arrow keys

   ScrollCtrl();
   
   ScrollContentCtrl *getScrollContentCtrl() {return contentCtrl;}

   SimObject *addObject(SimObject *object);
   void resize(const Point2I &newPos, const Point2I &newExt);
	Int32 getBorderThickness(void) { return borderThickness; }

   bool wantsTabListMembership();
   bool becomeFirstResponder();
   bool loseFirstResponder();

   bool isDepressed(void) { return stateDepressed; }
   Region getCurHitRegion(void) { return curHitRegion; }

   void onKeyDown(const Event &event);
   void onKeyRepeat(const Event &event);
   void onMouseDown(const Event &event);
   void onMouseRepeat(const Event &event);
   void onMouseUp(const Event &event);
   void onMouseDragged(const Event &event);
   void onWake();
   void editResized();

   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   virtual void drawBorder(GFXSurface *sfc, const Point2I &offset);
   virtual void drawVScrollBar(GFXSurface *sfc, const Point2I &offset);
   virtual void drawHScrollBar(GFXSurface *sfc, const Point2I &offset);
   virtual void drawScrollCorner(GFXSurface *sfc, const Point2I &offset);

   void inspectRead(Inspect *);
   void inspectWrite(Inspect *);

   bool onAdd();

   DECLARE_PERSISTENT(ScrollCtrl);
   Persistent::Base::Error write( StreamIO &sio, int, int );
   Persistent::Base::Error read( StreamIO &sio, int, int );
};   
};

#endif //_SIMGUISCROLLVIEW_H_
