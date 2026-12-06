// Reconstruction (retail 1.000), Starsiege-only: first drafts of six functions in retail 0x54ca0c-0x54dfc4 (see sensor_w15_p.h for the
// bounds evidence: two units, each following a swapped helper set; the six are the largest never-written ones). Names GUESSES.
// sources.py DeltaTimer: Tribes timer.cpp (DeltaTimer, in recon/core). ShieldEffectList / Sensor: recon only.
#include "sensor_w15_p.h"

extern VectorPtr<EnergyHost *> list74b830;   // 0x74b830 (hosts, 0xc4 B objects made by 0x54d0e0; defined by this file's static init 0x54d234)
extern VectorPtr<EnergySource *> list74b840;     // 0x74b840 (looked up by 0x54d16c)
extern VectorPtr<EnergyHost *> list74bc4c;   // 0x74bc4c (the sensor's own table, 0x54df94)
extern Random rnd74b850;                    // 0x74b850 (seed 0x8377, 0x54df94)
extern bool gFlag_74d85c;   // 0x74d85c (PlayerManager files; SaveGame flag16f0)

template <class T> inline const T &maxOf(const T &a, const T &b) { return a > b ? a : b; }

template <class T> inline const T &minOf(const T &a, const T &b) { return a < b ? a : b; }

inline bool levelMoved(float a, float b)   // GUESS 0.1: an inline of the 1999 headers (retail copies both arguments)
{
   float d = a - b;
   bool small = d * d < 1e-12f;
   return !small;
}

// 0x54cbf0 (GUESS 0.2): per-frame distribution of the energy among the registered uses; returns whether the level moved
bool ShieldEffectList::sub_54cbf0(float dt)
{
   bool ok;
   if (ref == 0 || (src != 0 && src->off20 != 0))
   {
      active = 0;
      return false;
   }
   timer.update(dt);
   float budget = sub_54cb44() * level;
   if (active)
   {
      float extra;
      if (src != 0)
         extra = src->f1c * ratio;
      else
         extra = 0.0f;
      budget = ref->f_b4 * dt * 0.5f * (1.0f + extra) + budget;
   }
   if (uses.size() != 0)
   {
      float total = 0.0f;
      EnergyUse *e;
      for (e = uses.begin(); e != uses.end(); e++)
      {
         if (e->max == 0.0f)
            total = e->rate * dt + total;
         else if (*e->current < e->max)
         {
            float a = e->max - *e->current;
            float b = e->rate * dt;
            total = minOf(b, a) + total;
         }
      }
      float scale;
      if (total > budget)
      {
         scale = budget / total;
         ok = false;
      }
      else
      {
         scale = 1.0f;
         ok = true;
      }
      for (e = uses.begin(); e != uses.end(); e++)
      {
         if (e->max == 0.0f || *e->current < e->max)
         {
            float x = e->rate * dt * scale;
            if (e->max != 0.0f && e->max < x + *e->current)
               x = e->max - *e->current;
            budget -= x;
            *e->current = x + *e->current;
            if (e->flag != 0)
               *e->flag = ok;
         }
      }
   }
   budget = budget / sub_54cb44();
   float lo = 0.0f, hi = 1.0f;
   budget = maxOf(lo, minOf(hi, budget));
   ok = levelMoved(budget, level);
   level = budget;
   return ok;
}

// 0x54d06c (GUESS 0.2): binds the registry to the energy source with id `a` (b: the source object)
void ShieldEffectList::sub_54d06c(int a, int b)
{
   ref = 0;
   src = 0;
   ratio = 0.0f;
   for (int i = 0; i < list74b830.size(); i++)
   {
      if (a == list74b830[i]->id)
      {
         ref = list74b830[i];
         src = (EnergySource *)b;
         if (src != 0 && src->f18 > 0.0f)
            ratio = 1.0f / src->f18;
      }
   }
}

// 0x54de90 (GUESS 0.2): re-times the sensor sweep from its source
void Sensor::sub_54de90()
{
   if (ref != 0)
   {
      float v = 0.0f;
      if (src3c != 0)
         v = src3c->f1c * (float)count40;
      float lo = 0.1f;
      v = maxOf(v, lo);
      float per = ref->f_b4 / v;
      timer.set(per, true, 0.0f);
      f0c = 1.0f / per;
   }
}

// 0x6e720c gTeam6e720c, sortKeyA/B, hostileTo and blipCompare 0x54d448: moved to sensor_w15_p1.cpp (exact, swapped; 189th).
extern unsigned char gTeam6e720c;

inline bool hasBits(unsigned f, unsigned m) { return (f & m) != 0; }   // GUESS 0.1: the 1999 headers' bit test (retail makes the bool)

// 0x54d6d0 (GUESS 0.2): the detection roll for one contact: the sensor mode's weights, summed over the contact's signature flags,
// scaled by the contact's signature and the distance; 1 or more always picks it up, 0 never, between by chance (Random 0x74b850)
bool Sensor::sub_54d6d0(SensorQuery *q, Point3F *delta, float dist)
{
   if (ref == 0)
      return false;
   SensorMode *m = &ref->modes[on];
   float sum = 0.0f;
   if (!gFlag_74d85c && hasBits(q->flags, 0x400))
      return true;
   unsigned f = q->flags;
   if (hasBits(f, 1)) sum = m->w[0] + sum;
   if (hasBits(f, 2)) sum = m->w[1] + sum;
   if (hasBits(f, 4)) sum = m->w[2] + sum;
   if (hasBits(f, 8)) sum = m->w[3] + sum;
   if (hasBits(f, 0x10)) sum = m->w[4] + sum;
   if (hasBits(f, 0x20)) sum = m->w[5] + sum;
   if (hasBits(f, 0x40)) sum = m->w[6] + sum;
   if (hasBits(f, 0x100)) sum = m->w[8] + sum;
   if (hasBits(f, 0x80)) sum = m->w[7] * q->g10 + sum;
   if (hasBits(f, 0x200)) sum = m->w[9] * q->g14 + sum;
   float v = q->sig * (m->base + sum) * (1000.0f / (dist + 0.001));
   if (v < 1.0f)
   {
      if (0.0f < v)
         return (float)rnd74b850.getInt() * 2.3283064365386963e-10f <= v;
      return false;
   }
   return true;
}
