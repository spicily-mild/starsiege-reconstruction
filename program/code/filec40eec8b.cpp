// Reconstruction (Starsiege-only; run filec40eec8, 2026-11-29). Second part of the file at retail 0x40eec8-0x40f14c (see filec40eec8.cpp): setData
// 0x40f000 (C0ae4::sub_40f000) and the static pair 0x40f12c/0x40f13c (BSS 0x71e034). Separate TU because vehicle_p.h (C0ae4, Obj9c8) and esDamage.h
// (the first part) cannot be included together. The class is vehicle_p.h RepairModState (was C0ae4 through the overlay C0ae4Mem of filec40eec8_p.h;
// headers109 2026-11-29), its record mountable_p.h RepairModDefinition (was AeRec), `def` the Damage::Component (was AeDef). All names GUESSES.
#include "vehicle_p.h"

VectorPtr<RepairModDefinition *> aeRecs;                          // BSS 0x71e034 (static pair 0x40f12c / 0x40f13c) (external, not static: ~DatPlugin 0x4188d4 clears it, 2026-11-29)

void RepairModState::sub_40f000(int id, int extra, Obj9c8 *o)       // 0x40f000 (vehicle_p.h; GUESS 0.1: setData; `extra` is a Damage::Component pointer, int there)
{
   RepairModState *m = this;
   m->rec = 0;
   m->def = 0;
   for (int i = 0; i < aeRecs.size(); i++)
      if (id == aeRecs[i]->id)
      {
         m->rec = aeRecs[i];
         m->def = (Damage::Component *) extra;
         if (m->def != 0 && m->def->maxHealth > 0.0f)
            m->scale = 1.0f / m->def->maxHealth;
         else
            m->scale = 1.0f;
         o->add(&m->key, &m->flag, 0.0f, m->rec->f0b8);
         return;
      }
}

RepairModDefinition *findRepairModDefinition(int id)       // 0x40f0a0 (GUESS 0.2; was findAeRec; not in the brief's list: the literals 0x40f098 end 4 bytes before it)
{
   for (int i = 0; i < aeRecs.size(); i++)
      if (id == aeRecs[i]->id)
         return aeRecs[i];
   RepairModDefinition *r = new RepairModDefinition;
   aeRecs.push_back(r);
   return r;
}
