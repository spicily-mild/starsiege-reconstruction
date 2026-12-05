// order 029 damage (id 18), retail 0x4b14e6, 254 B: for every Vehicle of the manager (SimSetIterator, out-of-line as in retail) with
// flags5d8 bit 1 set, Damage::dump(con, vehicle->manager) on the Vehicle +0x234 object (esDamage.h Damage::dump, 0x463648).
// fc_dump: called through a STAND-IN free function (register convention eax=this, edx=con, ecx=mgr = Damage::dump 0x463648; the mangled name is wrong until the
// header request 'vehicle_p.h Damage view: add void dump(CMDConsole *, SimManager *)' is done). WAS: NOT CALLED YET: vehicle_p.h's struct Damage/ESDamage has no dump and esDamage.h's Damage clashes with it; SimObject::manager is private: header request.
// fearcc5_A: what retail has and we lack is a frame slot for *it ([ebp-0x15c]); ours keeps it in ebx. Tried (no change): veh declared outside the loop / at switch scope,
// SimObject *o = *it (kept in eax, not stored), a static by-value helper VehCast::of(SimObject *), assignment form as in editWG. Stop rule.
{
   extern void dmg_dump(Damage *d, CMDConsole *c, SimManager *m);   // STAND-IN 0x463648
   for (SimSetIterator it(manager); *it; ++it)
   {
      // frame round (2026-12-04): retail keeps *it in a slot ([ebp-0x15c]) across the cast; a named SimObject *o = *it did not make the slot (2 rounds, stop rule)
      Vehicle *veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->isFlagged())
      {
         CMDConsole *c = con;   // retail copies con into [ebp-0x160] (by-value parameter of the dump call)
         dmg_dump(&veh->obj234, c, veh->getManager());
         break;   // retail jumps to the iterator destructor after the first flagged vehicle (0x4b1595 jmp)
      }
   }
   break;
}
