// order 058 getDeaths (id 41), retail 0x4b4359, 371 B. Locals GUESSES (0.2). id < 0xc00: a client id (findClient(int)); else the Vehicle with that object id
// (findClient(SimObject *), cast typeid 0x40246c -> 0x40764c, Vehicle). Retail copies argv[1] into a frame temporary before atoi: the argument of an
// inline helper in the 1999 source (not reproducible in a case body; the spill hunks of the score are that).
{
   PlayerManager *playerMgr = findPlayerManager(manager);
   if (argc != 2)   // fc_int2: retail tests only argc here
   {
      con->printf("getDeaths( id );");
      return "0";
   }
   int objId = atoi(argv[1]);
   PlayerManager::PlayerRep *rep;
   if (objId < 0xc00)
      rep = playerMgr->findClient(objId);
   else
      {
      Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(objId));   // fc_int2: retail stores the cast result in a frame temp
      rep = playerMgr->findClient(veh);
   }
   if (!rep)
      return "0";
   sprintf((char *)this + 0xe, "%d", rep->deaths);
   return (char *)this + 0xe;
}
