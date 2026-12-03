// order 104 setHudTimer, retail 0x4b7dba, 715 B (HudTimerEvent: simGuiHudTimerEvent.h; names of locals GUESS 0.3)
// NEEDS: HudTimerEvent default constructor (retail inlines: type 0x46a, slot = 7, label[0] = 0) = header request; address 0x275 = PlayerManagerId
if (argc != 5 && argc != 6)
{
   globalConsole->printf("setHudTimer: elapse direction header timerSet [playerId]");
   break;
}
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   Vector<PlayerManager::PlayerRep *> &clients = p->clients;
   bool single = argc == 6;
   int id;
   int i = 0;
   if (single)
      id = atoi(argv[5]);
   do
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
      ev->slot = 0;
      for (int k = 0; k < (int)strlen(argv[4]); k++)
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
      i++;
   } while (i < clients.size());
}
break;
