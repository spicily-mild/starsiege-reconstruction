// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 5 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x465bf0-0x465e34.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>
#include "projectile_p.h"   // Projectile::findDef 0x4487dc (R40b, 154th)

struct ShieldHitSource { char pad[0x154]; float f154; float f158; float f15c; };
// R40b (154th): 0x4487dc is Projectile::findDef (projectile_q1.cpp; one name for every caller, was the free stand-in sub_4487dc)

// 0x465bf0 (GUESS 0.3: the shield takes a share of a hit; returns the per-item rest that goes through to the armor)
float ShieldState::absorb(ShieldHit *h, float factor)
{
   if (!def || (part && part->disabled))
      return h->amount;
   float items = (float)h->target->itemCount;
   float amount = h->amount;
   if (items == 0.0f)
      items = 1.0f;
   amount = items * amount;
   float rest = 0;
   float avail = focusScale * level * factor;
   float strength = amp.factor() * def->constant;
   if (mod.def)
   {
      float k = (focusScale - 1.0f) * mod.def->f0b4;
      float mix = (1.0f - k) * (1.0f - factor) + (1.0f + k) * factor;
      strength = mix * strength;
   }
   if (strength < 0.01f)
      strength = 0.01f;
   avail = strength * avail;
   if (h->count > 0)
   {
      ShieldHitSource *src = (ShieldHitSource *) Projectile::findDef(h->count);
      float absorbed = amount * src->f154;
      amount -= absorbed;
      rest += absorbed;
      amount = src->f15c * amount;
      if (amount > avail)
      {
         float over = amount - avail;
         if (src->f15c > 0.01f)
            over /= src->f15c;
         rest = over + rest;
         amount = avail;
      }
   }
   else
   {
      if (h->kind == 1)
      {
         rest = amount * 0.75f;
         amount = amount * 0.25f;
      }
      if (amount > avail)
      {
         rest = (amount - avail) + rest;
         amount = avail;
      }
   }
   level = level - amount / (focusScale * strength);
   if (level < 0.0f)
      level = 0;
   rest /= items;
   return rest;
}

// 0x465dd0 (GUESS 0.2)
void ShieldState::attach(ShieldEffectList *effectList, IntRef *targetRef)
{
   effect = effectList;
   target = targetRef;
}

// 0x465dd8 (GUESS 0.4: switches the shield on or off and (de)registers its charge in the effect list)
void ShieldState::setActive(bool on)
{
   if (on != active)
   {
      justSwitched = true;
      active = on;
      if (effect && def)
      {
         if (active)
         {
            effect->add(&level, &justSwitched, getCapacity(), def->chargeRate);
            full = false;
            return;
         }
         effect->remove(&level);
      }
   }
}
