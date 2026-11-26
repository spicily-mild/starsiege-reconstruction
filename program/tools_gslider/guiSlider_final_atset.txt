// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSlider, the options-screen slider (retail 0x4dd7c4-0x4deb1b plus the Responder
// thunks 0x4deaa0-0x4deaf8). Layout and names: guiSlider_p.h (all names GUESSES, confidence 0.3-0.4; the Tribes SimGui::Slider was the relative
// read first: sources.py GuiSlider, Slider).
// Bounds (evidence): the file starts at the GuiSlider constructor 0x4dd7c4 (the only user of vtable 0x6d6db8); the eight-byte Responder thunks
// 0x4dd6bc-0x4dd7bc before it end the previous GUI file (simGuiCombo.cpp). It ends with the twelve 8-byte Responder thunks 0x4deaa0-0x4deaf8
// (the GUI file-end marker). 0x4deb00 (28 B, a SimGui::GuiScrollCtrl constructor: vtable user 0x6d6f14) is another file's first function.
// Data: the literals 0x6d6ced-0x6d6da7 ("setGamma(...)", "simCanvas", "flushTextureCache();", the four $pref:: names), then the vtable 0x6d6db8.
// The slot 7 destructor (0x4cde30) and slot 5 (getClass 0x4c59ac) are out of line elsewhere: only declared here.
// 0x4ddc88 (onKeyRepeat) and 0x4dde90 (onMouseRepeat) are already in the relink as twin files (Slider_g_4ddc88.cpp, Slider_g_4dde90.cpp).
#include <string.h>
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiSlider_p.h"
#include "simCanvas.h"
#include "gOGLSfc.h"
#include "soundFX.h"
#include "simGame.h"
#include "redbook.h"

namespace Sfx { float convertFromLinear(float vol); }              // 0x5afa68 (soundFX.cpp)

// unswapped helpers called by address (any name works): 0x55aa48 returns the Redbook object (the client manager's object 0x2f, tribes
// SimObjects/Inc/redbook.h; its setVolume 0x5a5168 is in the swapped redbook.cpp) and 0x55ad1c pushes a changed 2D volume to the shell music
Redbook *getRedbookObj();                                           // 0x55aa48
void updateShellMusicVolume(float vol);                             // 0x55ad1c

namespace SimGui
{

// 0x4dd7c4
GuiSlider::GuiSlider()
{
   active = true;
   minVal = 0.0f;
   midVal = 0.5f;
   maxVal = 1.0f;
   lineVal = 0.05f;
   pageVal = 0.1f;
   pos = 0.0f;
   dragging = false;
   pageLeft = true;
   onSelectedCursorTag = 0x224d6;
   tickColor = 0xee;
   varKind = 0;
}

// 0x4dd854 (slot 13)
bool GuiSlider::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps(0x2981f);
   return true;
}

// 0x4dd878 (GUESS 0.3): applies the new value to the game according to the variable the slider is bound to
void GuiSlider::applyValue()
{
   switch (varKind)
   {
      case 0:
         break;
      case 1:
      {
         Console->evaluate("setGamma(simCanvas, $pref::Display::gammaValue);", true, 0, 0);
         if (!dragging)
         {
            // the cast targets retail's type descriptors 0x47a948 (SimCanvas, a GWCanvas and SimObject) and 0x4bb968 (OpenGL::Surface): the
            // gamma ramp of the OpenGL surface lives in textures, which the flushTextureCache() command rebuilds
            SimObject *obj = manager->findObject("simCanvas");
            SimCanvas *simCanvas = obj ? dynamic_cast<SimCanvas *>(obj) : 0;
            if (simCanvas && dynamic_cast<OpenGL::Surface *>(simCanvas->getSurface()))
               Console->evaluate("flushTextureCache();", true, 0, 0);
         }
         if (root)
            root->getContentControl()->setUpdate();
         break;
      }
      case 2:
      {
         Redbook *rb = getRedbookObj();
         if (rb)
            rb->setVolume(1.0f - Console->getFloatVariable("$pref::CDAudioVolume", 0.5f));
         break;
      }
      case 3:
      {
         Sfx::Manager::sm_2dVolumeAtten = getValue();
         if (Sfx::Manager::sm_2dVolumeAtten < 0.0f)
            Sfx::Manager::sm_2dVolumeAtten = 0.0f;
         if (Sfx::Manager::sm_2dVolumeAtten > 1.0f)
            Sfx::Manager::sm_2dVolumeAtten = 1.0f;
         updateShellMusicVolume(Sfx::convertFromLinear(Sfx::Manager::sm_2dVolumeAtten));
         break;
      }
      case 4:
      {
         Sfx::Manager::sm_3dVolumeAtten = getValue();
         if (Sfx::Manager::sm_3dVolumeAtten < 0.0f)
            Sfx::Manager::sm_3dVolumeAtten = 0.0f;
         if (Sfx::Manager::sm_3dVolumeAtten > 1.0f)
            Sfx::Manager::sm_3dVolumeAtten = 1.0f;
         break;
      }
   }
}

