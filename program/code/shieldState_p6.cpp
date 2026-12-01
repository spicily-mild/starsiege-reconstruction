// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 6 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466168-0x466680.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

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
