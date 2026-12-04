// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source): the ShieldState file, retail 0x465474-0x466f1c (33 functions,
// code only: the file has no string literals and no initialised data; its floating constants sit in _TEXT after each function).
// Bounds (evidence): the file ends with the static constructor 0x466ec8 / destructor 0x466ef4 of the three global lists 0x71f434,
// 0x71f444, 0x71f454 (what 0x466b74, 0x466c84 and 0x466dc8 search by id); veh10's note for Vehicle file A places the start of
// that file at 0x466f1c (small members of classes embedded in Vehicle, then the Vehicle constructor 0x4670f8, which constructs
// the embedded ESDamage and sets the vtables: that is why the brief listed 0x4670f8 and 0x4679ec as ESDamage/Vehicle vtable
// users; they are NOT part of this file). The start 0x465474 is the constructor of ShieldState (nothing before it uses this
// class; 0x46516c is a Damage vtable slot and the type-descriptor block before 0x465474 belongs to the ES shape file).
// The names are GUESSES (see shieldState.h).
// STATUS (matcher shield, 2026-11-23): 35 of 38 functions of this draft are EXACT (funcdiff, raw bytes at the swaps address); aimAt (0x465564),
// hit (0x4658a4) and tick (0x465e34) are `functional` (funcdiff -S: identical after normalisation; two rounds done, the permuter found nothing):
//   aimAt: the temp copy of the by-value float argument of m_invsqrtf sits at [esp+0xc] in retail and [esp+0x10] here, `inv` the other way round.
//   hit:   retail copies local.y through eax, we use edx (register choice only).
//   tick:  retail has the two floats of the Point2F argument copy (the Point2F(float,float) constructor's parameters) at [ebp-0x10]/[ebp-0x14]
//          and the Point2F at [ebp-0x1c]; we have them the other way round.
// Swapped parts (mkparts.py in recon/program/tools_shield/ cuts them from this draft): p1 465474, p2 465630, p4 465738, p5 465bf0, p6 466168,
// p9 466800, p11 4669cc. Exact but blocked by the call names of swapped Vehicle files (the callers say Sub0a04::sub_4656d4 / sub_465704 /
// sub_466680 and PackBuf::sub_466950): p3 4656d4 (getCapacity, setLevel), p8 466680 (packRecord), p10 466950 (ShieldUpdate::write).
// New function starts the function list misses: 0x465774 (getFocusParams), 0x466bf8 / 0x466cf8 / 0x466e3c (find-or-create of the three
// definition lists; their objects are new(0xc4) / new(0xb8) / new(0xb8) with only +0x24 = 0 and +0xb0 = 1 stored).
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include "code/projectile_rd.h"   // Projectile::findDef (was sub_4487dc, 2026-12-04)
#include <math.h>

struct ShieldHitSource { char pad[0x154]; float f154; float f158; float f15c; };
// was ShieldHitSource *sub_4487dc(int id);   // 0x4487dc (stand-in, 2026-12-04; now Projectile::findDef, code/projectile_rd.h)

// the three lists the static initialiser at the end builds (0x71f434 / 0x71f444 / 0x71f454); filled by the find-or-create functions
VectorPtr<ShieldDefinition *> shieldDefinitions;                      // 0x71f434 (the dat plugin 0x4188d4 sets its fields)
VectorPtr<ShieldModulatorDefinition *> shieldModulatorDefinitions;    // 0x71f444
VectorPtr<ShieldAmplifierDefinition *> shieldAmplifierDefinitions;    // 0x71f454

// 0x465474
ShieldState::ShieldState()
{
   def = 0;
   active = true;
   wantActive = true;
   full = false;
   dirtyLevel = dirtyFocus = dirtyRotation = false;
   wantTracking = pendingFocus = pendingRotation = false;
   predFocusSet = predRotSet = -1.0f;   // the constants at 0x4654f8 / 0x4654fc
   predFocusAdj = predRotAdj = 0.0f;
   target = 0;
   effect = 0;
   rotation = 0;
   level = 0;
   part = 0;
   lastPartValue = 0;
   setFocus(0);
}

// 0x465500 (GUESS 0.4: stores the heading and wraps it into 0..2pi)
void ShieldState::setRotation(float angle)
{
   dirtyRotation = true;
   rotation = angle;
   rotation -= (int)(rotation * (1.0 / M_2PI)) * M_2PI;
}

