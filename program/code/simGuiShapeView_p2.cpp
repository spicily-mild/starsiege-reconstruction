// Reconstruction (partial file p2 of simGuiShapeView.cpp, retail 1.000 0x4eb7b0-0x4ebd6b: setVisible, onPreRender, setMarker; _DATA = the literal "GuiShapeView::shape" 0x6d8a7c-0x6d8a8f). The constructor 0x4eac30 (it emits the vtables, C30)
// is not in any part. Bounds of the whole 1999 file and the layout evidence: see simGuiShapeView.cpp and guiShapeView_p.h. Names are GUESSES (0.3-0.4).
#include <string.h>
#include <math.h>
#include <dinput.h>
#include "simTagDictionary.h"
#include "guiShapeView_p.h"
static inline bool nearEq(float a, float b) { float d = a - b; return d * d < 1.0e-12f; }   // 1e-12 constant at 0x4ebd68; the nearZero/nearEq helper of the 1999 sources (simCameraFly.cpp)
static inline int differs3(const Point3F &a, const Point3F &b) { return !(nearEq(a.x, b.x) && nearEq(a.y, b.y) && nearEq(a.z, b.z)); }   // GUESS (0.2): an inline Point3F compare

namespace SimGui
{

// 0x4eb7b0 (slot 39)
void GuiShapeView::setVisible(bool v)
{
   Parent::setVisible(v);
   if (isVisible())
      onPreRender();
}

// 0x4eb7e0 (slot 43; GUESS 0.4): steps the marker animation, picks up the shape named by $GuiShapeView::shape, sets the camera up for the
// control's size and advances the auto rotation. The viewport set-up is the one of Tribes FearGui::SkinView::setupViewport.
void GuiShapeView::onPreRender()
{
   if (flags.test(Visible))
   {
      if (hasMarker)
      {
         float dt = manager->getCurrentTime();
         dt -= markerTime;
         markerTicks++;
         if (markerTicks >= markerTicksMax && dt >= markerPeriod)
         {
            markerFrame = (markerFrame + 1) % 5;
            markerTicks = 0;
            markerTime = manager->getCurrentTime();
            setUpdate();
         }
      }
      const char *var = Console->getVariable("GuiShapeView::shape");
      if (*var)
      {
         if (stricmp(shapeName, var))
            loadShape(var);
         setUpdate();
      }
      if (instance)
      {
         float width = nearPlane * tan(fov);
         float height = float(extent.y) / float(extent.x) * width;
         RectF wvp;
         wvp.upperL.set(-width, height);
         wvp.lowerR.set(width, -height);
         camera->setWorldViewport(wvp);
         camera->setNearDist(nearPlane);
         camera->setFarDist(farPlane);
         camera->setScreenViewport(RectI(0, 0, extent.x, extent.y));
         camera->lock();
         int iMin = extent.x < extent.y ? extent.x : extent.y;
         camDist = camera->projectionDistance(iMin, instance->getShape().fRadius) + instance->getShape().fRadius * 2.0f;
         camera->unlock();
         float dt = manager->getCurrentTime();
         dt -= lastTime;
         if (root->getFirstResponder() == this && interactive)
            setUpdate();
         if (autoRotate)
         {
            if (autoRun)
            {
               yaw -= dt / rotatePeriod;
               lastTime = manager->getCurrentTime();
               setUpdate();
            }
            else if (autoWait && dt > rotateDelay)
            {
               autoRun = true;
               lastTime = manager->getCurrentTime();
               autoWait = false;
               setUpdate();
            }
         }
      }
   }
}

// 0x4ebc54 (GUESS 0.2): marks the position of a weapon mount; 0 = none
void GuiShapeView::setMarker(Point3F *pos)
{
   hasMarker = pos != 0;
   if (pos)
   {
      if (differs3(markerPos, *pos))
      {
         markerPos = *pos;
         markerFrame = 0;
         markerTime = manager->getCurrentTime();
         markerTicks = 0;
      }
   }
   setUpdate();
}

};
