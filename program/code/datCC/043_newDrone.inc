// written (dc01 2026-12-03), retail 0x41474c, 757 B. newDrone(id): a TankDefinition (same class and list as newTank) marked flag0c=1 / pilotable=0, no tech base; current tank (+0x1c).
// Name newDrone from DatPlugin::init (the command), meaning of +0xc/+0xd GUESS 0.3.
{
   int defId = atoi(argv[1]);
   VehicleDefinition *found = findVehicleDefinition(defId);
   TankDefinitionD *tank;
   if (!found)
   {
      tank = new TankDefinitionD;
      ((VehicleF *)tank)->flag0c = true;
      ((VehicleF *)tank)->pilotable = false;
      ((VehicleF *)tank)->id = defId;
      ((VehicleF *)tank)->flag17c = false;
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