// 0x465548
void ShieldState::adjustRotation(float delta)
{
   setRotation(rotation + delta);
}

// 0x465560
float ShieldState::getRotation()
{
   return rotation;
}

// 0x465564 (GUESS 0.3: turns the shield toward a direction in the vehicle's plane; no direction = straight ahead)
void ShieldState::aimAt(Point2F *dir)
{
   dirtyRotation = true;
   float lenSq = dir->x * dir->x + dir->y * dir->y;
   if (lenSq < 0.01f)
      rotation = 0;
   else
   {
      Point2F n = *dir;
      float inv;
      inv = m_invsqrtf(lenSq);
      n.x *= inv;
      n.y *= inv;
      Point2F p;
      p.x = n.y;
      p.y = -n.x;
      rotation = atan2(p.y, p.x);
      if (rotation < 0)
         rotation += 6.2831853f;
   }
}

// 0x465630 (GUESS 0.3: the unit vector of the current heading, x negated)
void ShieldState::getAimVector(Point2F *out)
{
   m_sincos(rotation, &out->x, &out->y);
   out->x = -1.0f * out->x;
}

// 0x46565c (GUESS 0.3: the charge as a fraction 0..1 (+0.4 of a unit), 0 when disabled)
float ShieldState::getLevelFraction()
{
   if (!def || (part && part->disabled))
      return 0.0f;
   if (level == 0.0f)
      return 0.0f;
   float one = 1.0f;
   float v = (level + 0.4f) / def->chargeLimit;
   return min(one, v);
}

// 0x4656d4 (GUESS 0.3: the capacity the part currently allows)
float ShieldState::getCapacity()
{
   if (!def)
      return 0.0f;
   if (!part)
      return 1.0f;
   return part->current * partScale * def->chargeLimit;
}

// 0x465704
void ShieldState::setLevel(float v)
{
   dirtyLevel = true;
   float cap = getCapacity();
   level = min(v, cap);
}

// 0x465738
void ShieldState::setFocusParams(float b, float a)
{
   dirtyFocus = true;
   focusB = b;
   focusA = a;
   focusScale = 4.0f / ((1.0f - focusA) * (1.0f + focusB));
}

// 0x465774 (a start the function list misses)
void ShieldState::getFocusParams(float *b, float *a)
{
   *b = focusB;
   *a = focusA;
}

// 0x465784
void ShieldState::setFocusStep(int step, int steps)
{
   if (step >= steps)
      step = steps - 1;
   if (step < 0)
      step = 0;
   setFocus((float)step / (float)(steps - 1));
}

// 0x4657bc
int ShieldState::focusStep(int steps)
{
   float k = 1.0f - focusB;
   return (int)((steps - 1) * k + 0.05f);
}

// 0x4657f4
void ShieldState::adjustFocusStep(int delta, int steps)
{
   setFocusStep(focusStep(steps) + delta, steps);
}

// 0x465818
void ShieldState::setFocus(float t)
{
   float b = 1.0f - t;
   setFocusParams(b, -1.0f);
}

// 0x465840
float ShieldState::getFocus()
{
   return 1.0f - focusB;
}

// 0x465850
void ShieldState::adjustFocus(float delta)
{
   delta += getFocus();
   if (delta < 0.0f)
      delta = 0;
   else if (delta > 1.0f)
      delta = 1.0f;
   setFocus(delta);
}

// 0x4658a4 (GUESS 0.3: a hit on the vehicle: with a modulator the hit's direction in the vehicle frame is compared with the heading of
// the shield, and the part of the hit the shield covers goes to absorb; returns what gets through)
float ShieldState::hit(ShieldHit *h, TMat3F *xf)
{
   dirtyLevel = true;
   if (!mod.def)
      return absorb(h, 1.0f);
   RMat3F inv = *xf;
   inv.inverse();
   Point3F local;
   m_mul(h->position, inv, &local);
   Point2F dir;
   dir.x = local.x;
   dir.y = local.y;
   float lenSq = dir.x * dir.x + dir.y * dir.y;
   if (lenSq < 0.1f)
      return absorb(h, 1.0f);
   float invLen = m_invsqrtf(lenSq);
   dir.x *= invLen;
   dir.y *= invLen;
   Point2F aim;
   getAimVector(&aim);
   float c = -m_dot(dir, aim);
   if (c < focusA)
      return h->amount;
   c = (c - focusA) / (1.0f - focusA);
   float arg = (1.0f - c) * focusB + c;
   return absorb(h, arg);
}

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
      ShieldHitSource *src = (ShieldHitSource *)Projectile::findDef(h->count);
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

