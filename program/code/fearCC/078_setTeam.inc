// setTeam( id/name, team ): retail 0x4b5d86 (Tribes c_setTeam is a different, shorter command). Server only ("focus server first"). team = side code of the
// name (sub_419414, cc01 declaration). The object is found by id (atoi > 0) or by name; then by class: Vehicle (its PlayerRep's team byte, Vehicle +0x428,
// mask 2, sub_4692dc), StaticShape (virtual slot 66, +0x108, called with the team: setQueryId(char) in staticShape_p.h is a GUESS name, retail passes a
// full dword), ESNavMarker (setNavType(sub_4194f0(team))). All failures and the nav marker case return "False".
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("focus server first");
   break;
}
if (argc != 3)
{
   con->printf("setTeam( id/name, team );");
   return "False";
}
{
   int team = sub_419414(argv[2], manager);
   int id = 0;
   id = atoi(argv[1]);
   SimObject *obj;
   if (id > 0)
      obj = manager->findObject(id);
   else
      obj = manager->findObject(argv[1]);
   Vehicle *veh = dynamic_cast<Vehicle *>(obj);
   if (veh)
   {
      PlayerManager *tpm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
      PlayerManager::PlayerRep *rep = tpm->findClient(veh);
      if (rep)
      {
         rep->team = team;
         tpm->sendPlayerInfo(rep);
      }
      veh->setTeam(team);
      veh->sub_4692dc();
      break;
   }
   StaticShape *shape = dynamic_cast<StaticShape *>(obj);
   if (shape)
   {
      shape->setQueryId(team);
      break;
   }
   ESNavMarker *marker = dynamic_cast<ESNavMarker *>(obj);
   if (marker)
      marker->setNavType(sub_4194f0(team));
}
return "False";