// 0x4dda4c (slot 44)
void GuiSlider::onWake()
{
   setRange(consoleVariable, minVal, midVal, maxVal);
}

// 0x4dda6c (GUESS 0.4): the 13 bitmaps of the slider; bit 1 of every attribute word is set (as GuiComboPopUp::onAdd does for its frame)
void GuiSlider::loadBitmaps(Int32 tag)
{
   bma = SimResource::loadByTag(manager, tag, true);
   for (int i = 0; i < 13; i++)
      bma->getBitmap(i)->attribute |= 1;
}

// 0x4ddaf4 (GUESS 0.4): the value -> thumb position (min..mid is 0..0.5, mid..max is 0.5..1)
void GuiSlider::setCurVal(float v)
{
   if (v < minVal)
      v = minVal;
   if (v > maxVal)
      v = maxVal;
   if (v > midVal)
   {
      float range = maxVal - midVal;
      if (range == 0.0f)
         pos = 1.0f;
      else
         pos = (v - midVal) / range * 0.5f + 0.5f;
   }
   else
   {
      float range = midVal - minVal;
      if (range == 0.0f)
         pos = 0.0f;
      else
         pos = (v - minVal) / range * 0.5f;
   }
   setVariable(v);
}

// 0x4ddbd8 (GUESS 0.2)
void GuiSlider::setVariable(float v)
{
   setFloatVariable(v);
}

// 0x4ddbe8 (GUESS 0.3): the thumb position -> value
float GuiSlider::getValue()
{
   if (pos > 0.5f)
   {
      float range = maxVal - midVal;
      return (pos - 0.5f) * 2.0f * range + midVal;
   }
   else
   {
      float range = midVal - minVal;
      return pos * 2.0f * range + minVal;
   }
}

// 0x4ddc60 (slot 59)
void GuiSlider::onKeyDown(const Event &event)
{
   setUpdate();
   if (onKeyLine(event))
      return;
   Parent::onKeyDown(event);
}

// 0x4ddc88 (slot 62; before this file took it over a twin file, Slider_g_4ddc88.cpp, held it)
void GuiSlider::onKeyRepeat(const Event &event)
{
   setUpdate();
   if (onKeyLine(event))
      return;
   Responder::onKeyRepeat(event);
}

// 0x4ddcb0 (GUESS 0.4; Tribes Slider::onKeyLine)
bool GuiSlider::onKeyLine(const Event &event)
{
   if (active)
   {
      switch (event.diKeyCode)
      {
         case DIK_RIGHT:
         {
            float p = pos + lineVal;
            if (p < 0.0f)
               p = 0.0f;
            if (p > 1.0f)
               p = 1.0f;
            pos = p;
            setVariable(getValue());
            applyValue();
            setUpdate();
            return true;
         }
         case DIK_LEFT:
         {
            float p = pos - lineVal;
            if (p < 0.0f)
               p = 0.0f;
            if (p > 1.0f)
               p = 1.0f;
            pos = p;
            setVariable(getValue());
            applyValue();
            setUpdate();
            return true;
         }
      }
   }
   return false;
}

