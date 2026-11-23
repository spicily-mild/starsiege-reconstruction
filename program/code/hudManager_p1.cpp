// Reconstruction (partial file p1 of the HUD manager file A, Starsiege-only; retail 1.000 0x508aa0-0x508e54: the meter table, hudCanvasLarge, HudLayout getClass, constructor, get, write).
// Names are GUESSES (see hudManager_p.h). See hudManager.cpp for the file bounds and the evidence. Data: 0x6dc274-0x6dc5c8 (table, ".sae .dtb .dtf", the class names, "simCanvas").
#define HUDMGR_A_ONLY
#include "simGuiCanvas.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "hudManager_p.h"

// retail 0x6dc274: the meters (index = Hud::MeterType). `kind`, `scale`, `count` GUESS: how a meter is laid out in the layout editor.
HudMeterInfo hudMeterTable[18] =
{
   { 0, 0, 1, 0.0f, 0, 0, "" },
   { 1, 0x223aa, 2, 0.25f, 3, 0x1fbfe, "SimGui::HudMtrRadar" },
   { 2, 0x223ab, 0, 0.0f, 0, 0x1fbff, "SimGui::HudMtrAimReticle" },
   { 3, 0x223ac, 1, 0.0f, 0, 0x1fc00, "SimGui::HudMtrWeapDisplay" },
   { 4, 0x223ad, 1, 0.0f, 0, 0x1fc01, "SimGui::HudMtrSelectPopUp" },
   { 5, 0x223ae, 1, 0.0f, 0, 0x1fc02, "SimGui::HudMtrShields" },
   { 6, 0x223af, 2, 0.1f, 3, 0x1fc03, "SimGui::HudMtrDamage" },
   { 7, 0x223b0, 2, 0.1f, 3, 0x1fc05, "SimGui::HudMtrTarget" },
   { 8, 0x223b1, 1, 0.0f, 0, 0x1fc16, "SimGui::HudDlgPrefPopUp" },
   { 9, 0x223b2, 1, 0.0f, 0, 0x1fca0, "SimGui::HudMtrChatRecieve" },
   { 10, 0, 1, 0.0f, 0, 0, "" },
   { 11, 0, 1, 0.0f, 0, 0, "" },
   { 12, 0x223b6, 1, 0.0f, 0, 0x1fda1, "SimGui::HudMtrIntDamage" },
   { 13, 0x223b7, 1, 0.0f, 0, 0x1fdb6, "SimGui::HudMtrTimer" },
   { 14, 0x223b8, 1, 0.0f, 0, 0x1fdb7, "SimGui::HudMtrTimer" },
   { 15, 0x223b9, 1, 0.0f, 0, 0x1fdb8, "SimGui::HudMtrTimer" },
   { 16, 0x223ba, 1, 0.0f, 0, 0x1fdc0, "SimGui::HudMtrCommand" },
   { 17, 0, 1, 0.0f, 0, 0, "" }
};

// 0x508aa0 (GUESS name 0.3): the full HUD needs a canvas of at least 600 x 380 pixels
int hudCanvasLarge(SimManager *manager)
{
   // retail 0x508ab7 pushes the type descriptor of SimGui::Canvas (tpid 0x47a19c), not GWCanvas (0x47aecc): relink 2026-11-23
   SimGui::Canvas *canvas = dynamic_cast<SimGui::Canvas *>(manager->findObject("simCanvas"));
   if (!canvas)
      return 0;
   Point2I size = canvas->getClientSize();
   int r = 0;
   if (size.x >= 600 && size.y >= 380)
      r++;
   return r;
}

namespace Hud
{

// 0x508b04 (slot 5)
Persistent::AbstractTaggedClass *HudLayout::getClass() { return &t; }

// 0x508b0c
HudLayout::HudLayout()
{
   for (int i = 0; i < 18; i++)
   {
      entry[i].visible = true;
      entry[i].pos.x = 0;
      entry[i].pos.y = 0;
      entry[i].kind = 0;
      entry[i].boxB.x = 0;
      entry[i].boxB.y = 0;
      entry[i].boxA.x = 0;
      entry[i].boxA.y = 0;
   }
}

// 0x508b70 (GUESS name 0.3): the layout object, made on first use and given the default positions of the 18 meters
HudLayout *HudLayout::get(SimManager *manager)
{
   if (!instance)
   {
      instance = new HudLayout;
      manager->addObject(instance);
      instance->entry[0].pos.set(0.5f, 0.5f);
      instance->entry[5].pos.set(0.1f, 0.95f);
      instance->entry[2].pos.set(0.5f, 0.5f);
      instance->entry[3].pos.set(0.05f, 0.35f);
      instance->entry[4].pos.set(0.5f, 0.5f);
      instance->entry[1].pos.set(0.9f, 0.95f);
      instance->entry[1].kind = 2;
      instance->entry[6].pos.set(0.04f, 0.02f);
      instance->entry[6].kind = 3;
      instance->entry[7].pos.set(0.96f, 0.02f);
      instance->entry[7].kind = 6;
      instance->layoutFlags = 0;
      instance->entry[8].pos.set(0.5f, 0.5f);
      instance->entry[9].pos.set(0.5f, 0.0f);
      instance->entry[9].kind = 2;
      instance->entry[10].pos.set(0.5f, 0.5f);
      instance->entry[11].pos.set(0.5f, 0.8f);
      instance->entry[12].pos.set(0.95f, 0.3f);
      instance->entry[13].pos.set(0.4f, 0.26f);
      instance->entry[14].pos.set(0.5f, 0.26f);
      instance->entry[15].pos.set(0.6f, 0.26f);
      instance->entry[16].pos.set(0.41f, 0.65f);
      instance->entry[17].pos.set(0.5f, 0.5f);
   }
   return instance;
}

// 0x508d80 (slot 1): version 2, the entry count, then per entry the visible flag, the two floats and the 0x14 B block
Persistent::Base::Error HudLayout::write(StreamIO &sio, int a, int b)
{
   sio.write(2);
   sio.write(18);
   int i;
   for (int i = 0; i < 18; i++)
   {
      sio.write((Int8) entry[i].visible);
      sio.write(entry[i].pos.x);
      sio.write(entry[i].pos.y);
      sio.write(0x14, &entry[i].kind);
   }
   sio.write(layoutFlags);
   return Ok;
}

};
