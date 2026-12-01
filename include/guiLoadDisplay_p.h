// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiLoadDisplay, the "loading" strip of the wait room (control tag 0x1fccd,
// found by waitRoomDelegate.cpp; GUESS use: a bar of 6-pixel ticks that crawls while the server ghosts the mission). Private header of
// recon/program/code/simGuiLoadDisplay.cpp. Class name, size, base, vtables: retail RTTI (verified: 756 B = 0x2f4, SimGui::SimpleText@0,
// vtable 0x6d9768 with 66 slots, Responder vtable 0x6d9878 at +0x6c). Every member and function name except the vtable overrides is a
// GUESS (confidence 0.3, from code shapes; no string or script names them).
//
// Layout (constructor 0x4f456c, onAdd 0x4f45c8, setWaiting 0x4f462c, onPreRender 0x4f4684, onRender 0x4f474c):
//   +0x2e0 Resource<GFXBitmap> bar   loaded in onAdd by tag 0x27133 (SimResource::loadByTag); ctor 0
//   +0x2e4 SimTime startTime         manager time (manager+0x80) when the display was added / last re-armed
//   +0x2e8 SimTime blinkTime         manager time of the last blinkOn toggle (toggle every 0.3 s)
//   +0x2ec bool    blinkOn           ctor 1; the text is drawn only while set
//   +0x2f0 float   phase             fractional part of 0.1 * (now - startTime); ctor 0
#ifndef _GUILOADDISPLAY_P_H_
#define _GUILOADDISPLAY_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include <string.h>

namespace SimGui
{

class GuiLoadDisplay : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Resource<GFXBitmap> bar;              // +0x2e0
   SimTime startTime;                    // +0x2e4
   SimTime blinkTime;                    // +0x2e8
   bool blinkOn;                         // +0x2ec
   char pad2ed[3];
   float phase;                          // +0x2f0

   GuiLoadDisplay();                     // 0x4f456c
   virtual ~GuiLoadDisplay();            // slot 7 (0x4cc7fc, another file)
   virtual bool onAdd();                 // slot 13, 0x4f45c8
   void setWaiting(bool waiting);        // 0x4f462c (GUESS name 0.2; used by waitRoomDelegate_p.h)
   virtual void onPreRender();           // slot 43, 0x4f4684
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4f474c
   DECLARE_PERSISTENT(GuiLoadDisplay);
};

}; // namespace SimGui

#endif
