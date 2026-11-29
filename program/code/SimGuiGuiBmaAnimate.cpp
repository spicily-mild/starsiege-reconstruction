// Reconstruction (retail 1.000 0x4f495c-0x4f50a4), Starsiege-only class SimGui::GuiBmaAnimate (name from RTTI, 764 B, 66 vtable slots).
// Whole-file replacement of the three partial parts AnimateBMA_4f49dc.cpp (onAdd), SimGuiGuiBmaAnimate_p1.cpp (loadBma, onPreRender, onRender)
// and GuiBmaAnimate_4f4fa4.cpp (read) (was: placeholder class AnimateBMA_g at global scope, a twin job's guess; workaround W-053).
// Sources (scripts/sources.py SimpleText, AnimateBMA, GuiBmaAnimate, 2026-11-28): a copy of SimGuiAnimateBMA.cpp (Tribes SimGui::AnimateBMA) in the same
// function order, but the base is the real SimGui::SimpleText (Tribes simGuiSimpleText.h, retail size 0x2e0), not ActiveCtrl. Members hBma +0x2e0 ...
// looping +0x2f9 as in the Tribes header; the constructor's extra store at +0x1b0 (0x224d6 = IDCUR_HAND) is ActiveCtrl::onSelectedCursorTag, as in the other SimpleText descendants.
// File name is a GUESS (0.3). inspectRead/inspectWrite pass IDITG_TEXT_TAG (1100020, 0x10c8f4) for the three fields after the tag (retail evidence; Tribes AnimateBMA has IDITG_BMA_*).
//------------------------------------------------------------------------------
// Description 
//    
// $Workfile$
// $Revision$
// $Author  $
// $Modtime $
//
//------------------------------------------------------------------------------

#include <simResource.h>
#include <string.h>
#include <g_surfac.h>
#include <g_barray.h>
#include <g_bitmap.h>

#include <simGuiSimpleText.h>

namespace SimGui
{
class GuiBmaAnimate : public SimpleText
{
private:
   typedef SimpleText Parent;

   Resource<GFXBitmapArray> hBma;
   SimTime lastFrameTime;
   Int32 frame;
   Int32 bmaTag;
   float timePerFrame;
   Int32 sleepBetweenLoop;
   bool animating;
   bool looping;

protected:
   bool onAdd();

public:
   GuiBmaAnimate();

   void doNotLoop();
   void startAnim();

   void loadBma(Int32 tag);
   void onPreRender();
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);

   void inspectRead(Inspect *inspector);
   void inspectWrite(Inspect *inspector);

   DECLARE_PERSISTENT(GuiBmaAnimate);
   Persistent::Base::Error write( StreamIO &sio, int version, int user);
   Persistent::Base::Error read( StreamIO &sio, int version, int user);
};
};

#include "editor.strings.h"
#include "darkstar.strings.h"

namespace SimGui
{
                             
//------------------------------------------------------------------------------
GuiBmaAnimate::GuiBmaAnimate()
{
   lastFrameTime;
   timePerFrame = 0.3f;
   frame = 0;
   bmaTag = 0;
   sleepBetweenLoop = 0;
   looping = true;
   animating = true;
   onSelectedCursorTag = 0x224d6;   // IDCUR_HAND (140502); ActiveCtrl +0x1b0
}

//------------------------------------------------------------------------------
void GuiBmaAnimate::doNotLoop()
{
   looping = false;
   animating = false;   
}  
 
//------------------------------------------------------------------------------
void GuiBmaAnimate::startAnim()
{
   animating = true;   
   frame = 0;
}  
 
//------------------------------------------------------------------------------
bool GuiBmaAnimate::onAdd()
{
   if (!Parent::onAdd()) return (false);

   lastFrameTime = manager->getCurrentTime();
   loadBma(bmaTag);
   if (!looping)
      doNotLoop();

   return (true);
}  

//------------------------------------------------------------------------------
void GuiBmaAnimate::loadBma(Int32 _bmaTag)
{
   bmaTag = _bmaTag;
   hBma = SimResource::loadByTag(manager, bmaTag, true);
   if ((bool)hBma)
   {
      for (int i = 0; i < hBma->numBitmaps; i++)
         hBma->getBitmap(i)->attribute |= BMA_TRANSPARENT;
      extent.set(hBma->getBitmap(0)->width, hBma->getBitmap(0)->height);
   }
}

//------------------------------------------------------------------------------
void GuiBmaAnimate::onPreRender()
{
   if (!isVisible() || !(bool)hBma || (!looping && !animating))
      return;

   SimTime deltaTime = manager->getCurrentTime();
   deltaTime -= lastFrameTime;
   if (deltaTime > timePerFrame)
   {
      frame++;
      
      if (frame >= hBma->getCount() + sleepBetweenLoop)
      {
         frame = 0;
         if (!looping)
         {
            animating = false;
            setVisible(false);
         }
      }

      lastFrameTime = manager->getCurrentTime();
      setUpdate();
   }
}  

//------------------------------------------------------------------------------
void GuiBmaAnimate::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (!(bool)hBma)
      return;

   if (frame < hBma->getCount())
      sfc->drawBitmap2d(hBma->getBitmap(frame), &offset);
   else
      sfc->drawBitmap2d(hBma->getBitmap(hBma->getCount() - 1), &offset);
}

//------------------------------------------------------------------------------
void GuiBmaAnimate::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);

   insp->read(IDITG_PBA_TAG, NULL, NULL   , (Int32)bmaTag);
   insp->read(IDITG_TEXT_TAG        , timePerFrame);
   insp->read(IDITG_TEXT_TAG    , sleepBetweenLoop);
   insp->read(IDITG_TEXT_TAG   , looping);

   loadBma(bmaTag);  
}   

//------------------------------------------------------------------------------
void GuiBmaAnimate::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);

   insp->write(IDITG_PBA_TAG, true, "IDPBA*" , (Int32)bmaTag);
   insp->write(IDITG_TEXT_TAG			   , timePerFrame);
   insp->write(IDITG_TEXT_TAG	   , sleepBetweenLoop);
   insp->write(IDITG_TEXT_TAG     , looping);
} 

//------------------------------------------------------------------------------
Persistent::Base::Error GuiBmaAnimate::write( StreamIO &sio, int version, int user )
{
   Int32 dummy = 0;

   // retail 0x4f4e70 writes the eight spare dwords first, then the fields in reverse of the Tribes order
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);
   sio.write(dummy);

   dummy = !looping;
   sio.write(dummy);
   sio.write(sleepBetweenLoop);
   sio.write(timePerFrame);
   sio.write(bmaTag);

   return Parent::write(sio, version, user);
}

//------------------------------------------------------------------------------
Persistent::Base::Error GuiBmaAnimate::read( StreamIO &sio, int version, int user)
{
   Int32 dummy;

   // retail 0x4f4fa4: nine dwords (eight spare, then the looping flag), then the fields in reverse of the Tribes order
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   looping = !dummy;
   sio.read(&sleepBetweenLoop);
   sio.read(&timePerFrame);
   sio.read(&bmaTag);

   return Parent::read(sio, version, user);
}

};
