// Reconstruction (partial file p1 of the HudMtrDamage file, retail 1.000 0x520ffc-0x521794: onAdd (added 60th session), onRemove and the global shutdown helper shutdownE; _DATA = the two
// file-level pointers 0x6de864/0x6de868). Cut from recon/program/code/simGuiHudDamage.cpp (the work draft with the evidence). Names are GUESSES, see simGuiHud.h.
#include "grdBlock.h"          // for their literals only (C38): retail _DATA after the two pointers: ".dtb" ".dtf" ".sae"
#include "grdFile.h"
#include "simAction.h"
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <ts_camera.h>
#include <ts_light.h>
#include <gwDeviceManager.h>
#include "simGuiHud.h"
#include "simGuiHudDamage.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

TS::SceneLighting *hudLights = 0;   // 0x6de864
TS::Light *hudLight = 0;            // 0x6de868

namespace SimGui
{

// 0x520ffc (slot 13). Evidence: sources.py PerspectiveCamera: the inlined constructor is the one of SimGui::TSControl (simGuiTSCtrl.cpp):
// viewport 0,0,639,479, world (-320,240)-(320,-240), near 256, far 1e8 (retail constants 0x43800000, 0x4cbebc20).
bool HudMtrDamage::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   damageSfc = GFXBitmap::create(0x40, 0x40, 8);
   damageSfc->attribute |= 1;
   damageSfcMem = deviceManager.getGFXDeviceManager()->createMemSurface(damageSfc);
   dmgFloat2ac = 0.3f;
   dmgFloat2a4 = 1.0f;
   dmgFloat2a8 = 1.0E7f;
   damageCam = new TS::PerspectiveCamera(
      RectI(Point2I(0, 0), Point2I(640 - 1, 480 - 1)),
      RectF(Point2F(-320.0f, 240.0f), Point2F(320.0f, -240.0f)),
      256.0f, 1.0E8f);
   resourceSets[0].size.set(resourceSets[0].res1->getWidth() + 2,
      resourceSets[0].res0->getHeight() + (resourceSets[0].res1->getHeight() + dc[0].b.y) + 2);
   resourceSets[1].size.set(resourceSets[1].res1->getWidth() + 2,
      resourceSets[1].res0->getHeight() + (resourceSets[1].res1->getHeight() + dc[1].b.y) + 2);
   dmgName = SimTagDictionary::getString(manager, dmgTag);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

// 0x521678 (slot 14)
void HudMtrDamage::onRemove()
{
   deviceManager.getGFXDeviceManager()->freeMemSurface(damageSfcMem);
   delete damageSfc;
   damageSfc = 0;
   delete damageCam;
   damageCam = 0;
   HudMtrCtrl::onRemove();
}

};

// 0x521764 (called by ESMain::onExit 0x401f1a; GUESS name shutdownE is the esMain.cpp one)
void shutdownE()
{
   if (hudLights)
   {
      delete hudLights;
      delete hudLight;
      hudLights = 0;
      hudLight = 0;
   }
}