// 0x465e34 (GUESS 0.3: the per-tick step: aims at the tracked object, drains an inactive shield and keeps the effect state)
void ShieldState::tick(TMat3F *xf, float dt)
{
   if (!def || (part && part->disabled))
   {
      if (active)
         setActive(false);
      return;
   }
   if (part && part->current != lastPartValue)
   {
      setActive(false);
      setActive(true);
      lastPartValue = part->current;
   }
   if (tracking && target && target->p)
   {
      Point3F rel = *(Point3F *)((char *)target->p + 0xbc);
      Point3F out;
      rel -= xf->p;
      RMat3F inv = *xf;
      inv.inverse();
      m_mul(rel, inv, &out);
      Point2F d(out.x, out.y);
      aimAt(&d);
   }
   if (!active && level > 0.0f && dt > 0.00001f)
   {
      level = level - (def->chargeLimit * dt) / def->decayTime;
      if (level < 0.0f)
         level = 0;
   }
   if (0.15f * def->chargeLimit < level)
      full = true;
   if (active && !justSwitched)
      setActive(false);
}

// 0x466168
void ShieldState::onAction(const SimActionEvent *ev, bool server)
{
   if (server)
      applyAction(ev);
   else
      predictAction(ev);
}

// 0x466178 (client mirror of applyAction: remembers the requested change until packRecord sends it)
void ShieldState::predictAction(const SimActionEvent *ev)
{
   if (def == 0)
      return;
   int action = ev->action;
   if (action == IDACTION_SHIELD || mod.def)
   {
      switch (action)
      {
      case IDACTION_SHIELD:
         wantActive = !wantActive;
         return;
      case IDACTION_SHIELD_TRACK:
         wantTracking = !wantTracking;
         pendingRotation = false;
         predRotSet = -1.0f;
         predRotAdj = 0.0f;
         return;
      case IDACTION_SHIELD_FOCUS_ADJ:
         pendingFocus = true;
         predFocusAdj = ev->fValue + predFocusAdj;
         return;
      case IDACTION_SHIELD_FOCUS_SET:
         pendingFocus = true;
         predFocusAdj = 0.0f;
         predFocusSet = ev->fValue;
         return;
      case IDACTION_SHIELD_ROTATION_ADJ:
         wantTracking = false;
         pendingRotation = true;
         predRotAdj = ev->fValue + predRotAdj;
         return;
      case IDACTION_SHIELD_ROTATION_SET:
         wantTracking = false;
         pendingRotation = true;
         predRotAdj = 0.0f;
         predRotSet = ev->fValue;
      }
   }
}

// 0x466238 (server side of the shield actions)
void ShieldState::applyAction(const SimActionEvent *ev)
{
   if (def == 0)
      return;
   int action = ev->action;
   if (action == IDACTION_SHIELD || mod.def)
   {
      switch (action)
      {
      case IDACTION_SHIELD:
         setActive(!active);
         return;
      case IDACTION_SHIELD_TRACK:
         {
            bool toggled = !tracking;
            if (target)
               tracking = toggled;
            else
               tracking = false;
         }
         return;
      case IDACTION_SHIELD_FOCUS_ADJ:
         adjustFocus(ev->fValue);
         return;
      case IDACTION_SHIELD_FOCUS_SET:
         setFocus(ev->fValue);
         return;
      case IDACTION_SHIELD_ROTATION_ADJ:
         adjustRotation(M_2PI * ev->fValue);
         return;
      case IDACTION_SHIELD_ROTATION_SET:
         setRotation(M_2PI * ev->fValue);
      }
   }
}

