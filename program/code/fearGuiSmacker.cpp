// Reconstruction (retail 1.000): SimGui::SmackerCtrl (Tribes: FearGui::SmackerCtrl, tribes/program/code/fearGuiSmacker.cpp; the retail link
// order table names the file fearGuiSmacker.cpp too). Back-port of the Tribes file; layout and names: smackerCtrl.h (Tribes names).
// Bounds (evidence): the file starts at 0x4e1624, the SmackerCtrl constructor (the only user of vtable 0x6d76fc; the 8-byte Responder thunks
// 0x4e15d4-0x4e161c before it end the previous GUI file). Data 0x6d75a8: the statics (hSmacker, the instance count, the thirteen smackW32
// entry points, the persist version 1 at 0x6d75e4), then ".sae" ".dtb" ".dtf" (default-argument literals of simAction.h / grdBlock.h /
// grdFile.h, quirk C38), the smackW32.dll literals, "IDSMK_*" "*" (inspectWrite), then the type descriptors and the vtables
// (SmackerCtrl 0x6d76fc, Responder 0x6d77fc). The file ends with the ten 8-byte Responder thunks 0x4e24bc..0x4e2504 (slot 2 of the vtable
// is the inline `version()`, 0x4e24bc, the first of them in address order, followed by nine thunks). 0x4e250c is the constructor of
// SimGui::GuiSPHelpCtrl (vtable 0x6d784c, base HelpCtrl: its own vtable follows this file's Responder vtable directly, with no literals between
// them): NOT taken into this file, it starts the next file.
// Retail 1.000 differences from Tribes: no onKeyDown / onMouseDown overrides (the ActiveCtrl ones are used), update() scales the volume
// by GWMain::foreground (0.9 / +0.1 in front, 0.6 in the background: Tribes has this commented out), the Tribes TaggedClass `t` and the
// destructor are in other files.
#include "simAction.h"         // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" in front of the literal pool (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <string.h>
#include "smackerCtrl.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "resManager.h"
#include "simGame.h"
#include "simWorld.h"
#include "soundFX.h"
#include "gwMain.h"
#include "console.h"

