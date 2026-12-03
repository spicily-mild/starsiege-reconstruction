// order 029 damage (id 18), retail 0x4b14e6, 254 B: for every Vehicle of the manager (SimSetIterator, out-of-line as in retail) with
// flags5d8 bit 1 set, Damage::dump(con, vehicle->manager) on the Vehicle +0x234 object (esDamage.h Damage::dump, 0x463648).
// NOT CALLED YET: vehicle_p.h's struct Damage/ESDamage has no dump and esDamage.h's Damage clashes with it; SimObject::manager is private: header request.
{
   for (SimSetIterator it(manager); *it; ++it)
   {
      Vehicle *veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->flags5d8.test(1))
      {
         // veh->obj234.dump(con, veh->manager);
      }
   }
   break;
}
