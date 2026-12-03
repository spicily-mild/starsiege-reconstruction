// order 071 getTeamDeaths, retail 0x4b5129, 345 B (as getTeamKills with deaths +0xac; retail's usage text is "getTeamKills( id );", a copy-and-paste slip kept as is)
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
         total += list[i]->deaths;
   sprintf((char *)this + 0xe, "%d", total);
   return (char *)this + 0xe;
}
