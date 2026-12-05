// order 065 getTeam, retail 0x4b4aaa, 575 B (same id split as getSquad; objects are looked up in the SERVER manager [ebp-0x14])
{
   PlayerManager *p = findPlayerManager(manager);
   if (argc != 2 || !p)
   {
      con->printf("getTeam( id );");
      return "Neutral";
   }
   int objId = atoi(argv[1]);
   PlayerManager::PlayerRep *rep;
   if (objId < 0xc00)
      rep = p->findClient(objId);
   else
   {
      SimObject *obj = serverManager->findObject(objId);
      Vehicle *veh = dynamic_cast<Vehicle *>(obj);
      if (veh)
         return getTeamName((BYTE)veh->unk428, serverManager);
      StaticShape *shape = dynamic_cast<StaticShape *>(obj);
      if (shape)
         return getTeamName(shape->queryId, serverManager);
      if (!obj)
         con->printf("GetTeam: Object %i does not exist");   // retail pushes no argument for the %i (developer slip, add esp 8)
      else
         con->printf("GetTeam: Object %i of type %x is not a vehicle or staticshape", objId, obj->getType());
      return "Neutral";
   }
   if (!rep || !rep->team)
      return "Neutral";
   return getTeamName(rep->team, manager);
}