namespace SimGui
{

#define IDITG_SMACK_TAG        400026
#define IDITG_LOOP             400027
#define IDITG_PRELOAD          400028
#define IDITG_PALSTART         400029
#define IDITG_PALCOLORS        400030
#define IDITG_STRETCH          400031
#define IDITG_MOVIE_DONE_TAG   400059

#define SMACKNEEDVOLUME  0x00000040
#define SMACKPRELOADALL  0x00000200
#define SMACKTRACKS      0x000fe000
#define SMACKAUTOEXTRA   0xffffffff

// statics
HMODULE SmackerCtrl::hSmacker = NULL;
int SmackerCtrl::smackerInstanceCount = 0;
SmackerCtrl::FN_SmackOpen       SmackerCtrl::SmackOpen = NULL;
SmackerCtrl::FN_SmackClose      SmackerCtrl::SmackClose = NULL;
SmackerCtrl::FN_SmackDoFrame    SmackerCtrl::SmackDoFrame = NULL;
SmackerCtrl::FN_SmackNextFrame  SmackerCtrl::SmackNextFrame = NULL;
SmackerCtrl::FN_SmackToBuffer   SmackerCtrl::SmackToBuffer = NULL;
SmackerCtrl::FN_SmackSoundOnOff SmackerCtrl::SmackSoundOnOff = NULL;
SmackerCtrl::FN_SmackWait       SmackerCtrl::SmackWait = NULL;
SmackerCtrl::FN_SmackUseMMX     SmackerCtrl::SmackUseMMX = NULL;
SmackerCtrl::FN_SmackColorTrans SmackerCtrl::SmackColorTrans = NULL;
SmackerCtrl::FN_SmackSoundUseDirectSound SmackerCtrl::SmackSoundUseDirectSound = NULL;
SmackerCtrl::FN_SmackVolumePan  SmackerCtrl::SmackVolumePan = NULL;
SmackerCtrl::FN_SmackGoto       SmackerCtrl::SmackGoto = NULL;
SmackerCtrl::FN_SmackSimulate   SmackerCtrl::SmackSimulate = NULL;

// 0x4e1624
SmackerCtrl::SmackerCtrl()
{
   smk = NULL;
   bmp = NULL;
   loop = false;
   preload = false;
   stretch = false;
   palStart = 0;
   palColors = 256;
   smkTag = 0;
   movieDoneTag = 0;
   volume = 0.0f;
   paused = false;
}

int SmackerCtrl::smackerCtrlVersion = 1;

// 0x4e16a0
void SmackerCtrl::openSmacker()
{
   if (smackerInstanceCount == 0)
   {
      hSmacker = LoadLibrary("smackW32.dll");
      if (hSmacker)
      {
         SmackOpen       = (FN_SmackOpen)GetProcAddress(hSmacker, "_SmackOpen@12");
         SmackClose      = (FN_SmackClose)GetProcAddress(hSmacker, "_SmackClose@4");
         SmackDoFrame    = (FN_SmackDoFrame)GetProcAddress(hSmacker, "_SmackDoFrame@4");
         SmackNextFrame  = (FN_SmackNextFrame)GetProcAddress(hSmacker, "_SmackNextFrame@4");
         SmackToBuffer   = (FN_SmackToBuffer)GetProcAddress(hSmacker, "_SmackToBuffer@28");
         SmackSoundOnOff = (FN_SmackSoundOnOff)GetProcAddress(hSmacker, "_SmackSoundOnOff@8");
         SmackWait       = (FN_SmackWait)GetProcAddress(hSmacker, "_SmackWait@4");
         SmackUseMMX     = (FN_SmackUseMMX)GetProcAddress(hSmacker, "_SmackUseMMX@4");
         SmackColorTrans = (FN_SmackColorTrans)GetProcAddress(hSmacker, "_SmackColorTrans@8");
         SmackSoundUseDirectSound = (FN_SmackSoundUseDirectSound)GetProcAddress(hSmacker, "_SmackSoundUseDirectSound@4");
         SmackVolumePan  = (FN_SmackVolumePan)GetProcAddress(hSmacker, "_SmackVolumePan@16");
         SmackGoto       = (FN_SmackGoto)GetProcAddress(hSmacker, "_SmackGoto@8");
         SmackSimulate   = (FN_SmackSimulate)GetProcAddress(hSmacker, "_SmackSimulate@4");

         if (!(SmackOpen
               && SmackClose
               && SmackDoFrame
               && SmackNextFrame
               && SmackToBuffer
               && SmackSoundOnOff
               && SmackWait
               && SmackUseMMX
               && SmackColorTrans
               && SmackSoundUseDirectSound
               && SmackVolumePan
               && SmackGoto
               && SmackSimulate
              ))
            closeSmacker();

         SmackUseMMX(2);
         Sfx::Manager *sfx = Sfx::Manager::find(manager);
         IDirectSound *ds = sfx ? sfx->getDSound() : NULL;
         if (ds)
            SmackSoundUseDirectSound(ds);
      }
   }
   if (hSmacker)
      smackerInstanceCount++;
   volume = 0.0f;
}

// 0x4e18b0
void SmackerCtrl::closeSmacker()
{
   if (smackerInstanceCount)
      smackerInstanceCount--;
   if (smackerInstanceCount == 0)
   {
      FreeLibrary(hSmacker);
      hSmacker = NULL;
   }
}

// 0x4e18e0
void SmackerCtrl::update(GFXSurface *sfc)
{
   if (smk && !finished)
   {
      if (GWMain::foreground)
         volume = volume * 0.9f + 0.1f;
      else
         volume = volume * 0.6f;
      SmackVolumePan(smk, SMACKTRACKS, 32768 * volume, 32768);

      if (smk->NewPalette)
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
            cBmp.flush(sfc, true);
            SimGame::get()->getWorld()->setPalette(pal, -1);
         }
      }

      if (!SmackWait(smk) && !paused)
      {
         SmackDoFrame(smk);
         cBmp.set(bmp);
         cBmp.flush(sfc, true);

         if (!loop && ((smk->FrameNum == smk->Frames) || ((!smk->SmackerType & 0x1) && (smk->FrameNum == smk->Frames - 1))))
         {
            finished = true;
            if (movieDoneTag)
            {
               // retail 1.000: posts the message -1 (Tribes: movieDoneTag); onSimMessageEvent then sends movieDoneTag
               SimMessageEvent::post(this, -1);
               return;
            }
         }
         SmackNextFrame(smk);
      }
   }
}

// 0x4e1b58
void SmackerCtrl::open(int tag)
{
   const char *filename = SimTagDictionary::getString(manager, tag);
   open(filename);
}

