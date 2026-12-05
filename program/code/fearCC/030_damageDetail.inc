// order 030 damageDetail (id 19), retail 0x4b15e4, 254 B: for every Vehicle of the manager (SimSetIterator, out-of-line as in retail) with
// flags5d8 bit 1 set, Damage::dumpContains(con, vehicle->manager) on the Vehicle +0x234 object (esDamage.h Damage::dumpContains, 0x46375c).
// fc_dump: called through a STAND-IN free function (register convention eax=this, edx=con, ecx=mgr = Damage::dumpContains 0x46375c; the mangled name is wrong until the
// header request 'vehicle_p.h Damage view: add void dumpContains(CMDConsole *, SimManager *)' is done). WAS: NOT CALLED YET: vehicle_p.h's struct Damage/ESDamage has no dumpContains and esDamage.h's Damage clashes with it; SimObject::manager is private: header request.
// fearcc5_A: same missing *it slot as damage (case 18), same variants tried.
{
   extern void dmg_dumpContains(Damage *d, CMDConsole *c, SimManager *m);   // STAND-IN 0x46375c
   for (SimSetIterator it(manager); *it; ++it)
   {
      Vehicle *veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->isFlagged())
      {
         CMDConsole *c = con;   // retail copies con into a slot (by-value parameter), as in damage
         dmg_dumpContains(&veh->obj234, c, veh->getManager());
         break;   // retail jumps to the iterator destructor after the first flagged vehicle (0x4b1595 jmp)
      }
   }
   break;
}
