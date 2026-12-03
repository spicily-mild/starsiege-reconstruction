// order 030 damageDetail (id 19), retail 0x4b15e4, 254 B: for every Vehicle of the manager (SimSetIterator, out-of-line as in retail) with
// flags5d8 bit 1 set, Damage::dumpContains(con, vehicle->manager) on the Vehicle +0x234 object (esDamage.h Damage::dumpContains, 0x46375c).
// NOT CALLED YET: vehicle_p.h's struct Damage/ESDamage has no dumpContains and esDamage.h's Damage clashes with it; SimObject::manager is private: header request.
{
   for (SimSetIterator it(manager); *it; ++it)
   {
      Vehicle *veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->flags5d8.test(1))
      {
         // veh->obj234.dumpContains(con, veh->manager);
      }
   }
   break;
}
