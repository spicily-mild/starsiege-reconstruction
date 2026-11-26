// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSlider, the options-screen slider (a bitmap-array slider bound to a console
// variable: gamma, CD / 2D / 3D audio volume). Private header of recon/program/code/guiSlider*.cpp (nothing else includes it; the
// layout in optionsDelegate_p.h is a stand-in with the same size). Class name from the retail RTTI (verified); every member and function
// name is a GUESS (confidence 0.3-0.4; the Tribes SimGui::Slider, tribes/darkstar/SimGui/inc/simGuiSlider.h, is the relative: its
// handlers onKeyDown/onKeyRepeat/onMouseDown/onMouseUp/onMouseRepeat/onMouseDragged have the same shape, its members do not).
//
// RTTI (verified): SimGui::GuiSlider 488 B (0x1e8), base SimGui::ActiveCtrl@0 (0x1bc: stateDepressed +0x1ac, stateOver +0x1ad,
// onSelectedCursorTag +0x1b0, active +0x1b4, message +0x1b8), vtable 0x6d6db8 (65 slots), Responder vtable 0x6d6ec4 at +0x6c.
// Layout (constructor 0x4dd7c4, setRange 0x4de310, setCurVal 0x4ddaf4, getThumbPos 0x4de0c4, onRender 0x4de48c, read/write 0x4de8d4/0x4de7b4):
//   +0x1bc Resource<GFXBitmapArray> bma   loaded by loadBitmaps 0x4dda6c from tag 0x2981f (13 bitmaps, bit 1 of each attribute word set):
//                                         0..3 left cap (disabled / idle / focused / pressed), 4..7 right cap, 8..10 stretched middle,
//                                         11 / 12 thumb (idle / dragged); getBitmap(1) is the cap width used by getThumbPos
//   +0x1c0 float minVal                   ctor 0; written / read first of the three persisted floats
//   +0x1c4 float midVal                   ctor 0.5: the value at the middle of the track (pos 0.5); getValue 0x4ddbe8 interpolates
//                                         min..mid below pos 0.5 and mid..max above it (setCurVal 0x4ddaf4 is the inverse)
//   +0x1c8 float maxVal                   ctor 1.0
//   +0x1cc (4 B, the constructor never writes it, nothing reads it)
//   +0x1d0 bool dragging                  ctor 0: the thumb is being dragged (onMouseDown sets it when the click hits the thumb)
//   +0x1d1 bool pageLeft                  ctor 1: a click beside the thumb pages towards the left
//   +0x1d4 Int32 varKind                  ctor 0; setRange 0x4de310 sets 1..4 from the variable name ($pref::Display::gammaValue = 1,
//                                         $pref::CDAudioVolume = 2, $pref::2DAudioVolume = 3, $pref::3DAudioVolume = 4); applyValue
//                                         0x4dd878 acts on it (gamma command, Redbook volume, Sfx::Manager::sm_2dVolumeAtten / sm_3dVolumeAtten)
//   +0x1d8 float pos                      ctor 0: the thumb position 0..1
//   +0x1dc float lineVal                  ctor 0.05 (the arrow keys move pos by it)
//   +0x1e0 float pageVal                  ctor 0.1 (a click beside the thumb moves pos by it)
//   +0x1e4 Int32 tickColor                ctor 0xee: the colour of the three tick lines onRender draws
#ifndef _GUISLIDER_P_H_
#define _GUISLIDER_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include "simResource.h"
#include "resManager.h"
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "inspect.h"

namespace SimGui
{

class GuiSlider : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   Resource<GFXBitmapArray> bma;         // +0x1bc
   float minVal;                         // +0x1c0
   float midVal;                         // +0x1c4
   float maxVal;                         // +0x1c8
   Int32 pad1cc;                         // +0x1cc
   bool dragging;                        // +0x1d0
   bool pageLeft;                        // +0x1d1
   Int32 varKind;                        // +0x1d4
   float pos;                            // +0x1d8
   float lineVal;                        // +0x1dc
   float pageVal;                        // +0x1e0
   Int32 tickColor;                      // +0x1e4

   GuiSlider();                          // 0x4dd7c4
   virtual ~GuiSlider();                 // slot 7 (0x4cde30, another file)
   virtual bool onAdd();                 // slot 13, 0x4dd854
   void applyValue();                    // 0x4dd878 (GUESS 0.3)
   virtual void onWake();                // slot 44, 0x4dda4c
   void loadBitmaps(Int32 tag);          // 0x4dda6c (GUESS 0.4)
   void setCurVal(float v);              // 0x4ddaf4 (GUESS 0.4; Tribes Slider::setCurVal)
   void setVariable(float v);            // 0x4ddbd8 (GUESS 0.2; calls Control::setFloatVariable)
   float getValue();                     // 0x4ddbe8 (GUESS 0.3)
   virtual void onKeyDown(const Event &event);       // slot 59, 0x4ddc60
   virtual void onKeyRepeat(const Event &event);     // slot 62, 0x4ddc88 (a twin file, recon/twins/int/code/Slider_g_4ddc88.cpp)
   bool onKeyLine(const Event &event);   // 0x4ddcb0
   virtual void onMouseDown(const Event &event);     // slot 54, 0x4dddb4
   virtual void onMouseEnter(const Event &event);    // slot 63, 0x4dde30 (Responder; the click sound)
   virtual void onMouseUp(const Event &event);       // slot 55, 0x4dde68
   virtual void onMouseRepeat(const Event &event);   // slot 64, 0x4dde90 (a twin file)
   void onMousePage(const Event &event); // 0x4ddeb4
   virtual void onMouseDragged(const Event &event);  // slot 56, 0x4de00c
   Int32 getThumbPos();                  // 0x4de0c4
   void setThumbPos(Int32 x);            // 0x4de16c
   bool inThumb(Point2I pos);            // 0x4de27c
   void setRange(const char *var, float lo, float mid, float hi);   // 0x4de310 (GUESS 0.3)
   void updateFromVariable();            // 0x4de440 (name from optionsDelegate_p.h, GUESS 0.2)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4de48c
   DECLARE_PERSISTENT(GuiSlider);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4de7b4
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4de8d4
   void inspectRead(Inspect *insp);      // slot 11, 0x4de9c0
   void inspectWrite(Inspect *insp);     // slot 12, 0x4dea20
};

};

#endif //_GUISLIDER_P_H_
