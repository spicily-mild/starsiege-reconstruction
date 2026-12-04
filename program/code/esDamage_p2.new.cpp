// Reconstruction (retail 1.000), Starsiege-only, PART 2 (retail 0x4624e0-0x464974; the draft, not yet in the relink; part 1 is esDamage_p1.cpp). Second of two 1999 files in 0x461748-0x464974 (the first is ssTimerSet.cpp, 0x461748-0x462268):
// Damage and ESDamage, retail 0x462268-0x464974, data 0x6c4f74-0x6c5af0.
// Bounds (evidence): 0x462268 is the first function that reads the name table 0x6c4f74 (data of this file; the SSTimerSet vtables end at
// 0x6c4f74) and nothing between the SSTimerSet type descriptors and it belongs to Damage. The file ends with the static constructor 0x46492c
// (the Random generator 0x71ef08 and the four TS::Material statics at 0x71f304) and its destructor 0x464958, then the Vector<Damage::
// CollisionImageProfile> dtor/ctor/resize triple 0x464b60/0x464b90/0x464bac is the tail (type descriptors of TS::Shape::Mesh etc. between
// 0x464974 and 0x464b60 belong to the next file, ESShapeInstance). Damage and ESDamage are ONE file: the startup entry 0x46492c covers
// the statics of both (tables/startup_anchors.csv). The ESDamage vtable 0x6b9aa8 is a communal, ESDamage's constructor and destructor are
// inline elsewhere (Vehicle's constructor 0x4670f8 calls the Damage constructor 0x462f60 for the ESDamage at +0x234).
// File name esDamage.cpp and every name are GUESSES (confidence 0.3), see esDamage.h. Several argument lists and offsets of foreign objects
// (DamageHit, DamageSource, DamageShapeOwner) are stand-ins with the retail offsets, named by use only.
// STATUS (sstimer run, 2026-11-22): exact (funcdiff): transfer 0x462b4c, constructor 0x462f60, dump 0x463648, ESDamage::resolve 0x463aac,
// readStates 0x4646f0, writeStates 0x4646d0. Not exact, similarity under funcdiff -S (first difference is a register/order choice unless noted):
// destroy 0x4624e0 89.8, damage 0x4625e8 71, repair 0x462954 79.5, applyHit 0x462b94 80.8, findPart 0x462d84 84.2, adjustAll 0x462e44 88.3
// (the element pointer of mainParts[i++] is computed before the flag push in retail; three spellings did not move it), addProfile 0x462f20 54
// (retail keeps key and owner in edi/ebp and computes end()-1 once; push_back, increment()+last() and a ctor variant did not match), destructor
// 0x462fd0 61 (retail 216 B: the part/link deletion is inline Vector/Component code, mine is 382 B), removePart 0x463164 76 (retail 764 B),
// addPart(Component*) 0x463460 95, addPart(...) 0x463538 87, dumpContains 0x46375c 87 (retail 422 B: the text copies are mostly dead code),
// ESDamage::onAdd 0x463920 57 and destroy 0x46397c 70 (retail 91/90 B: the material copy is a larger inline than paintPart), build 0x463b08 86,
// setHealth 0x463cfc 83, setHealthColor 0x463d68 42 (retail 820 B), packUpdate 0x46409c 60, unpackUpdate 0x4642ac 61 (retail 1058 B),
// packBytes 0x4645b0 62, unpackBytes 0x464630 87, setStates 0x464710 80, computeStates 0x4647e4 67. Compiled order differs from retail (retail emits
// the inline Link ctor 0x4638d4, DamageBytes dtor 0x4638dc and ctor 0x463904 before ESDamage::onAdd and the material init 0x4639d8 between
// destroy and resolve; not reproduced here).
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
#include "projectile_p.h"              // Projectile::findDef 0x4487dc (projectile_q1.cpp, swapped)
#include "esDamage.h"

struct DamageName { int id; const char *name; };
extern char partNodeNames[0x37][32];   // esDamage_p1.cpp (0x6c5138)
extern float damageLastRepairRest;
extern bool damageMaterialsReady;

