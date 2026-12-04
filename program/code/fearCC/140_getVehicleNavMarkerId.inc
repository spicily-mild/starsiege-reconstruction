// order 140 getVehicleNavMarkerId (id 147), retail 0x4ba430, 222 B. The marker's id is read at +0x3c (SimObject::id, as the marker is a SimObject; see 139)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(atoi(argv[1])));
   if (veh && veh->markerB1c)
   {
      sprintf((char *)this + 0xe, "%d", ((SimObject *)veh->markerB1c)->getId());
      return (char *)this + 0xe;
   }
   return "0";
}
globalConsole->printf("getVehicleNavMarkerId(<Vehicle ID>);");
return "false";