// 0x4662f8 (net state out: GUESS 0.4)
void ShieldState::pack(BitStream *s, int focusBits, int levelBits, int rotationBits)
{
   if (s->writeFlag(active && def) && (focusBits || rotationBits))
   {
      s->writeFlag(tracking);
      if (focusBits)
         if (s->writeFlag(dirtyFocus))
            s->writeInt(focusStep(1 << focusBits), focusBits);
      if (rotationBits)
         if (s->writeFlag(dirtyRotation))
            s->writeInt((int)(getRotation() * (1.0L / M_2PI) * (1 << rotationBits) + 0.01f), rotationBits);
   }
   if (levelBits)
   {
      if (s->writeFlag(dirtyLevel && def))
         s->writeInt((int)(level / def->chargeLimit * ((1 << levelBits) - 1)), levelBits);
   }
   dirtyLevel = false;
   dirtyFocus = false;
   dirtyRotation = false;
}

// 0x466438 (net state in)
void ShieldState::unpack(BitStream *s, int focusBits, int levelBits, int rotationBits)
{
   bool on = s->readFlag();
   setActive(on);
   if (on && (focusBits || rotationBits))
   {
      bool wasTracking = tracking;
      bool tr = s->readFlag();
      bool t = tr;
      if (target)
         tracking = t;
      else
         tracking = false;
      if (focusBits)
         if (s->readFlag())
         {
            setFocusStep(s->readInt(focusBits), 1 << focusBits);
         }
      if (rotationBits)
         if (s->readFlag())
         {
            float r = s->readInt(rotationBits) * M_2PI / (1 << rotationBits);
            if (!tr || !wasTracking)
               setRotation(r);
         }
   }
   if (levelBits)
      if (s->readFlag())
      {
         float v = (float)s->readInt(levelBits) / (float)((1 << levelBits) - 1);
         if (def)
            setLevel(def->chargeLimit * v);
      }
}

// 0x466680 (GUESS 0.3: fills the 16-byte record of the requested changes; the client sends it)
void ShieldState::packRecord(ShieldUpdate *out, int focusBits, int levelBits, int rotationBits)
{
   out->wantActive = wantActive;
   out->wantTracking = wantTracking;
   out->hasFocus = pendingFocus && focusBits;
   out->hasRotation = pendingRotation && rotationBits;
   if (focusBits && out->hasFocus)
   {
      out->focusSigned = predFocusSet < 0.0f;
      if (out->focusSigned)
      {
         out->focus = (int)((1 << focusBits) * predFocusAdj);
         out->focus += 1 << (focusBits - 1);
      }
      else
         out->focus = (int)((predFocusSet + predFocusAdj) * (1 << focusBits));
      if (out->focus < 0)
         out->focus = 0;
      else
      {
         int top = (1 << focusBits) - 1;
         if (top < out->focus)
            out->focus = top;
      }
      pendingFocus = false;
      predFocusSet = -1.0f;
      predFocusAdj = 0.0f;
   }
   if (rotationBits && out->hasRotation)
   {
      out->rotationSigned = predRotSet < 0.0f;
      if (out->rotationSigned)
         out->rotation = (int)((1 << rotationBits) * predRotAdj + 0.01f);
      else
         out->rotation = (int)((predRotSet + predRotAdj) * (1 << rotationBits) + 0.01f);
      pendingRotation = false;
      predRotSet = -1.0f;
      predRotAdj = 0.0f;
   }
}

// 0x466800 (the server applies a received record)
void ShieldState::applyRecord(ShieldUpdate *rec, int focusBits, int levelBits, int rotationBits)
{
   setActive(rec->wantActive);
   if (mod.def)
   {
      if (mod.power() >= 0.5f)
      {
         if (active)
         {
            bool t = rec->wantTracking;
            if (target)
               tracking = t;
            else
               tracking = false;
         }
         else
         {
            if (target)
               tracking = false;
            else
               tracking = false;
         }
         if (focusBits && rec->hasFocus && active)
         {
            if (rec->focusSigned)
               adjustFocusStep(rec->focus - (1 << (focusBits - 1)), 1 << focusBits);
            else
               setFocusStep(rec->focus, 1 << focusBits);
         }
         if (rotationBits && rec->hasRotation && active)
         {
            if (rec->rotationSigned)
               adjustRotation((rec->rotation * M_2PI) / (1 << rotationBits));
            else
               setRotation((rec->rotation * M_2PI) / (1 << rotationBits));
         }
      }
   }
}