// 0x4e1b70
void SmackerCtrl::open(const char *name)
{
   if (smk)
      SmackClose(smk);

   if (hSmacker && name)
   {
      char buffer[1024];
      SimResource::get(manager)->getFullPath(name, buffer);
      smk = SmackOpen(buffer, SMACKTRACKS | SMACKNEEDVOLUME | (preload ? SMACKPRELOADALL : 0), SMACKAUTOEXTRA);
      if (smk)
      {
         delete bmp;

         bmp = GFXBitmap::create(smk->Width, smk->Height);
         memset((void *)bmp->pBits, 0, bmp->imageSize);
         cBmp.set(bmp);
         SmackToBuffer(smk, 0, 0, bmp->getWidth(), bmp->getHeight(), bmp->pBits, 0);
         SmackSoundOnOff(smk, 1);

         translate();
         finished = false;
      }
      else
      {
         SimMessageEvent::post(this, -1);
      }
   }
}

// 0x4e1d70
void SmackerCtrl::close()
{
   if (smk)
   {
      SmackSoundOnOff(smk, 0);
      SmackClose(smk);
   }
   smk = NULL;

   finished = true;
}

// 0x4e1da4
void SmackerCtrl::translate()
{
   if (smk)
   {
      for (int i = 0; i < palColors; i++)
         remap[i] = i + palStart;
      for (int j = palColors; j < 256; j++)
         remap[j] = j;

      SmackColorTrans(smk, remap);
   }
}

// 0x4e1e08 (slot 13)
bool SmackerCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   openSmacker();
   open(smkTag);
   return true;
}

// 0x4e1e34 (slot 14)
void SmackerCtrl::onRemove()
{
   delete bmp;
   close();
   closeSmacker();
   Parent::onRemove();
}

// 0x4e1ed8 (slot 43)
void SmackerCtrl::onPreRender()
{
   if (isVisible() && !finished && !paused)
      setUpdate();
}

// 0x4e1f0c (slot 45)
void SmackerCtrl::onClose()
{
   close();
}

// 0x4e1f14 (slot 30)
void SmackerCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   update(sfc);

   if (smk && bmp)
   {
      Box2I box;
      if (stretch)
         box(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y);
      else
         box(offset.x, offset.y, offset.x + bmp->getWidth(), offset.y + bmp->getHeight());
      cBmp.drawBitmap(sfc, box);
   }

   renderChildControls(sfc, offset, updateRect);
}

// 0x4e1fe4 (slot 8)
bool SmackerCtrl::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      onEvent(SimMessageEvent);
   }

   return Parent::processEvent(event);
}

// 0x4e1ffc
bool SmackerCtrl::onSimMessageEvent(const SimMessageEvent *event)
{
   if (event->message == -1 && movieDoneTag)
      Responder::onMessage(this, movieDoneTag);
   return true;
}

// 0x4e2024 (slot 11)
void SmackerCtrl::inspectRead(Inspect *insp)
{
   Int32 newTag;
   Parent::inspectRead(insp);
   insp->read(IDITG_SMACK_TAG, NULL, NULL, newTag);
   insp->read(IDITG_LOOP, loop);
   insp->read(IDITG_MOVIE_DONE_TAG, NULL, NULL, (long &)movieDoneTag);
   insp->read(IDITG_PRELOAD, preload);
   insp->read(IDITG_STRETCH, stretch);
   insp->read(IDITG_PALSTART, (long &)palStart);
   insp->read(IDITG_PALCOLORS, (long &)palColors);
   if (palStart + palColors > 256)
   {
      palStart = 0;
      palColors = 256;
   }

   open(newTag);   // retail 1.000: the tag read is not stored in smkTag (retail bug)
}

// 0x4e2154 (slot 12)
void SmackerCtrl::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_SMACK_TAG, true, "IDSMK_*", (Int32)smkTag);
   insp->write(IDITG_LOOP, loop);
   insp->write(IDITG_MOVIE_DONE_TAG, true, "*", (Int32)movieDoneTag);
   insp->write(IDITG_PRELOAD, preload);
   insp->write(IDITG_STRETCH, stretch);
   insp->write(IDITG_PALSTART, (Int32)palStart);
   insp->write(IDITG_PALCOLORS, (Int32)palColors);
}

// 0x4e22bc (slot 1)
Persistent::Base::Error SmackerCtrl::write(StreamIO &sio, int version, int user)
{
   sio.write(smkTag);
   sio.write(loop);
   sio.write(movieDoneTag);
   sio.write(preload);
   sio.write(palStart);
   sio.write(palColors);
   sio.write(stretch);

   return Parent::write(sio, version, user);
}

// 0x4e2390 (slot 0)
Persistent::Base::Error SmackerCtrl::read(StreamIO &sio, int version, int user)
{
   sio.read(&smkTag);
   sio.read(&loop);
   if (version >= smackerCtrlVersion)
      sio.read(&movieDoneTag);
   sio.read(&preload);
   sio.read(&palStart);
   sio.read(&palColors);
   sio.read(&stretch);

   return Parent::read(sio, version, user);
}

};
