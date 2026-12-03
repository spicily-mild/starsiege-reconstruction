// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiHeadAnimate (work draft of the whole file; the swapped parts simGuiHeadAnimate_p1.cpp.. are cut from it).
// Layout and names: guiHeadAnimate_p.h (all names GUESSES 0.2-0.4).
// Bounds of the 1999 file (evidence, run headanimate 2026-11-27): it starts at 0x501e34, the constructor (the only user of vtable 0x6db4e8): 0x501cf0-0x501d30 are the
// nine 8-byte Responder thunks and 0x501d38-0x501e33 the 252-byte block that end the previous file (GuiScanxEntry, swapped parts simGuiScanxEntry_p3 / twin 0x501ca0).
// The file ends with the static initialiser 0x502c54 (RandomGen at 0x722294, seed 0x8377), then the eleven 8-byte Responder thunks 0x502c64-0x502cb4 (the vtable
// 0x6db5f0 at +0x6c). 0x502cbc-0x502daf is the Axis/Timer helper set (Timer getElapsed/reset copies, "MORE STARTS 502cd0 502cdc 502cec 502d94") that starts the NEXT file
// (GuiVehIcon, simGuiVehIcon.cpp, whose first function is 0x502db0); it is not written here. Data: "Ghostpilot_cybrid.bmp", "Ghostpilot_human.bmp", "IDSMK_*", "IDBMP_*"
// from 0x6db49f, then the type descriptors and the two vtables (0x6db4e8, 0x6db5f0).
#include <string.h>
#include <stdlib.h>
#include "guiHeadAnimate_p.h"
#include "simGame.h"
#include "simWorld.h"
#include "simTagDictionary.h"

extern const char *currentRaceName;      // retail 0x74c198 (SaveGame.h)

Random headRandom(0x8377);               // retail 0x722294, constructed by the static initialiser 0x502c54


namespace SimGui
{

// 0x501e34
GuiHeadAnimate::GuiHeadAnimate()
{
   picture = NULL;
   bitmapTag = 0;
   nextClip = -1;
   pauseTime = 0.0f;
   pauseStart = 0.0f;
   palStart = 1;
   palColors = 0x50;
   clipEnd = 0;
   noFrame = 0;
   pressed = false;
   forceEnd = false;
}

// 0x501edc
void GuiHeadAnimate::open(int tag)
{
   nextClip = -1;
   Parent::open(tag);
   paused = true;
   if (smk != NULL)
   {
      if (smk->Frames < 0x86)
         close();
      else
      {
         forceEnd = false;
         nextClip = 0;
         clipEnd = 1;
         pauseStart = manager->getCurrentTime();
         pauseTime = 0.0f;
      }
   }
   else
      still = SimResource::loadByTag(manager, tag, true);
}

// 0x501f78
void GuiHeadAnimate::open(const char *name)
{
   nextClip = -1;
   if (name == NULL)
   {
      close();
      still = NULL;
   }
   else
   {
      Parent::open(name);
      paused = true;
      if (smk != NULL)
      {
         if (smk->Frames < 0x86)
            close();
         else
         {
            forceEnd = false;
            nextClip = 0;
            clipEnd = 1;
            pauseStart = manager->getCurrentTime();
            pauseTime = 0.0f;
         }
      }
      else
         still = SimResource::loadByName(manager, name, true);
   }
}

// 0x502040 (slot 13)
bool GuiHeadAnimate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   frames = SimResource::loadByTag(manager, 0x2983a, true);
   for (int i = 0; i < frames->getCount(); i++)
      frames->getBitmap(i)->attribute |= 1;
   onSelectedCursorTag = 0x224d6;
   if (stricmp(currentRaceName, SimTagDictionary::getString(0x1fe2f)) == 0)
      picture = SimResource::loadByName(manager, "Ghostpilot_cybrid.bmp", true);
   else
      picture = SimResource::loadByName(manager, "Ghostpilot_human.bmp", true);
   return true;
}

// 0x50215c (slot 54): a double click sends message 0x2329b to itself
void GuiHeadAnimate::onMouseDown(const Event &event)
{
   if (active)
   {
      Parent::onMouseDown(event);
      if (event.mouseDownCount == 2)
         onMessage(this, 0x2329b);
   }
}

// 0x502190 (slot 52)
void GuiHeadAnimate::onAction()
{
   pressed = true;
   messageSiblings(3);
   Parent::onAction();
}

// 0x5021b0 (Responder onMessage): message 3 from the siblings releases the portrait
DWORD GuiHeadAnimate::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == 3)
   {
      pressed = false;
      return 0;
   }
   return Parent::onMessage(sender, msg);
}

// 0x5021c8 (GUESS 0.3): the palette part of SmackerCtrl::update, without the redraw
void GuiHeadAnimate::loadPalette()
{
   if (smk)
   {
      Resource<GFXPalette> pal = SimGame::get()->getWorld()->getPalette();
      if ((bool)pal)
      {
         char *src = (char *)&smk->Palette[0];
         PALETTEENTRY *dst = &pal->palette[0].color[palStart];
         for (int i = 0; i < palColors; i++, dst++)
         {
            dst->peRed = *src++;
            dst->peGreen = *src++;
            dst->peBlue = *src++;
         }
         SimGame::get()->getWorld()->setPalette(pal, -1);
      }
   }
}