// 0x4624e0 (slot 5): a part is destroyed; its stored armor damage is passed on and parts linked to it are destroyed too
void Damage::destroy(Component *c)
{
   if (!c->destroyed)
   {
      c->health = 0;
      c->destroyed = true;
      destroyedParts.push_back(c);
      Link *l = c->primary;
      if (l && 0.0f < l->amount)
      {
         damage(l->target, 0, l->amount, 0, 1);
         c->primary->amount = 0;
      }
      for (int i = 0; i < c->links.size(); i++)
      {
         l = c->links[i];
         if (0.0f < l->amount)
         {
            damage(l->target, 0, l->amount, 0, 1);
            l->amount = 0;
         }
      }
      if (c->id != -1)
         for (int i = 0; i < parts.size(); i++)
         {
            Component *p = parts[i];
            int li = p->linkedIndex;
            if (li != -1 && c == parts[li])
               destroy(p);
         }
   }
}

static Random damageRandom(0x8377);
static TS::Material damageMaterial[4];

// 0x4625e8 (slot 2)
void Damage::damage(Component *c, DamageSource *src, float amount, int kind, int count)
{
   if (!c->destroyed)
   {
      float amt = amount;
      float part = 0.0f;
      if (src)
      {
         part = amount * src->f158 + 0.0f;
         amt = src->f160 * (amount - amount * src->f158);
      }
      changed = true;
      Link *l = c->primary;
      if (l && 0.0f < l->amount)
      {
         if (!c->changed)
         {
            changedCount++;
            c->changed = true;
         }
         float v1, v2, v3, v4;
         if (!src)
         {
            v1 = v2 = v3 = v4 = 0.0f;
            switch (kind)
            {
               default: v1 = 1.0f; break;
               case 1:
               case 3: v4 = 1.0f; break;
               case 2:
               case 5: v3 = 1.0f; break;
               case 4: v2 = 1.0f;
            }
         }
         else
         {
            v4 = src->f144;
            v3 = src->f14c;
            v2 = src->f148;
            v1 = src->f150;
         }
         l = c->primary;
         float ratio = 0.0f;
         if (0.0f < l->limit)
            ratio = l->amount / l->limit;
         int srcId;
         if (!src)
            srcId = -1;
         else
            srcId = src->id;
         sink->sub_40d7ec(&amt, srcId, v1, v2, v3, v4, ratio / (float)count, l->amount);
         l->amount = l->amount - amt;
         damage(l->target, src, amt, kind, 1);
      }
      if (src && 0.01f < src->f160)
         amt = amt / src->f160;
      part = amt + part;
      int r = damageRandom.getInt(c->links.size());
      while (0.0f < part)
      {
         int idx = 0;
         int n = c->counter;
         c->counter++;
         if (n != 0)
            idx = (c->counter + r) % (c->links.size() + 1);
         if (idx == 0)
         {
            float left = c->health - part;
            if (left <= 1.0f)
               left = 0.0f;
            if (left <= 0.0f)
            {
               part = part - c->health;
               c->health = 0;
               destroy(c);
               if (0.0f < part && c->linkedIndex != -1)
                  damage(parts[c->linkedIndex], src, part, kind, 1);
            }
            else
               c->health = c->health - part;
            if (!c->changed)
            {
               changedCount++;
               c->changed = true;
               return;
            }
            return;
         }
         Link *k = c->links[idx - 1];
         if (part < k->amount)
         {
            k->amount = k->amount - part;
            damage(k->target, src, part, kind, 1);
            return;
         }
         if (0.0f < k->amount)
         {
            float v = k->amount;
            k->amount = 0;
            damage(k->target, src, v, kind, 1);
            part = part - v;
         }
      }
   }
}

// 0x462954 (slot 3)
void Damage::repair(Component *c, float *amount, bool flag)
{
   if (!flag || c->tag != 0x49d80)
   {
      if (c->destroyed)
      {
         c->destroyed = false;
         repairedParts.push_back(c);
      }
      while (0.0f < *amount)
      {
         int n = c->counter;
         c->counter++;
         int m = c->links.size() + 1;
         int idx = n % m;
         if (idx == 0)
         {
            float room = c->maxHealth - c->health;
            if (*amount <= room)
            {
               c->health = *amount + c->health;
               *amount = 0.0f;
               changed = true;
               if (!c->changed)
               {
                  changedCount++;
                  c->changed = true;
                  return;
               }
               return;
            }
            if (room != 0.0f)
            {
               *amount = *amount - room;
               c->health = c->maxHealth;
               changed = true;
               if (!c->changed)
               {
                  changedCount++;
                  c->changed = true;
               }
            }
            if (c->linkedIndex != -1)
               repair(parts[c->linkedIndex], amount, flag);
            break;
         }
         Link *k = c->links[idx - 1];
         if (*amount <= k->limit - k->amount)
         {
            k->amount = *amount + k->amount;
            repair(k->target, amount, flag);
            return;
         }
         k->amount = k->limit;
         repair(k->target, amount, flag);
      }
      Link *p = c->primary;
      if (p)
      {
         float limit = p->limit;
         float amt = p->amount;
         if (limit - amt != 0.0f && !c->changed)
         {
            changedCount++;
            c->changed = true;
         }
         if (limit - amt < *amount)
         {
            p->amount = p->limit;
            repair(p->target, amount, flag);
         }
         else
         {
            p->amount = *amount + p->amount;
            repair(p->target, amount, flag);
         }
      }
   }
}

