// order 075 isCloaked, retail 0x4b556a, 202 B (name lookup in the SERVER manager [ebp-0x14], virtual findObject(const char *) slot 0x6c; flag byte +0x5d4 bit 0x20 through the inline double test)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(argv[1]));
   if (veh)
   {
      if (veh->isFlag5d4_20())
         return "true";
      return "false";
   }
   con->printf("isCloaked: cannot locate vehicle %s", argv[1]);
}
else
   con->printf("isCloaked(<Vehicle ID>);");
return "false";
