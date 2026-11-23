// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 6 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466680-0x466f1c.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// the three lists the static initialiser at the end builds (0x71f434 / 0x71f444 / 0x71f454); filled by the find-or-create functions
VectorPtr<ShieldDefinition *> shieldDefinitions;                      // 0x71f434 (the dat plugin 0x4188d4 sets its fields)
VectorPtr<ShieldModulatorDefinition *> shieldModulatorDefinitions;    // 0x71f444
VectorPtr<ShieldAmplifierDefinition *> shieldAmplifierDefinitions;    // 0x71f454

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