// 0x466950
void ShieldUpdate::write(BitStream *stream, int focusBits, int levelBits, int rotationBits)
{
   stream->writeFlag(wantActive);
   stream->writeFlag(wantTracking);
   if (focusBits)
      if (stream->writeFlag(hasFocus))
      {
         stream->writeFlag(focusSigned);
         stream->writeInt(focus, focusBits);
      }
   if (rotationBits)
      if (stream->writeFlag(hasRotation))
      {
         stream->writeFlag(rotationSigned);
         stream->writeInt(rotation, rotationBits);
      }
}

// 0x4669cc
void ShieldUpdate::read(BitStream *stream, int focusBits, int levelBits, int rotationBits)
{
   wantActive = stream->readFlag();
   wantTracking = stream->readFlag();
   if (focusBits)
   {
      if (hasFocus = stream->readFlag())
      {
         focusSigned = stream->readFlag();
         focus = stream->readInt(focusBits);
      }
   }
   if (rotationBits)
   {
      if (hasRotation = stream->readFlag())
      {
         rotationSigned = stream->readFlag();
         rotation = stream->readInt(rotationBits);
      }
   }
}

// 0x466b74 (looks the definition up by id in the list 0x71f434 and binds the generator part)
void ShieldState::initialise(int id, ShieldPart *p)
{
   def = 0;
   part = 0;
   partScale = 0;
   for (int i = 0; i < shieldDefinitions.size(); i++)
      if (id == shieldDefinitions[i]->id)
      {
         def = shieldDefinitions[i];
         part = p;
         if (part && part->maximum > 0.0f)
            partScale = 1.0f / part->maximum;
      }
   active = false;
   if (effect)
      effect->remove(&level);
}

// 0x466bf8 (GUESS 0.3: the definition with this id; a new one, with the constructor's defaults, is appended when there is none)
ShieldDefinition *findShieldDefinition(int id)
{
   int i;
   for (i = 0; i < shieldDefinitions.size(); i++)
      if (id == shieldDefinitions[i]->id)
         return shieldDefinitions[i];
   ShieldDefinition *d = new ShieldDefinition;
   shieldDefinitions.push_back(d);
   return d;
}

// 0x466c84
void ShieldModulatorState::initialise(int id, ShieldComponentPart *p)
{
   def = 0;
   int i;
   for (i = 0; i < shieldModulatorDefinitions.size(); i++)
      if (id == shieldModulatorDefinitions[i]->id)
         break;
   if (i != shieldModulatorDefinitions.size())
   {
      def = shieldModulatorDefinitions[i];
      part = p;
      if (part && part->maximum > 0.0f)
         scale = 1.0f / part->maximum;
   }
}

// 0x466cf8
ShieldModulatorDefinition *findShieldModulatorDefinition(int id)
{
   int i;
   for (i = 0; i < shieldModulatorDefinitions.size(); i++)
      if (id == shieldModulatorDefinitions[i]->id)
         return shieldModulatorDefinitions[i];
   ShieldModulatorDefinition *d = new ShieldModulatorDefinition;
   shieldModulatorDefinitions.push_back(d);
   return d;
}

// 0x466d84 (GUESS 0.3: the strength factor of the amplifier, 1 without one)
float ShieldAmplifierState::factor()
{
   if (!def)
      return 1.0f;
   return (part ? part->current * scale : 0.0f) * (def->f0b4 - 1.0f) + 1.0f;
}

// 0x466dc8
void ShieldAmplifierState::initialise(int id, ShieldComponentPart *p)
{
   def = 0;
   int i;
   for (i = 0; i < shieldAmplifierDefinitions.size(); i++)
      if (id == shieldAmplifierDefinitions[i]->id)
         break;
   if (i != shieldAmplifierDefinitions.size())
   {
      def = shieldAmplifierDefinitions[i];
      part = p;
      if (part && part->maximum > 0.0f)
         scale = 1.0f / part->maximum;
   }
}

// 0x466e3c
ShieldAmplifierDefinition *findShieldAmplifierDefinition(int id)
{
   int i;
   for (i = 0; i < shieldAmplifierDefinitions.size(); i++)
      if (id == shieldAmplifierDefinitions[i]->id)
         return shieldAmplifierDefinitions[i];
   ShieldAmplifierDefinition *d = new ShieldAmplifierDefinition;
   shieldAmplifierDefinitions.push_back(d);
   return d;
}
