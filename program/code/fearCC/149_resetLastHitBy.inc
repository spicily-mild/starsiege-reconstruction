// order 149 resetLastHitBy (id 153), retail 0x4bab04, 166 B. Vehicle::attackerId (+0x634, GUESS 0.3 in vehicle_p.h: the id of whoever damaged the vehicle last) is cleared
{
   if (argc != 2)
   {
      globalConsole->printf("resetLastHitBy(vehicleId);");
      break;
   }
   Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
   if (veh)
      veh->attackerId = 0;
   break;
}
