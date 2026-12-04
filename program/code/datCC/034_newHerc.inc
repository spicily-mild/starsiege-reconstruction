// written (dc_skel 2026-12-03; DRAFT, DIFF: the four Vector constructors of the new definition are not reproduced), retail 0x414038, 833 B
// newHerc(id, techBase): finds or creates the HercDefinition `id` and makes it the current vehicle definition (+0x18, +0x40) with its hard-point /
// mount vectors (+0x44, +0x48, +0x4c, +0x50). The twins newTank (846 B), newDrone (757 B) and newFlyer (787 B) differ in the class, its fields and the list.
{
   int defId = atoi(argv[1]);
   VehicleDefinition *found = findVehicleDefinition(defId);
   HercDefinitionD *herc;
   if (!found)
   {
      herc = new HercDefinitionD;
      ((VehicleF *)herc)->id = defId;
      ((VehicleF *)herc)->techBase = 7;
      switch (argv[2][0])
      {
         case 'A': case 'a': ((VehicleF *)herc)->techBase = 7; break;
         case 'C': case 'c': ((VehicleF *)herc)->techBase = 1; break;
         case 'H': case 'h': ((VehicleF *)herc)->techBase = 2; break;
         case 'X': case 'x': ((VehicleF *)herc)->techBase = 4; break;
      }
      ((VehicleF *)herc)->w6c = 0;
      hercDefs.push_back(herc);
      vehicleDefs.push_back(herc);
      for (int i = 0; i < 12; i++)
         ((VehicleF *)herc)->defaultWeapons[i] = 0;
      for (int j = 0; j < 12; j++)
         ((VehicleF *)herc)->defaultMountables[j] = 0;
      ((VehicleF *)herc)->alwaysFiery = false;
      ((VehicleF *)herc)->explosionImpulse = 0;
      ((HercF *)herc)->footprint = ((VehicleF *)herc)->techBase == 2 ? 0x55d20 : 0x55d22;
   }
   else
   {
      herc = dynamic_cast<HercDefinitionD *>(found);
      if (!herc)
         break;
   }
   F(this)->curHerc = (HercF *)herc;
   F(this)->curVehicle = (VehicleF *)herc;
   F(this)->curVehicleMount = &herc->hardPoints;
   F(this)->curVehicleHard = &herc->mounts;
   F(this)->curVehicleV4c = &herc->components;      // +0x4c = def + 0x138
   F(this)->curVehicleV50 = &herc->configs;         // +0x50 = def + 0x148
}
break;