// 0x4dddb4 (slot 54)
void GuiSlider::onMouseDown(const Event &event)
{
   if (active)
   {
      Point2I localPt = globalToLocalCoord(event.ptMouse);
      dragging = inThumb(localPt);
      if (!dragging)
      {
         pageLeft = (localPt.x < getThumbPos());
         onMousePage(event);
      }
   }
   setUpdate();
   Parent::onMouseDown(event);
}

// 0x4dde30 (slot 63; the Responder onMouseEnter): a click sound when the slider is active
void GuiSlider::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x4dde68 (slot 55)
void GuiSlider::onMouseUp(const Event &event)
{
   dragging = false;
   applyValue();
   setUpdate();
   Parent::onMouseUp(event);
}

// 0x4dde90 (slot 64; before this file took it over a twin file, Slider_g_4dde90.cpp, held it)
void GuiSlider::onMouseRepeat(const Event &event)
{
   onMousePage(event);
   setUpdate();
   Responder::onMouseRepeat(event);
}

// 0x4ddeb4 (GUESS 0.4; Tribes Slider::onMousePage)
void GuiSlider::onMousePage(const Event &event)
{
   if (dragging)
      return;
   setUpdate();
   Point2I localPt = globalToLocalCoord(event.ptMouse);
   int thumbLeftSide = getThumbPos();
   int thumbRightSide = thumbLeftSide + bma->getBitmap(11)->width;
   if (localPt.x < thumbLeftSide && pageLeft)
   {
      float p = pos - pageVal;
      if (p < 0.0f)
         p = 0.0f;
      if (p > 1.0f)
         p = 1.0f;
      pos = p;
      setVariable(getValue());
   }
   else if (localPt.x > thumbRightSide && !pageLeft)
   {
      float p = pos + pageVal;
      if (p < 0.0f)
         p = 0.0f;
      if (p > 1.0f)
         p = 1.0f;
      pos = p;
      setVariable(getValue());
   }
}

// 0x4de00c (slot 56)
void GuiSlider::onMouseDragged(const Event &event)
{
   if (!dragging)
      return;
   if (root->getMouseLockedControl() == this)
   {
      Point2I localPt = globalToLocalCoord(event.ptMouse);
      setThumbPos(localPt.x);
   }
   float p = pos;
   if (p < 0.0f)
      p = 0.0f;
   if (p > 1.0f)
      p = 1.0f;
   pos = p;
   setVariable(getValue());
   applyValue();
   setUpdate();
   Parent::onMouseDragged(event);
}

// 0x4de0c4 (GUESS 0.4): the left edge of the thumb in local pixels
Int32 GuiSlider::getThumbPos()
{
   GFXBitmap *cap = bma->getBitmap(1);
   GFXBitmap *thumb = bma->getBitmap(11);
   float trackLen = (float)(extent.x - 2 * cap->width - thumb->width);
   return (Int32)(pos * trackLen) + cap->width;
}

// 0x4de16c (GUESS 0.4)
void GuiSlider::setThumbPos(Int32 x)
{
   GFXBitmap *cap = bma->getBitmap(1);
   GFXBitmap *thumb = bma->getBitmap(11);
   float trackLen = (float)(extent.x - 2 * cap->width - thumb->width);
   float raw = (float)(x - cap->width - (thumb->width >> 1)) / trackLen;
   float p = raw;
   if (p < 0.0f)
      p = 0.0f;
   if (p > 1.0f)
      p = 1.0f;
   pos = p;
   setVariable(getValue());
}

// 0x4de27c (GUESS 0.4)
bool GuiSlider::inThumb(Point2I pt)
{
   GFXBitmap *thumb = bma->getBitmap(11);
   RectI thumbRect;
   thumbRect.upperL.set(getThumbPos(), 0);
   thumbRect.lowerR.set(thumbRect.upperL.x + thumb->width, thumb->height);
   if ((pt.x >= thumbRect.upperL.x) && (pt.x <= thumbRect.lowerR.x)
         && (pt.y >= thumbRect.upperL.y) && (pt.y <= thumbRect.lowerR.y))
      return true;
   else
      return false;
}

