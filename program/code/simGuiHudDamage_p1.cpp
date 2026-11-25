// Reconstruction (partial file p1 of the HudMtrDamage file, retail 1.000 0x521678-0x521794: onRemove and the global shutdown helper shutdownE; _DATA = the two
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
