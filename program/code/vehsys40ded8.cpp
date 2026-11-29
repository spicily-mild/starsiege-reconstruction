// Reconstruction (Starsiege-only; run vehsys40d5, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the system at Vehicle +0xaf8, component type 0x20).
// Retail 1.000 _TEXT 0x40ded8-0x40e1a4: the third of four files (see vehsys40d560.cpp). It opens (after the swapped helper A copy 0x40dec0,
// helperSet_40dec0.cpp) with the constructor of the object at Vehicle +0xaf8 (C0af8 of vehicle_p.h) and ends with the static pair 0x40e184/0x40e194
// (the Vector of 0xcc-byte records at BSS 0x71d400). No _DATA (float constants in code). 0x40e0f8 (not in the brief's list) is the lookup-or-create.
// C0af8's declared members (sub_40dee4, sub_40e028, sub_40e084) are defined as C0af8's through the overlay C0af8Mem (vehsys40d5_p.h); the four
// out-of-line tests of the HUD callers (0x40df28 ...) are members of the overlay until the headers owner moves them. All names GUESSES.
#include "vehicle_p.h"
#include "vehsys40d5_p.h"

static VectorPtr<C0Rec *> c0Recs;                        // BSS 0x71d400 (static pair 0x40e184 / 0x40e194)

C0af8Mem::C0af8Mem()                                     // 0x40ded8
{
   rec = 0;
   def = 0;
}

char C0af8::sub_40dee4()                                 // 0x40dee4 (vehicle_p.h; GUESS 0.1)
{
   // (the overlay is spelled out each time: a local pointer changes the register use)
   return ((C0af8Mem *) this)->usable() && ((C0af8Mem *) this)->def->f1c * ((C0af8Mem *) this)->scale > ((C0af8Mem *) this)->rec->f0c8;
}

bool C0af8Mem::sub_40df28()                              // 0x40df28
{
   return usable() && def->f1c * scale > rec->f0bc;
}

bool C0af8Mem::sub_40df6c()                              // 0x40df6c
{
   return usable() && def->f1c * scale > rec->f0c0;
}

bool C0af8Mem::sub_40dfb0()                              // 0x40dfb0
{
   return usable() && def->f1c * scale > rec->f0c4;
}

float C0af8Mem::sub_40dff4()                             // 0x40dff4
{
   if (rec == 0 || def == 0 || def->dead)
      return 0.0f;
   return def->f1c * scale * rec->f0b8;
}

float C0af8::sub_40e028()                                // 0x40e028 (vehicle_p.h; GUESS 0.1): a blend of 0.2 and 0.6 by the strength
{
   C0af8Mem *m = (C0af8Mem *) this;
   if (m->rec == 0 || m->def == 0 || m->def->dead)
      return 0.6f;
   float x = m->def->f1c * m->scale * m->rec->f0b4;
   return x * 0.2f + (1.0f - x) * 0.6f;
}

void C0af8::sub_40e084(int id, int extra)                // 0x40e084 (vehicle_p.h; GUESS 0.1: setData; `extra` is a C0Def pointer, int there)
{
   C0af8Mem *m = (C0af8Mem *) this;
   m->rec = 0;
   m->def = 0;
   m->scale = 0.0f;
   for (int i = 0; i < c0Recs.size(); i++)
      if (id == c0Recs[i]->id)
      {
         m->rec = c0Recs[i];
         m->def = (C0Def *) extra;
         if (m->def && m->def->f18 > 0.01f)
            m->scale = 1.0f / m->def->f18;
         return;
      }
}

C0Rec *findC0Rec(int id)                                 // 0x40e0f8 (GUESS 0.2)
{
   for (int i = 0; i < c0Recs.size(); i++)
      if (id == c0Recs[i]->id)
         return c0Recs[i];
   C0Rec *r = new C0Rec;
   c0Recs.push_back(r);
   return r;
}