// 0x462b4c (slot 4): moves an amount from a part's armor link into the linked part's health
void Damage::transfer(Component *c, float amount)
{
   c->primary->amount -= amount;
   c->primary->target->health -= amount;
   if (!c->primary->target->changed)
   {
      changedCount++;
      c->primary->target->changed = true;
   }
   if (!c->changed)
   {
      changedCount++;
      c->changed = true;
   }
}

// 0x462b94: a hit on the shape of the profile with the given key (-1: the hit target's own key): damages the matching parts once each
bool Damage::applyHit(DamageHit *hit, int key, float amount)
{
   if (needsLink)
      resolve();
   destroyedParts.clear();
   int k;
   if (key == -1)
      k = hit->target->key;
   else
      k = key;
   TS::Shape *shape = 0;
   for (int j = 0; j < profiles.size(); j++)
      if (profiles[j].key == k)
      {
         if (profiles[j].owner)
            shape = profiles[j].owner->shape;
         break;
      }
   DamageSource *src = 0;
   if (0 < hit->count)
      src = (DamageSource *) Projectile::findDef(hit->count);   // 0x4487dc (was sub_4487dc, 2026-12-04)
   changed = false;
   int *used = new int[mainParts.size()];
   memset(used, 0, mainParts.size() * 4);
   for (int i = 0; i < hit->target->itemCount; i++)
   {
      int node = hit->target->items[i].node;
      if (shape)
         node = shape->fObjects[node].fNodeIndex;
      else
         node = -1;
      int *u = used;
      for (int j = 0; j < mainParts.size(); j++)
      {
         Component *c = mainParts[j];
         if (c->key == k && c->node == node && *u == 0)
         {
            *u = 1;
            while (c->destroyed)
            {
               if (c->linkedIndex == -1)
                  goto next;
               c = parts[c->linkedIndex];
            }
            {
               int n = hit->target->itemCount;
               if (n == 0)
                  n = 1;
               damage(c, src, amount, hit->kind, n);
            }
         }
      next:
         u++;
      }
   }
   delete[] used;
   return changed;
}

// 0x462d84: the id of the part that a hit on the profile's shape would reach (-1 if none)
int Damage::findPart(DamageHit *hit, int key)
{
   if (hit->target->itemCount != 0)
   {
      if (needsLink)
         resolve();
      if (key == -1)
         key = hit->target->key;
      TS::Shape *shape = 0;
      for (int i = 0; i < profiles.size(); i++)
         if (key == profiles[i].key)
         {
            if (profiles[i].owner)
               shape = profiles[i].owner->shape;
            break;
         }
      int node;
      if (!shape)
         node = -1;
      else
         node = shape->fObjects[hit->target->items[0].node].fNodeIndex;
      for (int i = 0; i < mainParts.size(); i++)
      {
         Component *c = mainParts[i];
         if (key == c->key && node == c->node)
            return c->id;
      }
   }
   return -1;
}


// 0x462e44: repairs (amount > 0) or damages (amount < 0) the main parts in turn; true when something changed
bool Damage::adjustAll(bool flag, float amount)
{
   if (needsLink)
      resolve();
   destroyedParts.clear();
   repairedParts.clear();
   int i = 0;
   changed = false;
   if (amount > 0.0f)
   {
      float rest = amount;
      while (rest > 0.0f && i < mainParts.size())
      {
         Component *c = mainParts[i++];
         repair(c, &rest, flag);
      }
      damageLastRepairRest = rest;
   }
   if (amount < 0.0f)
   {
      float each = fabs(amount) / mainParts.size();
      for (i = 0; i < mainParts.size(); i++)
         damage(mainParts[i], 0, each, 0, 1);
   }
   return changed;
}

