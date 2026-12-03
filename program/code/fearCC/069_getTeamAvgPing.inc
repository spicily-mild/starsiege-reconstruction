// order 069 getTeamAvgPing, retail 0x4b4e37, 409 B (copies the client Vector (0x423500 = Vector copy ctor, 0x4234b4 = dtor) and averages ping +0xb4 of the clients of one team mask)
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (argc != 2 || !p)
   {
      con->printf("getTeamAvgPing( id );");
      return SimTagDictionary::getString(manager, 0x1fc77);
   }
   int team = atoi(argv[1]);
   Vector<PlayerManager::PlayerRep *> list(p->clients);
   float total = 0;
   int count = 0;
   for (int i = 0; i < list.size(); i++)
      if (list[i]->team == team)
      {
         count++;
         total += list[i]->ping;
      }
   if (count)
      total /= count;
   sprintf((char *)this + 0xe, "%.1f", total);
   return (char *)this + 0xe;
}
