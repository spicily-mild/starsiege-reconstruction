// order 070 getTeamKills, retail 0x4b4fd0, 345 B (sum of PlayerRep::kills +0xa8 over the clients of one team mask; the failure return is "0")
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (argc != 2 || !p)
   {
      con->printf("getTeamKills( id );");
      return "0";
   }
   int team = atoi(argv[1]);
   Vector<PlayerManager::PlayerRep *> list(p->clients);
   int total = 0;
   for (int i = 0; i < list.size(); i++)
      if (list[i]->team == team)
         total += list[i]->kills;
   sprintf((char *)this + 0xe, "%d", total);
   return (char *)this + 0xe;
}