// 0x462f20
void Damage::addProfile(int key, DamageShapeOwner *owner)
{
   profiles.increment();
   CollisionImageProfile &p = profiles.last();
   p.key = key;
   p.owner = owner;
   needsLink = true;
}

// 0x462f60
Damage::Damage()
{
   needsLink = true;
   lookupDirty = true;
   changedCount = 0;
   flag4 = false;
   flag5 = false;
   sink = 0;
}

// 0x462fd0
Damage::~Damage()
{
   while (parts.size() != 0)
   {
      Component *c = parts[parts.size() - 1];
      while (c->links.size() != 0)
      {
         delete c->links[c->links.size() - 1];
         c->links.decrement();
      }
      delete c->primary;
      delete c;
      parts.decrement();
   }
}

// 0x4630a8: the first material index used by the meshes attached to a node (-1 if none)
int firstNodeMaterial(TS::Shape *shape, int node)   // 0x4630a8, not static: esDamage_rk1.cpp calls it from another part (155th R19; name GUESS)
{
   int result = -1;
   for (int i = 0; i < shape->fObjects.size(); i++)
      if (shape->fObjects[i].fNodeIndex == node)
      {
         TS::CelAnimMesh *mesh = dynamic_cast<TS::CelAnimMesh *>(shape->fMeshes[shape->fObjects[i].fMeshIndex]);
         if (mesh)
            for (int f = 0; f < mesh->fFaces.size(); f++)
               if (result == -1)
                  result = mesh->fFaces[f].fMaterial;
      }
   return result;
}

// 0x463164: removes a part and everything that refers to it
void Damage::removePart(int id)
{
   Component *c = getPart(id);
   if (c->changed)
      changedCount--;
   for (int i = 0; i < parts.size(); i++)
      if (parts[i] == c)
      {
         ((Vector<void *> &)parts).erase(i);
         break;
      }
   if (c->kind < 0x37)
   {
      int i = 0;
      while (i < parts.size() && parts[i]->profileIndex != c->profileIndex)
         i++;
      if (i == parts.size())
      {
         profiles.erase(c->profileIndex);
         for (i = 0; i < parts.size(); i++)
            if (c->profileIndex < parts[i]->profileIndex)
               parts[i]->profileIndex--;
      }
      for (i = 0; i < mainParts.size(); i++)
         if (mainParts[i]->id == id)
         {
            ((Vector<void *> &)mainParts).erase(i);
            break;
         }
   }
   for (int i = 0; i < c->links.size(); i++)
      delete c->links[i];
   delete c;
   lookupDirty = true;
   needsLink = true;
   for (int i = 0; i < parts.size(); i++)
   {
      Component *p = parts[i];
      for (int j = 0; j < p->links.size(); j++)
         if (p->links[j]->target == c)
         {
            delete p->links[j];
            ((Vector<void *> &)p->links).erase(j);
            break;
         }
   }
}

// 0x463460: adds a prepared part (main parts also get their shape node and material)
void Damage::addPart(Component *c)
{
   if (c->kind < 0x37)
   {
      c->profileIndex = profiles.size() - 1;
      if (profiles[c->profileIndex].owner == 0)
         c->node = -1;
      else
      {
         TS::Shape *shape = profiles[c->profileIndex].owner->shape;
         c->node = shape->findNode(partNodeNames[c->kind]);
         c->material = firstNodeMaterial(shape, c->node);
      }
      mainParts.push_back(c);
   }
   if (c->health == 0.0f || c->maxHealth == 0.0f)
      c->destroyed = true;
   parts.push_back(c);
   onAdd(c);
   needsLink = true;
   lookupDirty = true;
}

