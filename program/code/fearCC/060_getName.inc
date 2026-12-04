// order 060 getName (id 43), retail 0x4b4635, 363 B. Locals GUESSES (0.2). As getKills, but the failure answer is the tag string 0x1fc77 (IDSTR_UNKNOWN,
// as PlayerManager_wpmj.cpp) and the result is rep->name (+4).
{
   PlayerManager *playerMgr = findPlayerManager(manager);
   if (argc != 2 || !playerMgr)
   {
      con->printf("getName( id );");
      return SimTagDictionary::getString(manager, 0x1fc77);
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
      return SimTagDictionary::getString(manager, 0x1fc77);
   return rep->name;
}
