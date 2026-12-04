// order 141 getCurrentTargetID (id 154), retail 0x4ba50e, 222 B. Vehicle::unk604 (+0x604, an Obj604 = SimMovement) is the current target
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(atoi(argv[1])));
   if (veh && veh->unk604)
   {
      sprintf((char *)this + 0xe, "%d", veh->unk604->getId());
      return (char *)this + 0xe;
   }
   return "0";
}
globalConsole->printf("getCurrentTargetID(<Vehicle ID>);");
return "0";
