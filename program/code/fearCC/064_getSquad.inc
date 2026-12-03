// order 064 getSquad, retail 0x4b493f, 363 B (a client id below 0xc00 is a player id, above it an object: the Vehicle's client; reads PlayerRep::squad +0x64)
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (argc != 2 || !p)
   {
      con->printf("getSquad( id );");
      return SimTagDictionary::getString(manager, 0x1fc77);
   }
   int objId = atoi(argv[1]);
   PlayerManager::PlayerRep *rep;
   if (objId < 0xc00)
      rep = p->findClient(objId);
   else
      rep = p->findClient(dynamic_cast<Vehicle *>(manager->findObject(objId)));
   if (!rep)
      return SimTagDictionary::getString(manager, 0x1fc77);
   return rep->squad;
}
