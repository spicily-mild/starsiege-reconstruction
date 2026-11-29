// Reconstruction (partial file, twin integration). Retail 1.000 0x4f4a20-0x4f4cfc (3 functions, 732 B, no _DATA).
// Twin of SimGuiAnimateBMA.cpp (SimGui::AnimateBMA, retail 0x5b27a0-0x5b29ac, file_twins.py similarity 1.000):
// retail 1.000 has a second copy of the class under the RTTI name SimGui::GuiBmaAnimate (vtable of 0x4f4b4c: slot 43).
// Class name AnimateBMA_g is the guess of the neighbouring twin file AnimateBMA_4f49dc.cpp (confidence 0.3), which calls loadBma by that name.
// Layout from retail: hBma +0x2e0, lastFrameTime +0x2e4, frame +0x2e8, bmaTag +0x2ec, timePerFrame +0x2f0,
// sleepBetweenLoop +0x2f4, animating +0x2f8, looping +0x2f9 (same as the Tribes AnimateBMA header). Bodies copied from
// recon/simgui/code/SimGuiAnimateBMA.cpp. Virtual calls (setVisible slot 39) are inherited from the base.
#include <simResource.h>
#include <g_surfac.h>
#include <g_barray.h>
#include <g_bitmap.h>
#include <simGuiSimpleText.h>

class AnimateBMA_g : public SimGui::ActiveCtrl
{
   typedef SimGui::ActiveCtrl Parent;
public:
   char padSimpleText[0x2e0 - 0x1bc];   // SimGui::SimpleText part (RTTI size 736 = 0x2e0); the Tribes ActiveCtrl header ends at 0x1bc
   Resource<GFXBitmapArray> hBma;
   SimTime lastFrameTime;
   int frame;
   int bmaTag;
   float timePerFrame;
   int sleepBetweenLoop;
   bool animating;
   bool looping;

   void doNotLoop();
   void loadBma(int tag);
   void onPreRender();
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
};

void AnimateBMA_g::loadBma(int _bmaTag)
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

void AnimateBMA_g::onPreRender()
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

void AnimateBMA_g::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (!(bool)hBma)
      return;

   if (frame < hBma->getCount())
      sfc->drawBitmap2d(hBma->getBitmap(frame), &offset);
   else
      sfc->drawBitmap2d(hBma->getBitmap(hBma->getCount() - 1), &offset);
}

