// Reconstruction (Starsiege-only; run filec40eec8, 2026-11-29). Second part of the file at retail 0x40eec8-0x40f14c (see filec40eec8.cpp): setData
// 0x40f000 (C0ae4::sub_40f000) and the static pair 0x40f12c/0x40f13c (BSS 0x71e034). Separate TU because vehicle_p.h (C0ae4, Obj9c8) and esDamage.h
// (the first part) cannot be included together. All names GUESSES.
#include "vehicle_p.h"
#include "filec40eec8_p.h"

static VectorPtr<AeRec *> aeRecs;                          // BSS 0x71e034 (static pair 0x40f12c / 0x40f13c)

void C0ae4::sub_40f000(int id, int extra, Obj9c8 *o)       // 0x40f000 (vehicle_p.h; GUESS 0.1: setData; `extra` is an AeDef pointer, int there)
{
   C0ae4Mem *m = (C0ae4Mem *) this;
   m->rec = 0;
   m->def = 0;
   for (int i = 0; i < aeRecs.size(); i++)
      if (id == aeRecs[i]->id)
      {
         m->rec = aeRecs[i];
         m->def = (AeDef *) extra;
         if (m->def != 0 && m->def->f18 > 0.0f)
            m->scale = 1.0f / m->def->f18;
         else
            m->scale = 1.0f;
         o->add(&m->key, &m->flag, 0.0f, m->rec->f0b8);
         return;
      }
}

AeRec *findAeRec(int id)                                   // 0x40f0a0 (GUESS 0.2; not in the brief's list: the literals 0x40f098 end 4 bytes before it)
{
   for (int i = 0; i < aeRecs.size(); i++)
      if (id == aeRecs[i]->id)
         return aeRecs[i];
   AeRec *r = new AeRec;
   aeRecs.push_back(r);
   return r;
}
