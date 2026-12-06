// Reconstruction (partial file p3 of simGuiShapeView.cpp, retail 1.000 0x4ed094-0x4ed8c3: drawBox, the mouse and key handlers, setAngles, inspectRead/Write, write, read (and the file-level PointArray); no literals). The constructor 0x4eac30 (it emits the vtables, C30)
// is not in any part. Bounds of the whole 1999 file and the layout evidence: see simGuiShapeView.cpp and guiShapeView_p.h. Names are GUESSES (0.3-0.4).
#include <string.h>
#include <math.h>
#include <dinput.h>
#include "simTagDictionary.h"
#include "guiShapeView_p.h"

namespace SimGui
{

// file-level point array of the box drawing (retail 0x720d08; its constructor / destructor stubs are 0x4ed8c4 / 0x4ed8d0)
TS::PointArray boxPoints;   // retail 0x720d08; not static since the 188th: onRender 0x4ebd6c (simGuiShapeView_w14_p1.cpp) uses it too

// 0x4ed094 (GUESS 0.3): draws the 12 edges of a box with the given colour
void GuiShapeView::drawBox(Box3F *box, int color)
{
   Point3F p[8];
   p[0].set(box->fMin.x, box->fMin.y, box->fMin.z);
   p[1].set(box->fMin.x, box->fMax.y, box->fMin.z);
   p[2].set(box->fMin.x, box->fMax.y, box->fMax.z);
   p[3].set(box->fMin.x, box->fMin.y, box->fMax.z);
   p[4].set(box->fMax.x, box->fMin.y, box->fMin.z);
   p[5].set(box->fMax.x, box->fMax.y, box->fMin.z);
   p[6].set(box->fMax.x, box->fMax.y, box->fMax.z);
   p[7].set(box->fMax.x, box->fMin.y, box->fMax.z);
   int i = boxPoints.addPoints(8, p);
   boxPoints.drawLine(i, i + 1, color);
   boxPoints.drawLine(i + 1, i + 2, color);
   boxPoints.drawLine(i + 2, i + 3, color);
   boxPoints.drawLine(i + 3, i, color);
   boxPoints.drawLine(i + 4, i + 5, color);
   boxPoints.drawLine(i + 5, i + 6, color);
   boxPoints.drawLine(i + 6, i + 7, color);
   boxPoints.drawLine(i + 7, i + 4, color);
   boxPoints.drawLine(i, i + 4, color);
   boxPoints.drawLine(i + 1, i + 5, color);
   boxPoints.drawLine(i + 2, i + 6, color);
   boxPoints.drawLine(i + 3, i + 7, color);
}

// 0x4ed344 (slot 54)
void GuiShapeView::onMouseDown(const Event &event)
{
   if (interactive)
   {
      lastPt.x = event.ptMouse.x;
      lastPt.y = event.ptMouse.y;
      savePitch = pitch;
      saveYaw = yaw;
      autoRun = false;
      autoWait = false;
   }
   Parent::onMouseDown(event);
}

// 0x4ed38c (slot 55)
void GuiShapeView::onMouseUp(const Event &event)
{
   if (interactive)
   {
      autoWait = true;
      lastTime = manager->getCurrentTime();
   }
   Parent::onMouseUp(event);
}

// 0x4ed3b4 (slot 56)
void GuiShapeView::onMouseDragged(const Event &event)
{
   if (interactive)
   {
      Point2F n;
      Point2F d;
      d.x = float(event.ptMouse.x - lastPt.x);
      d.y = float(event.ptMouse.y - lastPt.y);
      n.x = d.x;
      n.y = d.y;
      n.x = n.x / extent.x;
      n.y = n.y / extent.y;
      n.x *= 6.2831853f;
      n.y *= 6.2831853f;
      setAngles(saveYaw + n.x, savePitch + n.y);
   }
   Parent::onMouseDragged(event);
}

// 0x4ed474 (slot 62; twin recon/twins/int/code/GuiShapeView_g_4ed474.cpp, same shape as Tribes ArrayCtrl::onKeyRepeat)
void GuiShapeView::onKeyRepeat(const Event &event)
{
   if (root->getFirstResponder() == this)
      onKeyDown(event);
}

// 0x4ed494 (slot 59)
void GuiShapeView::onKeyDown(const Event &event)
{
   if (wantsFirstResponder)
   {
      switch (event.diKeyCode)
      {
         case DIK_RIGHT:
            setAngles(yaw + 0.1f, pitch);
            return;
         case DIK_LEFT:
            setAngles(yaw - 0.1f, pitch);
            return;
         case DIK_DOWN:
            setAngles(yaw, pitch + 0.1f);
            return;
         case DIK_UP:
            setAngles(yaw, pitch + -0.1f);
            return;
      }
   }
   Parent::onKeyDown(event);
}

// 0x4ed540
void GuiShapeView::setAngles(float y, float p)
{
   while (y > 6.283185307179586)
      y -= 6.2831853f;
   while (y < 0.0f)
      y += 6.2831853f;
   if (p > maxPitch)
      p = maxPitch;
   if (p < minPitch)
      p = minPitch;
   yaw = y;
   pitch = p;
   setUpdate();
}

// 0x4ed5d8 (slot 11)
void GuiShapeView::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8f2, shapeName);
   insp->read(0x10c8f2, dist);
   insp->read(0x10c8f2, autoRotate);
   insp->read(0x10c8f2, yaw);
   insp->read(0x10c8f2, pitch);
   loadShape(shapeName);
}

// 0x4ed67c (slot 12)
void GuiShapeView::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8f2, shapeName);
   insp->write(0x10c8f2, dist);
   insp->write(0x10c8f2, autoRotate);
   insp->write(0x10c8f2, yaw);
   insp->write(0x10c8f2, pitch);
}

// 0x4ed76c (slot 1)
Persistent::Base::Error GuiShapeView::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(0x51, shapeName);
   sio.write(autoRotate);
   return Parent::write(sio, version, user);
}

// 0x4ed814 (slot 0)
Persistent::Base::Error GuiShapeView::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(0x51, shapeName);
   sio.read(&autoRotate);
   return Parent::read(sio, version, user);
}

};