// 0x502284 (slot 39)
void GuiHeadAnimate::setVisible(bool visible)
{
   if (visible)
   {
      nextClip = 0;
      clipEnd = 1;
      pauseStart = manager->getCurrentTime();
      pauseTime = 0.0f;
      loadPalette();
   }
   Parent::setVisible(visible);
}

// 0x5022d0 (slot 43): the clips of the video: frames 0-1, 2-0x34, 0x35-100, 0x65-0x84 and the end 0x86 (GUESS 0.3)
void GuiHeadAnimate::onPreRender()
{
   if (isVisible() != 0)   // plain isVisible() compiles to a second setne/test pair (variant run headanimate)
   {
      if (forceEnd && smk && smk->FrameNum != 0x85)
      {
         paused = false;
         SmackGoto(smk, 0x86);
         clipEnd = 0x85;
      }
      else
      {
         if (smk && nextClip >= 0 && manager->getCurrentTime() - pauseStart >= pauseTime)
         {
            paused = false;
            switch (nextClip)
            {
               case 0: SmackGoto(smk, 1); clipEnd = 1; break;
               case 1: SmackGoto(smk, 2); clipEnd = 0x34; break;
               case 2: SmackGoto(smk, 0x35); clipEnd = 100; break;
               case 3: SmackGoto(smk, 0x65); clipEnd = 0x84; break;
            }
            nextClip = -1;
         }
      }
      if (smk)
         Parent::onPreRender();
   }
}

// 0x502418 (slot 30): at the end of a clip the video pauses for 1.5 .. 6 s and a random clip is chosen
void GuiHeadAnimate::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Parent::onRender(sfc, offset, updateRect);
   if (smk != NULL)
   {
      if (!forceEnd && !paused && clipEnd <= smk->FrameNum)
      {
         paused = true;
         pauseStart = manager->getCurrentTime();
         pauseTime = headRandom.getFloat(1.5f, 6.0f);
         unsigned n = 4;
         // m_muludiv(getInt(), n, MAX_UINT) written out: Random::getInt(max) as a member inline gives max in edi / r in a slot (blocker 0x502418)
         nextClip = m_muludiv(headRandom.getInt(), n, 0xffffffff);
         if (nextClip > 3)
            nextClip = 0;
      }
   }
   else if (bool(still))
      sfc->drawBitmap2d(still, &Point2I(offset.x + 1, offset.y), &Point2I(extent.x - 2, extent.y - 2));
   else if (bool(picture))
      sfc->drawBitmap2d(picture, &Point2I(offset.x + 1, offset.y), &Point2I(extent.x - 2, extent.y - 2));
   if (noFrame == 0)
      drawFrame(sfc, offset);
}

// 0x502624
void GuiHeadAnimate::setForceEnd(bool f)
{
   forceEnd = f;
}

// 0x50262c (GUESS 0.3): the frame, as GuiVehIcon::drawFrame
void GuiHeadAnimate::drawFrame(GFXSurface *sfc, Point2I offset)
{
   if (bool(frames))
   {
      GFXBitmap *a = frames->getBitmap(active ? (pressed ? 2 : 1) : 0);
      GFXBitmap *b = frames->getBitmap(active ? (pressed ? 5 : 4) : 3);
      Point2I pt;
      pt = offset;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_NONE);
      pt.y += (extent.y - a->height) - 1;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_Y);
      pt.x += (extent.x - b->width) - 1;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_Y);
      pt.y = offset.y;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_NONE);
      int col = active ? (pressed ? 0xec : 0xee) : 0xf2;
      Point2I s;
      s = offset;
      s.x += a->width;
      Point2I e;
      e = offset;
      e.x += (extent.x - b->width) - 2;
      sfc->drawLine2d(&s, &e, col);
      s.y += extent.y - 2;
      e.y = s.y;
      sfc->drawLine2d(&s, &e, col);
      e.x = s.x = offset.x;
      s.y = a->height + offset.y;
      e.y = (offset.y + extent.y - 2) - a->height;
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

// 0x5028c4 (Responder onMouseEnter): the click sound of an active control (as GuiVehIcon)
void GuiHeadAnimate::onMouseEnter(const Event &event)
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

// 0x5028fc (slot 11)
void GuiHeadAnimate::inspectRead(Inspect *insp)
{
   Int32 smkTagRead;
   Parent::inspectRead(insp);
   insp->read(0x61a9a, NULL, NULL, smkTagRead);
   Int32 nf;
   insp->read(0x62265, nf);
   noFrame = nf;
   open(smkTagRead);
   insp->read(0x62266, NULL, NULL, bitmapTag);
   if (bitmapTag)
      picture = SimResource::loadByTag(manager, bitmapTag, true);
}

// 0x5029bc (slot 12)
void GuiHeadAnimate::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x61a9a, true, "IDSMK_*", 0);
   insp->write(0x62265, noFrame);
   insp->write(0x62266, true, "IDBMP_*", bitmapTag);
}

// 0x502a90 (slot 1)
Persistent::Base::Error GuiHeadAnimate::write( StreamIO &sio, int version, int user )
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
   sio.write(bitmapTag);
   sio.write(noFrame);
   return Parent::write(sio, version, user);
}

// 0x502b84 (slot 0)
Persistent::Base::Error GuiHeadAnimate::read( StreamIO &sio, int version, int user )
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
   sio.read(&bitmapTag);
   Int32 nf;
   sio.read(&nf);
   noFrame = nf;
   return Parent::read(sio, version, user);
}

};
