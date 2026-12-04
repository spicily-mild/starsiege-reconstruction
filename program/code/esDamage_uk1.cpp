// Reconstruction (retail 1.000), Starsiege-only: esDamage_uk1, ESDamage::onAdd 0x463920, ESDamage::destroy 0x46397c and the material initialiser 0x4639d8 (wg_damage, 160th run; names are GUESSES 0.3, see esDamage_uk.h). Cut from recon/program/tools_we_damage/esDamage_draft_2026-12-03.txt.
#include <sim.h>
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include <simev.h>
#include <console.h>
#include <string.h>
#include <simTagDictionary.h>
#include <math.h>
#include <ts_CelAnimMesh.h>
#include <ts_material.h>
#include "code/esDamage_uk.h"

struct DamageName { int id; const char *name; };
extern bool damageMaterialsReady;
extern TS::Material damageMaterial[4];   // 0x71f304 (statics of the startup 0x46492c)
void initDamageMaterials();

struct OwnerMaterials   // the owner's material list at +0x168 (retail 0x463948: base +8, array +0x1c, dirty +0x2c)
{
   char pad[8];
   int base;
   char pad0c[0x1c - 0xc];
   TS::Material *array;
   char pad20[0x2c - 0x20];
   bool dirty;
   TS::Material &at(int i) { return array[i + base]; }
};

inline void paintPart(int mat, DamageShapeOwner *o, int which)
{
   OwnerMaterials *m = (OwnerMaterials *)((char *)o + 0x168);
   m->at(mat) = damageMaterial[which];
   if (damageMaterial[which].fParams.fFlags & 2)
      m->dirty = false;
}

// 0x463920 (slot 1): a part was added: it starts grey
void ESDamage::onAdd(Component *c)
{
   if (c->profileIndex != -1)
   {
      if (!damageMaterialsReady)
         initDamageMaterials();
      DamageShapeOwner *o = profiles[c->profileIndex].owner;
      paintPart(c->material, o, 0);
   }
}

// 0x46397c (slot 5): a destroyed part turns black
void ESDamage::destroy(Component *c)
{
   Damage::destroy(c);
   if (c->material != -1)
   {
      DamageShapeOwner *o = profiles[c->profileIndex].owner;
      if (o)
         paintPart(c->material, o, 3);
   }
}

// 0x4639d8: fills the four statics on first use (grey, yellow, red, black; flat shaded RGB, palette index 0xfd; names GUESSES)
void initDamageMaterials()
{
   {
      TS::RGB c; c.fRed = 135; c.fGreen = 135; c.fBlue = 135; c.fFlags = 0;
      damageMaterial[0].fParams.fIndex = 0xfd;
      damageMaterial[0].fParams.fRGB = c;
      damageMaterial[0].fParams.fFlags = 0x202;
   }
   {
      TS::RGB c; c.fRed = 255; c.fGreen = 255; c.fBlue = 0; c.fFlags = 0;
      damageMaterial[1].fParams.fIndex = 0xfd;
      damageMaterial[1].fParams.fRGB = c;
      damageMaterial[1].fParams.fFlags = 0x202;
   }
   {
      TS::RGB c; c.fRed = 255; c.fGreen = 0; c.fBlue = 0; c.fFlags = 0;
      damageMaterial[2].fParams.fIndex = 0xfd;
      damageMaterial[2].fParams.fRGB = c;
      damageMaterial[2].fParams.fFlags = 0x202;
   }
   {
      TS::RGB c; c.fRed = 0; c.fGreen = 0; c.fBlue = 0; c.fFlags = 0;
      damageMaterial[3].fParams.fIndex = 0xfd;
      damageMaterial[3].fParams.fRGB = c;
      damageMaterial[3].fParams.fFlags = 0x202;
   }
   damageMaterialsReady = true;
}

