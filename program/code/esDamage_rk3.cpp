// Reconstruction (retail 1.000), Starsiege-only: esDamage_rk3, Damage::destroy 0x4624e0 (wf_damage, 153rd run; names are GUESSES 0.3, see esDamage_rk.h = esDamage_q.h with addPart(id, kind, tag, health, armorOf, field8): Borland fastcall pushes stack arguments left to right, so retail [ebp+8] is the last declared parameter). Cut from recon/program/tools_wf_damage/esDamage_draft_2026-12-03.txt.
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
#include "code/esDamage_rk.h"
struct DamageName { int id; const char *name; };
extern char partNodeNames[0x37][32];   // esDamage_p1.cpp (0x6c5138)

// 0x4624e0 (slot 5): a part is destroyed; its stored armor damage is passed on and parts linked to it are destroyed too
void Damage::destroy(Component *c)
{
   if (!c->destroyed)
   {
      c->health = 0;
      c->destroyed = true;
      Component *cp = c;
      destroyedParts.push_back(cp);
      if (c->primary && c->primary->amount > 0.0f)
      {
         damage(c->primary->target, 0, c->primary->amount, 0, 1);
         c->primary->amount = 0;
      }
      for (int i = 0; i < c->links.size(); i++)
      {
         Link *l = c->links[i];
         if (l->amount > 0.0f)
         {
            damage(l->target, 0, l->amount, 0, 1);
            l->amount = 0;
         }
      }
      if (c->id != -1)
         for (int i = 0; i < parts.size(); i++)
         {
            Component *p = parts[i];
            if (p->linkedIndex != -1 && c == parts[p->linkedIndex])
               destroy(p);
         }
   }
}
