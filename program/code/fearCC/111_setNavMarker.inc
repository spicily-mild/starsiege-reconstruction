// order 111 setNavMarker, retail 0x4b892b, 774 B. Typeids: ESNavMarker 0x48974c, Vehicle 0x40764c (retail RTTI table). GUESS names 0.3 (nm, pmx, rep).
if (argc != 3 && argc != 4)
{
   globalConsole->printf("setNavMarker(markerId,active)");
   break;
}
{
   ESNavMarker *nm = dynamic_cast<ESNavMarker *>(manager->findObject(argv[1]));
   if (!nm)
   {
      globalConsole->printf("setNavMarker: not a nav marker");
      break;
   }
   char c = argv[2][0];
   nm->setEnabled(c == '1' || c == 't' || c == 'T');
   if (argc == 4)
   {
      PlayerManager *pmx = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
      if (argv[3][0] == '-' && pmx->clients.begin() != pmx->clients.end())
      {
         for (PlayerRep **it = pmx->clients.begin(); it != pmx->clients.end(); it++)
            ESNavMarkerEvent::post(manager, nm, (int *)*it, nm->enabled);
         break;
      }
      PlayerRep *rep = 0;
      int n = atoi(argv[3]);
      if (pmx)
      {
         if (n < 0xc00)
            rep = pmx->findClient(n);
         else
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(n));
            if (veh)
               rep = pmx->findClient((SimObject *)veh);
         }
      }
      if (rep)
         ESNavMarkerEvent::post(manager, nm, (int *)rep, nm->enabled);
   }
}
break;