// 0x4de310 (GUESS 0.3): the value range and the console variable the slider is bound to (the stack arguments are pushed left to right: min, mid, max)
void GuiSlider::setRange(const char *var, float lo, float mid, float hi)
{
   minVal = lo;
   midVal = mid;
   maxVal = hi;
   if (minVal > maxVal)
      minVal = maxVal;
   if (midVal > maxVal)
      midVal = maxVal;
   if (midVal < minVal)
      midVal = minVal;
   if (var && *var)
   {
      setConsoleVariable(var);
      setCurVal(Console->getFloatVariable(var, 1.0f));
   }
   if (!stricmp(consoleVariable, "$pref::Display::gammaValue"))
      varKind = 1;
   else if (!stricmp(consoleVariable, "$pref::CDAudioVolume"))
      varKind = 2;
   else if (!stricmp(consoleVariable, "$pref::2DAudioVolume"))
      varKind = 3;
   else if (!stricmp(consoleVariable, "$pref::3DAudioVolume"))
      varKind = 4;
}

// 0x4de440 (GUESS 0.2; the name is used by optionsDelegate_p.h)
void GuiSlider::updateFromVariable()
{
   if (consoleVariable[0])
   {
      setConsoleVariable(consoleVariable);
      setCurVal(Console->getFloatVariable(consoleVariable, 1.0f));
      applyValue();
      setUpdate();
   }
}

// 0x4de48c (slot 30)
void GuiSlider::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   bool focus = (static_cast<Responder *>(this) == root->getFirstResponder());
   GFXBitmapArray *ba1 = &*bma;
   GFXBitmap *left = ba1->getBitmap(active ? (focus ? (stateDepressed ? 3 : 2) : 1) : 0);
   GFXBitmapArray *ba2 = &*bma;
   GFXBitmap *right = ba2->getBitmap(active ? (focus ? (stateDepressed ? 7 : 6) : 5) : 4);
   Point2I at = offset;
   at.x += left->width - 1;
   Point2I stretch(extent.x - (left->width + right->width) + 2, left->height);
   GFXBitmapArray *ba3 = &*bma;
   sfc->drawBitmap2d(ba3->getBitmap(active ? (focus ? 10 : 9) : 8), &at, &stretch, GFX_FLIP_NONE);
   at = offset;
   sfc->drawBitmap2d(left, &at, GFX_FLIP_NONE);
   at.x += extent.x - left->width;
   sfc->drawBitmap2d(right, &at, GFX_FLIP_NONE);

   int h2 = left->height - 2;
   Point2I a(extent.x >> 1, (h2 >> 1) + 1);
   Point2I b(a.x, h2 + 1);
   a += offset;
   b += offset;
   sfc->drawLine2d(&a, &b, tickColor);
   a.x -= extent.x >> 2;
   b.x = a.x;
   a.y += (h2 >> 2) + 2;
   sfc->drawLine2d(&a, &b, tickColor);
   a.x += extent.x >> 1;
   b.x = a.x;
   sfc->drawLine2d(&a, &b, tickColor);

   at.set(getThumbPos() + offset.x, offset.y + 1);
   GFXBitmapArray *ba4 = &*bma;
   sfc->drawBitmap2d(ba4->getBitmap(dragging ? 12 : 11), &at, GFX_FLIP_NONE);
}

// 0x4de7b4 (slot 1)
Persistent::Base::Error GuiSlider::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(minVal);
   sio.write(midVal);
   sio.write(maxVal);
   return Parent::write(sio, version, user);
}

// 0x4de8d4 (slot 0)
Persistent::Base::Error GuiSlider::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&minVal);
   sio.read(&midVal);
   sio.read(&maxVal);
   return Parent::read(sio, version, user);
}

// 0x4de9c0 (slot 11)
void GuiSlider::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62251, minVal);
   insp->read(0x62251, midVal);
   insp->read(0x62251, maxVal);
}

// 0x4dea20 (slot 12)
void GuiSlider::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62251, minVal);
   insp->write(0x62251, midVal);
   insp->write(0x62251, maxVal);
}

};
