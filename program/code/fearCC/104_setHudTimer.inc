// order 104 setHudTimer, retail 0x4b7dba, 715 B (HudTimerEvent: simGuiHudTimerEvent.h; names of locals GUESS 0.3)
// HudTimerEvent's inline default ctor is in simGuiHudTimerEvent.h already (155th C6); fc_dump: loop is a for (retail jumps to the test), not a do-while; address 0x275 = PlayerManagerId
if (argc != 5 && argc != 6)
{
   globalConsole->printf("setHudTimer: elapse direction header timerSet [playerId]");
   break;
}
{
   PlayerManager *p = findPlayerManager(manager);
   Vector<PlayerManager::PlayerRep *> &clients = p->clients;
   bool single = argc == 6;
   int id;
   if (single)
      id = atoi(argv[5]);
   for (int i = 0; i < clients.size(); i++)
   {
      if (!single)
         id = clients[i]->id;
      HudTimerEvent *ev = new HudTimerEvent;
      ev->seconds = atof(argv[1]);
      switch (argv[2][0])
      {
         case '+': case '1': case 'U': case 'u':
            ev->countUp = 1;
            break;
         case '-': case 'D': case 'd':
            ev->countUp = -1;
            break;
         default:
            ev->countUp = 1;
      }
      strcpy(ev->label, argv[3]);
      int len = strlen(argv[4]);
      ev->slot = 0;
      for (int k = 0; k < len; k++)
      {
         switch (argv[4][k])
         {
            case '1': ev->slot |= 1; break;
            case '2': ev->slot |= 2; break;
            case '3': ev->slot |= 4; break;
            case 'A': case 'a': ev->slot = 7; break;
         }
      }
      ev->address.set(0x275, id);
      manager->postCurrentEvent(ev);
      if (single)
         break;
   }
}
break;
