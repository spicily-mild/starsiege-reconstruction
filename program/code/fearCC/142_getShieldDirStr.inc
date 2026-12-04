// order 142 getShieldDirStr (id 155), retail 0x4ba5ec, 212 B. BLOCKED on a header request: ShieldState (vehicle_p.h, Vehicle +0xa04) lacks
// cc_int: enabled with a local stand-in for ShieldState::getFocus (0x465840, header request: it is not in vehicle_p.h's ShieldState)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(atoi(argv[1])));
   if (veh)
   {
      sprintf((char *)this + 0xe, "%f", veh->sub0a04.getFocus());   // retail: eax = &veh->sub0a04, result as a double
      return (char *)this + 0xe;
   }
   return "0.0";
}
globalConsole->printf("getShieldDirStr(<Vehicle ID>);");
return "0.0";
