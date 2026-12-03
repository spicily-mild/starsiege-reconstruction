// order 072 getVehicleHUDName, retail 0x4b5282, 200 B (Vehicle::sub_46fca4(-1) returns the name string, see PlayerManager.cpp:1679)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
   if (veh)
      return (const char *)veh->sub_46fca4(-1);
   return SimTagDictionary::getString(manager, 0x1fc77);
}
con->printf("GetVehicleHUDName( vehicleId );");
return SimTagDictionary::getString(manager, 0x1fc77);
