// Reconstruction (retail 1.000), Starsiege-only: esDamage_rk1, Damage::addPart 0x463460, addPart 0x463538, dump 0x463648 (wf_damage, 153rd run; names are GUESSES 0.3, see esDamage_rk.h = esDamage_q.h with addPart(id, kind, tag, health, armorOf, field8): Borland fastcall pushes stack arguments left to right, so retail [ebp+8] is the last declared parameter). Cut from recon/program/tools_wf_damage/esDamage_draft_2026-12-03.txt.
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

int firstNodeMaterial(TS::Shape *shape, int node);   // 0x4630a8 (not in a part yet)

// 0x463460: adds a prepared part (main parts also get their shape node and material)
void Damage::addPart(Component *c)
{
   if (c->kind < 0x37)
   {
      c->profileIndex = profiles.size() - 1;
      if (profiles[c->profileIndex].owner != 0)
      {
         TS::Shape *shape = profiles[c->profileIndex].owner->shape;
         c->node = shape->findNode(partNodeNames[c->kind]);
         c->material = firstNodeMaterial(shape, c->node);
      }
      else
         c->node = -1;
      Component *p = c;
      mainParts.push_back(p);
   }
   if (c->health == 0.0f || c->maxHealth == 0.0f)
      c->destroyed = true;
   Component *q = c;
   parts.push_back(q);
   onAdd(c);
   needsLink = true;
   lookupDirty = true;
}

// 0x463538: makes a part (armorOf >= 0: it is also an armor link of that part)
Damage::Component *Damage::addPart(int id, int kind, int tag, float health, int armorOf, int field8)
{
   Component *c = new Component;
   c->id = id;
   c->kind = kind;
   c->field8 = field8;
   c->linkedId = -1;
   c->linkedIndex = -1;
   c->tag = tag;
   c->maxHealth = health;
   c->health = health;
   c->factor = 1.0f;
   addPart(c);
   if (armorOf >= 0)
   {
      Link *l = new Link;
      l->target = c;
      l->limit = health;
      l->amount = health;
      Component *pc = getPart(armorOf);
      pc->links.push_back(l);
   }
   return c;
}

// 0x463648: lists every part with its health (and its armor link) on the console
void Damage::dump(CMDConsole *con, SimManager *mgr)
{
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      const char *name = SimTagDictionary::getString(mgr, 0x1fc77);
      if (c->tag != -1)
         name = SimTagDictionary::getString(mgr, c->tag);
      else if (c->kind < 0x37)
         name = partNodeNames[c->kind];
      float h = c->health / c->maxHealth;
      if (c->primary)
      {
         float a = c->primary->amount / c->primary->limit;
         con->printf("%s: %4.1f%% (%3.0f/%3.0f), armor: %4.1f (%3.0f/%3.0f)", name, 100.0f * h, c->health, c->maxHealth,
                     a * 100.0f, c->primary->amount, c->primary->limit);
      }
      else
         con->printf("%s: %4.1f%% (%3.0f/%3.0f)", name, 100.0f * h, c->health, c->maxHealth);
   }
}
