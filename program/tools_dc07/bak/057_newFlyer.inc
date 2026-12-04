// written (dc01 2026-12-03), retail 0x415296, 787 B. newFlyer(id): FlyerDefinition (580 B, vtable 0x6b6fe8), tech base 7, w6c = 2, list 0x71e4a4; current flyer (+0x20).
{
   int defId = atoi(argv[1]);
   VehicleDefinition *found = findVehicleDefinition(defId);
   FlyerDefinitionD *flyer;
   if (!found)
   {
      flyer = new FlyerDefinitionD;
      ((VehicleF *)flyer)->id = defId;
      ((VehicleF *)flyer)->techBase = 7;
      ((VehicleF *)flyer)->w6c = 2;
      flyerDefs.push_back(flyer);
      vehicleDefs.push_back(flyer);
      for (int i = 0; i < 12; i++)
         ((VehicleF *)flyer)->defaultWeapons[i] = 0;
      for (int j = 0; j < 12; j++)
         ((VehicleF *)flyer)->defaultMountables[j] = 0;
      ((FlyerF *)flyer)->w1fc = 0;
      ((FlyerF *)flyer)->w200 = 0;
      ((FlyerF *)flyer)->w204 = 0;
      ((FlyerF *)flyer)->w208 = 0;
      ((FlyerF *)flyer)->w1c8 = 0;
      ((FlyerF *)flyer)->b188 = false;
      ((FlyerF *)flyer)->b1a8 = false;
      ((VehicleF *)flyer)->alwaysFiery = false;
      ((VehicleF *)flyer)->explosionImpulse = 0;
   }
   else
   {
      flyer = dynamic_cast<FlyerDefinitionD *>(found);
      if (!flyer)
         break;
   }
   F(this)->curFlyer = (FlyerF *)flyer;
   F(this)->curVehicle = (VehicleF *)flyer;
   F(this)->curVehicleMount = &flyer->hardPoints;
   F(this)->curVehicleHard = &flyer->mounts;
   F(this)->curVehicleV4c = &flyer->components;
   F(this)->curVehicleV50 = &flyer->configs;
}
break;
