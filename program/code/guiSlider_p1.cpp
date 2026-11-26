// Reconstruction (retail 1.000), Starsiege-only: part p1 of guiSlider.cpp, retail 0x4dd854-0x4de48b (GuiSlider::onAdd .. updateFromVariable, 25 functions
// without the constructor 0x4dd7c4 (it emits the vtable and the Responder thunks, C30) and without onRender 0x4de48c). The data are the literals
// 0x6d6ced-0x6d6dab of applyValue (the "setGamma(...)" command, "simCanvas", "flushTextureCache();" and the four $pref:: names).
// Bounds of the whole 1999 file and the layout evidence: see guiSlider.cpp and guiSlider_p.h. Names are GUESSES (0.3-0.4).
#include <string.h>
#include "simCanvas.h"
#include "gOGLSfc.h"
#include "soundFX.h"
#include "simGame.h"
#include "redbook.h"
#include "guiSlider_p.h"

namespace Sfx { float convertFromLinear(float vol); }              // 0x5afa68 (soundFX.cpp)

// unswapped helpers called by address (any name works): 0x55aa48 returns the Redbook object (the client manager's object 0x2f, tribes
// SimObjects/Inc/redbook.h; its setVolume 0x5a5168 is in the swapped redbook.cpp) and 0x55ad1c pushes a changed 2D volume to the shell music
Redbook *getRedbookObj();                                           // 0x55aa48
void updateShellMusicVolume(float vol);                             // 0x55ad1c

namespace SimGui
{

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

};
