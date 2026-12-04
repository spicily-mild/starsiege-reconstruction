// written (dc01 2026-12-03), retail 0x414a41, 846 B. newTank(id, techBase): like newHerc for TankDefinition; current tank (+0x1c) and vehicle (+0x40, vectors +0x44..+0x50).
// Data scripts: newTank(id, "A|C|H|X"). Fields +0x1a0/+0x1a4/+0x19c are the tankSound/tankSlide defaults (-1, 0, 1.0).
{
   int defId = atoi(argv[1]);
   VehicleDefinition *found = findVehicleDefinition(defId);
   TankDefinitionD *tank;
   if (!found)
   {
      tank = new TankDefinitionD;
      ((VehicleF *)tank)->id = defId;
      ((VehicleF *)tank)->techBase = 7;
      switch (argv[2][0])
      {
         case 'C': case 'c': ((VehicleF *)tank)->techBase = 1; break;
         case 'H': case 'h': ((VehicleF *)tank)->techBase = 2; break;
         case 'X': case 'x': ((VehicleF *)tank)->techBase = 4; break;
         case 'A': case 'a': ((VehicleF *)tank)->techBase = 7; break;
      }
      ((VehicleF *)tank)->w6c = 1;
      tankDefs.push_back(tank);
      vehicleDefs.push_back(tank);
      for (int i = 0; i < 12; i++)
         ((VehicleF *)tank)->defaultWeapons[i] = 0;
      for (int j = 0; j < 12; j++)
         ((VehicleF *)tank)->defaultMountables[j] = 0;
      ((TankF *)tank)->sound = -1;
      ((TankF *)tank)->soundFlag = false;
      ((TankF *)tank)->slide = 1.0f;
      ((VehicleF *)tank)->alwaysFiery = false;
      ((VehicleF *)tank)->explosionImpulse = 0;
   }
   else
   {
      tank = dynamic_cast<TankDefinitionD *>(found);
      if (!tank)
         break;
   }
   F(this)->curTank = (TankF *)tank;
   F(this)->curVehicle = (VehicleF *)tank;
   F(this)->curVehicleMount = &tank->hardPoints;
   F(this)->curVehicleHard = &tank->mounts;
   F(this)->curVehicleV4c = &tank->components;
   F(this)->curVehicleV50 = &tank->configs;
}
break;
