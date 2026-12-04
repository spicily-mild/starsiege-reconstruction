// order 029 damage (id 18), retail 0x4b14e6, 254 B: for every Vehicle of the manager (SimSetIterator, out-of-line as in retail) with
// flags5d8 bit 1 set, Damage::dump(con, vehicle->manager) on the Vehicle +0x234 object (esDamage.h Damage::dump, 0x463648).
// fc_dump: called through a STAND-IN free function (register convention eax=this, edx=con, ecx=mgr = Damage::dump 0x463648; the mangled name is wrong until the
// header request 'vehicle_p.h Damage view: add void dump(CMDConsole *, SimManager *)' is done). WAS: NOT CALLED YET: vehicle_p.h's struct Damage/ESDamage has no dump and esDamage.h's Damage clashes with it; SimObject::manager is private: header request.
{
   extern void dmg_dump(Damage *d, CMDConsole *c, SimManager *m);   // STAND-IN 0x463648
   for (SimSetIterator it(manager); *it; ++it)
   {
      Vehicle *veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->isFlagged())
      {
         dmg_dump(&veh->obj234, con, veh->getManager());
      }
   }
   break;
}