// 0x463538: makes a part (armorOf >= 0: it is also an armor link of that part)
Damage::Component *Damage::addPart(int id, int kind, int tag, float health, int armorOf, int field8)   // order as esDamage.h (155th R18)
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
   if (-1 < armorOf)
   {
      Link *l = new Link;
      l->target = c;
      l->limit = health;
      l->amount = health;
      getPart(armorOf)->links.push_back(l);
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

// 0x46375c: builds the "contains" text of every part (the text is not used any further in retail)
void Damage::dumpContains(CMDConsole *con, SimManager *mgr)
{
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      char text[1024];
      char item[1024];
      const char *name = SimTagDictionary::getString(mgr, 0x1fc77);
      if (c->tag != -1)
         name = SimTagDictionary::getString(mgr, c->tag);
      else if (c->kind < 0x37)
         name = partNodeNames[c->kind];
      if (c->linkedId != -1)
      {
         Component *l = getPart(c->linkedId);
         if (l->tag != -1)
            name = SimTagDictionary::getString(mgr, l->tag);
         else if (l->kind < 0x37)
            name = partNodeNames[l->kind];
      }
      if (c->primary || 0 < c->links.size())
      {
         if (c->primary)
            strcpy(text, "   contains: armor");
         else
            strcpy(text, "   contains:");
         for (int j = 0; j < c->links.size(); j++)
         {
            Component *t = c->links[j]->target;
            const char *tn = SimTagDictionary::getString(mgr, 0x1fc77);
            if (t->tag != -1)
               tn = SimTagDictionary::getString(mgr, t->tag);
            else if (t->kind < 0x37)
               tn = partNodeNames[t->kind];
            sprintf(item, "%s , %s", text, tn);
            strcpy(text, item);
         }
      }
   }
}


// 0x4639d8: fills the four statics on first use (grey, yellow, red, black; flat shaded RGB, palette index 0xfd; names GUESSES)
static void initDamageMaterials()
{
   damageMaterial[0].fParams.fIndex = 0xfd;
   *(Int32 *)&damageMaterial[0].fParams.fRGB = 0x878787;
   damageMaterial[0].fParams.fFlags = 0x202;
   damageMaterial[1].fParams.fIndex = 0xfd;
   *(Int32 *)&damageMaterial[1].fParams.fRGB = 0xffff;
   damageMaterial[1].fParams.fFlags = 0x202;
   damageMaterial[2].fParams.fIndex = 0xfd;
   *(Int32 *)&damageMaterial[2].fParams.fRGB = 0xff;
   damageMaterial[2].fParams.fFlags = 0x202;
   damageMaterial[3].fParams.fIndex = 0xfd;
   *(Int32 *)&damageMaterial[3].fParams.fRGB = 0;
   damageMaterial[3].fParams.fFlags = 0x202;
   damageMaterialsReady = true;
}

// the shape's material of a part is replaced by one of the four statics (0x463920 / 0x46397c / 0x463d68)
static void paintPart(Damage::Component *c, DamageShapeOwner *o, int which)
{
   o->materials[c->material + o->materialBase] = damageMaterial[which];
   if (damageMaterial[which].fParams.fFlags & 2)
      o->materialsDirty = false;
}

// 0x463920 (slot 1): a part was added: it starts grey
void ESDamage::onAdd(Component *c)
{
   if (c->profileIndex != -1)
   {
      if (!damageMaterialsReady)
         initDamageMaterials();
      paintPart(c, profiles[c->profileIndex].owner, 0);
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
         paintPart(c, o, 3);
   }
}

// 0x463aac (slot 0)
void ESDamage::resolve()
{
   if (!flag4)
      for (int i = 0; i < parts.size(); i++)
         parts[i]->factor = 1.0f;
   linkedParts = 0;
   for (int i = 0; i < parts.size(); i++)
      if (parts[i]->primary)
         linkedParts++;
   Damage::resolve();
}

// 0x463b08
void ESDamage::build(bool a, bool b, Vector<LinkDef> *links, Vector<PartDef> *defs)
{
   flag4 = a;
   flag5 = b;
   for (int i = 0; i < defs->size(); i++)
   {
      PartDef *d = &(*defs)[i];
      if (flag4 || flag5 || d->kind < 0x37)
      {
         Component *c = new Component;
         c->kind = d->kind;
         c->id = d->id;
         c->linkedId = d->linkedId;
         c->linkedIndex = -1;
         c->tag = d->tag;
         c->maxHealth = d->health;
         c->health = d->health;
         addPart(c);
      }
   }
   for (int i = 0; i < links->size(); i++)
   {
      LinkDef *ld = &(*links)[i];
      if (flag4 || (flag5 && ld->part == 0x40))
      {
         Component *p = getPart(ld->part);
         Component *t = getPart(ld->armor);
         Link *l = new Link;
         l->target = p;
         l->limit = ld->factor * p->maxHealth;
         l->amount = l->limit;
         if (p->kind == 0x40)
            t->primary = l;
         else
            t->links.push_back(l);
         p->factor = ld->factor + p->factor;
      }
   }
}

