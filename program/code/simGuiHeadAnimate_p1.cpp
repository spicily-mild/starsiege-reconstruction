// Reconstruction (partial file p1 of simGuiHeadAnimate.cpp, retail 1.000 0x501edc-0x502418: 0x501edc, 0x501f78, 0x502040, 0x50215c, 0x502190, 0x5021b0, 0x5021c8, 0x502284, 0x5022d0). The constructor 0x501e34 (emits the vtable and thunks), onRender 0x502418 (DIFF, the inline getInt(max)) and inspectWrite 0x5029bc (its literals share a dword with p1) are not in a part.
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES 0.2-0.4): see simGuiHeadAnimate.cpp and guiHeadAnimate_p.h.
#include "simAction.h"         // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" in front of the literal pool (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <string.h>
#include <stdlib.h>
#include "guiHeadAnimate_p.h"
#include "simGame.h"
#include "simWorld.h"
#include "simTagDictionary.h"
#include "SaveGame.h"                  // gSaveGame.pilot.race (was the stand-in currentRaceName)

// was `extern const char *currentRaceName;` (stand-in, retail 0x74c198): it is gSaveGame.pilot.race (SaveGame.h)

namespace SimGui
{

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
   if (stricmp(gSaveGame.pilot.race, SimTagDictionary::getString(0x1fe2f)) == 0)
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

};
