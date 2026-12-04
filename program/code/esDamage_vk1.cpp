// Reconstruction (retail 1.000), Starsiege-only, esDamage part vk1: ESDamage::packUpdate 0x46409c (retail 0x46409c-0x4642a8, with its float literals 30.0f and 0.5f in the code segment). 161st run (bf_damage). Cut from the esDamage_p2.new.cpp draft; names are GUESSES (see there). Spellings found: sendCount % 200 unsigned (div), full-update branch first, `c->health > 0.0f`, rounding `(int)(x * 30.0f + 0.5f)`.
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
#include "esDamage.h"


// 0x46409c (slot): sends the part health bytes; a full update every 200th send or when many parts changed
void ESDamage::packUpdate(BitStream *bs)
{
   if (needsLink)
      resolve();
   sendCount++;
   bool full = ((unsigned)sendCount % 200 == 0) || (parts.size() * 5 < changedCount * 5);
   if (bs->writeFlag(full))
   {
      sendCount = 1;
      bs->writeInt(parts.size(), 8);
      for (int i = 0; i < parts.size(); i++)
      {
         Component *c = parts[i];
         c->changed = false;
         int v = (int)(c->health / c->maxHealth * 30.0f + 0.5f);
         if (v == 0 && !c->destroyed && c->health > 0.0f)
            v = 1;
         bs->writeInt(v, 5);
         if (bs->writeFlag(c->primary != 0))
            bs->writeInt((int)(c->primary->amount / c->primary->limit * 30.0f + 0.5f), 5);
      }
   }
   else
   {
      bs->writeInt(changedCount, 7);
      if (changedCount > 0)
         for (int i = 0; i < parts.size(); i++)
         {
            Component *c = parts[i];
            if (c->changed)
            {
               c->changed = false;
               bs->writeInt(c->id, 7);
               int v = (int)(c->health / c->maxHealth * 30.0f + 0.5f);
               if (v == 0 && !c->destroyed && c->health > 0.0f)
                  v = 1;
               bs->writeInt(v, 5);
               if (bs->writeFlag(c->primary != 0))
                  bs->writeInt((int)(c->primary->amount / c->primary->limit * 30.0f + 0.5f), 5);
            }
         }
   }
   changedCount = 0;
}