// 0x463cfc (slot 6): sets a part's health from a byte fraction
void ESDamage::setHealth(Component *c, unsigned char v)
{
   if ((char)v == 0)
   {
      c->health = 0;
      if (!c->destroyed)
      {
         destroyedParts.push_back(c);
         c->destroyed = true;
      }
   }
   else
   {
      c->destroyed = false;
      c->health = (1.0L / 255.0L) * (long double)(v & 0xff) * (long double)c->maxHealth;
   }
}

// 0x463d68 (slot 7): sets the health and repaints the part by the health band it moved into
void ESDamage::setHealthColor(Component *c, unsigned char v, unsigned char other)
{
   float f0, f1, f2;
   if (c->material == -1)
      setHealth(c, v);
   else
   {
      Link *l = c->primary;
      if (!l)
      {
         f1 = 1.0f / c->maxHealth;
         f0 = c->health * f1;
      }
      else
      {
         f1 = 1.0f / (c->maxHealth + l->limit);
         f0 = (c->health + l->amount) * f1;
         l->amount = (1.0L / 255.0L) * (long double)other * (long double)c->primary->limit;
      }
      setHealth(c, v & 0xff);
      if (!c->primary)
         f2 = c->health;
      else
         f2 = c->health + c->primary->amount;
      f2 = f2 * f1;
      DamageShapeOwner *o = (DamageShapeOwner *)profiles[c->profileIndex].owner;
      if (o)
      {
         if (f0 <= f2)
         {
            if (f2 <= 0.66f || 0.66f < f0)
            {
               if (f2 <= 0.33f || 0.33f < f0)
               {
                  if (0.0f < f2 && f0 <= 0.0f)
                     paintPart(c, o, 2);
               }
               else
                  paintPart(c, o, 1);
            }
            else
               paintPart(c, o, 0);
         }
         else if (!c->destroyed || f0 <= 0.0f)
         {
            if (0.33f < f2 || f0 <= 0.33f)
            {
               if (f2 <= 0.66f && 0.66f < f0)
                  paintPart(c, o, 1);
            }
            else
               paintPart(c, o, 2);
         }
         else
            paintPart(c, o, 3);
      }
   }
}

// 0x46409c: writes a change update (every 200th time, or when most parts changed, a full one)
void ESDamage::packUpdate(BitStream *bs)
{
   if (needsLink)
      resolve();
   sendCount++;
   bool full = (sendCount % 200 == 0) || (parts.size() * 5 < changedCount * 5);
   if (!bs->writeFlag(full))
   {
      bs->writeInt(changedCount, 7);
      if (0 < changedCount)
         for (int i = 0; i < parts.size(); i++)
         {
            Component *c = parts[i];
            if (c->changed)
            {
               c->changed = false;
               bs->writeInt(c->id, 7);
               int v = (int)(c->health / c->maxHealth * 31.0f);
               if (v == 0 && !c->destroyed && 0.0f < c->health)
                  v = 1;
               bs->writeInt(v, 5);
               if (bs->writeFlag(c->primary != 0))
                  bs->writeInt((int)(c->primary->amount / c->primary->limit * 31.0f), 5);
            }
         }
   }
   else
   {
      sendCount = 1;
      bs->writeInt(parts.size(), 8);
      for (int i = 0; i < parts.size(); i++)
      {
         Component *c = parts[i];
         c->changed = false;
         int v = (int)(c->health / c->maxHealth * 31.0f);
         if (v == 0 && !c->destroyed && 0.0f < c->health)
            v = 1;
         bs->writeInt(v, 5);
         if (bs->writeFlag(c->primary != 0))
            bs->writeInt((int)(c->primary->amount / c->primary->limit * 31.0f), 5);
      }
   }
   changedCount = 0;
}

