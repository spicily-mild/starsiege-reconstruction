// playerManager::vehicleIdToPlayerNum(vehicleId): retail 0x4b7144. The Vehicle with that id (findObject by id, cast); its owner manager id (+0x314,
// 0x800 = none) as "%d" ("0" for none). Not found: prints "vehicle id %d not found" on the global console and answers "0".
if (argc != 2)
{
   globalConsole->printf("playerManager::vehicleIdToPlayerNum(vehicleId)");
   sprintf((char *)this + 0xe, "0");
   return (char *)this + 0xe;
}
{
   Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
   if (!veh)
   {
      globalConsole->printf("vehicle id %d not found", atoi(argv[1]));
      sprintf((char *)this + 0xe, "0");
      return (char *)this + 0xe;
   }
   int owner = veh->controlType;
   if (owner == 0x800)
      sprintf((char *)this + 0xe, "0");
   else
      sprintf((char *)this + 0xe, "%d", owner);
}
return (char *)this + 0xe;
