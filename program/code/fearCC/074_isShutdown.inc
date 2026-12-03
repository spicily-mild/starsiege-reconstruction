// order 074 isShutdown, retail 0x4b54d5, 149 B (Vehicle::powered +0x9d0)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(argv[1]));
   if (veh && !veh->powered)
      return "true";
}
else
   con->printf("isShutdown( vehicle );");
return "false";