// 0x4642ac: reads what packUpdate wrote
void ESDamage::unpackUpdate(BitStream *bs)
{
   if (needsLink)
      resolve();
   destroyedParts.clear();
   if (bs->readFlag())
   {
      int n = bs->readInt(8);
      if (parts.size() == n)
      {
         for (int i = 0; i < parts.size(); i++)
         {
            Component *c = parts[i];
            int v = bs->readInt(5);
            float f = (1.0L / 31.0L) * v;
            if (bs->readFlag())
            {
               int a = bs->readInt(5);
               setHealthColor(c, (int)(f * 255.0f), (int)((1.0L / 31.0L) * a * 255.0f));
            }
            else
               setHealthColor(c, (int)(f * 255.0f), 0);
         }
      }
      else
         for (int i = 0; i < n; i++)
         {
            bs->readInt(5);
            if (bs->readFlag())
               bs->readInt(5);
         }
   }
   else
   {
      changedCount = bs->readInt(7);
      for (int i = 0; i < changedCount; i++)
      {
         int id = bs->readInt(7);
         Component *c = getPart(id);
         int v = bs->readInt(5);
         if (bs->readFlag())
         {
            int a = bs->readInt(5);
            if (c)
               setHealthColor(c, (int)((1.0L / 31.0L) * v * 255.0f), (int)((1.0L / 31.0L) * a * 255.0f));
         }
         else if (c)
            setHealthColor(c, (int)((1.0L / 31.0L) * v * 255.0f), 0);
      }
   }
}

// 0x4645b0 (GUESS 0.2): the health of every part (and armor) as bytes
DamageBytes ESDamage::packBytes()
{
   DamageBytes out(parts.size() + linkedParts);
   int n = 0;
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      out.bytes[n++] = (char)(int)(c->health / c->maxHealth * 255.0f);
      if (c->primary)
         out.bytes[n++] = (char)(int)(c->primary->amount / c->primary->limit * 255.0f);
   }
   return out;
}

inline DamageBytes::DamageBytes(int n) { bytes = new char[count = n]; }   // 0x463904 (out of line in retail; after its first use, see esDamage.h)

// 0x464630 (GUESS 0.2): applies the bytes of packBytes
void ESDamage::unpackBytes(DamageBytes *in)
{
   if (needsLink)
      resolve();
   destroyedParts.clear();
   int n = 0;
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      if (c->primary)
      {
         setHealthColor(c, (unsigned char)in->bytes[n], (unsigned char)in->bytes[n + 1]);
         n += 2;
      }
      else
         setHealthColor(c, (unsigned char)in->bytes[n++], 0);
   }
}

// 0x4646d0
void ESDamage::writeStates(BitStream *bs)
{
   bs->writeInt(computeStates(), mainParts.size() * 2);
}

// 0x4646f0
void ESDamage::readStates(BitStream *bs)
{
   setStates(bs->readInt(mainParts.size() * 2));
}

// 0x464710 (slot 8): sets the part states (2 bits each, last main part first) and updates the parts whose state changed
void ESDamage::setStates(unsigned s)
{
   unsigned old = states;
   if (old != s)
   {
      states = s;
      destroyedParts.clear();
      int i = mainParts.size();
      while (--i >= 0)
      {
         unsigned st = s & 3;
         if (st != (old & 3))
         {
            if (st == 0)
               setHealthColor(mainParts[i], 0, 0);
            else if (st == 1)
               setHealthColor(mainParts[i], 0x3f, 0);
            else if (st == 2)
               setHealthColor(mainParts[i], 0x7f, 0);
            else if (st == 3)
               setHealthColor(mainParts[i], 0xbf, 0);
         }
         s = s >> 2;
         old = old >> 2;
      }
   }
}

// 0x4647e4: the 2-bit state of every main part (0 destroyed, 1 under a third, 2 under two thirds, 3 healthy), first part highest
unsigned ESDamage::computeStates()
{
   unsigned result = 0;
   for (int i = 0; i < mainParts.size(); i++)
   {
      Component *c = mainParts[i];
      unsigned st;
      if (!c->destroyed)
      {
         float h = c->health;
         float m = c->maxHealth;
         Link *l = c->primary;
         if (l && sink && sink->rec)
         {
            h = l->amount + h;
            m = l->limit + m;
         }
         for (int j = 0; j < c->links.size(); j++)
         {
            Link *k = c->links[j];
            h = k->amount * 0.5f + h;
            m = k->limit * 0.5f + m;
         }
         if (0.33f < h / m)
         {
            if (0.66f < h / m)
               st = 3;
            else
               st = 2;
         }
         else
            st = 1;
      }
      else
         st = 0;
      result = st | (result << 2);
   }
   return result;
}
