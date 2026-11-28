// Reconstruction (partial file p1 of simGuiVehIcon.cpp, retail 1.000 0x502db0-0x50367b: all 14 functions of the GuiVehIcon file (onAdd .. read, drawFrame included); _DATA = "Ghostherc_cybrid.bmp", "Ghostherc_human.bmp", "IDBMP_*" 0x6db643-0x6db673. The static initialiser 0x50367c is not in a part). The constructor is not in this file (0x4d1700, another TU).
// Bounds of the whole 1999 file and the layout evidence: see simGuiVehIcon.cpp and guiVehIcon_p.h. Names are GUESSES (0.2-0.4).
#include <string.h>
#include <stdlib.h>
#include "guiVehIcon_p.h"
#include "simTagDictionary.h"
#include "SaveGame.h"                  // gSaveGame.pilot.race (was the stand-in currentRaceName)

// was `extern const char *currentRaceName;` (stand-in, retail 0x74c198): it is gSaveGame.pilot.race (SaveGame.h)
extern RandomGen iconRandom;   // retail 0x722690, constructed by the static initialiser 0x50367c (not in a part)

namespace SimGui
{

// 0x502db0 (slot 13)
bool GuiVehIcon::onAdd()
{
   if (!Parent::onAdd())
      return false;
   autoRotate = false;
   wantsFirstResponder = false;
   interactive = false;
   onSelectedCursorTag = 0x224d6;
   pad250 = false;
   frames = SimResource::loadByTag(manager, 0x2983a, true);
   for (int i = 0; i < frames->getCount(); i++)
      frames->getBitmap(i)->attribute |= 1;
   if (stricmp(gSaveGame.pilot.race, SimTagDictionary::getString(0x1fe2f)) == 0)
      picture = SimResource::loadByName(manager, "Ghostherc_cybrid.bmp", true);
   else
      picture = SimResource::loadByName(manager, "Ghostherc_human.bmp", true);
   startYaw = iconRandom.getFloat(2.7488937f, 2.7488937f + 0.7853982f);
   return true;
}

// 0x502f2c (slot 30): the picture (or, with a vehicle, the shape view) a pixel smaller than the control, then the frame
void GuiVehIcon::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   extent.y--;
   extent.x -= 2;
   if (vehicle)
      Parent::onRender(sfc, offset, updateRect);
   else if (bool(picture))
      sfc->drawBitmap2d(picture, &offset, &extent);
   extent.y++;
   extent.x += 2;
   if (noFrame == 0)
      drawFrame(sfc, offset);
}

// 0x502ff0 (Responder onMouseEnter): the click sound of an active control (as GuiButton::onMouseEnter)
void GuiVehIcon::onMouseEnter(const Event &event)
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

// 0x503028 (slot 54): a double click sends message 0x232a1 to itself
void GuiVehIcon::onMouseDown(const Event &event)
{
   if (active)
   {
      Parent::onMouseDown(event);
      if (event.mouseDownCount == 2)
         onMessage(this, 0x232a1);
   }
}

// 0x50305c (slot 52)
void GuiVehIcon::onAction()
{
   pressed = true;
   messageSiblings(3);
   Parent::onAction();
}

// 0x50307c (Responder onMessage): message 3 from the siblings releases the icon
DWORD GuiVehIcon::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == 3)
   {
      pressed = false;
      return 0;
   }
   return Parent::onMessage(sender, msg);
}

// 0x503094 (GUESS 0.3): the frame, two corner bitmaps of the array (picked by active / pressed) and the edges between them
void GuiVehIcon::drawFrame(GFXSurface *sfc, Point2I offset)
{
   if (bool(frames))
   {
      GFXBitmap *a = frames->getBitmap(active ? (pressed ? 2 : 1) : 0);
      GFXBitmap *b = frames->getBitmap(active ? (pressed ? 5 : 4) : 3);
      Point2I pt;
      pt = offset;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_X);
      pt.y += (extent.y - b->height) - 1;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_XY);
      pt.x += (extent.x - a->width) - 1;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_XY);
      pt.y = offset.y;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_X);
      int col = active ? (pressed ? 0xec : 0xee) : 0xf2;
      Point2I s;
      s = offset;
      s.x += b->width;
      Point2I e;
      e = offset;
      e.x += (extent.x - a->width) - 2;
      sfc->drawLine2d(&s, &e, col);
      s.y += extent.y - 2;
      e.y = s.y;
      sfc->drawLine2d(&s, &e, col);
      e.x = s.x = offset.x;
      s.y = b->height + offset.y;
      e.y = (offset.y + extent.y - 2) - b->height;
      sfc->drawLine2d(&s, &e, col);
      s.x++;
      e.x++;
      sfc->drawLine2d(&s, &e, col);
      e.x = s.x = offset.x + extent.x - 2;
      sfc->drawLine2d(&s, &e, col);
      s.x--;
      e.x--;
      sfc->drawLine2d(&s, &e, col);
   }
}

// 0x50332c (slot 11)
void GuiVehIcon::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62265, noFrame);
   insp->read(0x62266, NULL, NULL, bitmapTag);
   if (bitmapTag)
      picture = SimResource::loadByTag(manager, bitmapTag, true);
}

// 0x5033c0 (slot 12)
void GuiVehIcon::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62265, noFrame);
   insp->write(0x62266, true, "IDBMP_*", bitmapTag);
}

// 0x503448 (slot 1)
Persistent::Base::Error GuiVehIcon::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(bitmapTag);
   sio.write(noFrame);
   sio.write(dist);
   return Parent::write(sio, version, user);
}

// 0x503544 (GUESS 0.3): the start angle is applied after the vehicle is set
void GuiVehIcon::setVehicle(Vehicle *v)
{
   Parent::setVehicle(v);
   yaw = startYaw;
}

// 0x50355c (GUESS 0.2)
void GuiVehIcon::loadVehicle(int size, const char *data)
{
   Parent::loadVehicle(size, data);
   yaw = startYaw;
}

// 0x503574 (GUESS 0.3)
void GuiVehIcon::showFile(const char *name)
{
   Parent::showFile(name);
   yaw = startYaw;
}

// 0x50358c (slot 0); an old file with dist 0 gets the default 0.5
Persistent::Base::Error GuiVehIcon::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&bitmapTag);
   sio.read(&noFrame);
   sio.read(&dist);
   if (dist == 0.0f)
      dist = 0.5f;
   return Parent::read(sio, version, user);
}

};
