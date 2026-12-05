// order 103 setHostile, retail 0x4b7b74, 582 B (stand-ins sub_419414 = team bit of a name, clearHostility 0x419608, setHostility 0x41963c: teamHost_p1.cpp)
// NEEDS (header request): SimMessageEvent via simEv.h; names of locals GUESS 0.3. The text strings are from retail: "setHostilities: unknown team" in the first message.
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   globalConsole->printf("setHostile: only in server");
   break;
}
if (argc < 2)
{
   globalConsole->printf("setTeamHostility colorInQuestion hostileColor1 ... hostileColorN");
   break;
}
{
   BYTE team = sub_419414(argv[1], manager);
   if (!team)
   {
      globalConsole->printf("setHostilities: unknown team \"%s\"", argv[1]);
      break;
   }
   clearHostility(team);
   for (int i = 2; i < argc; i++)
   {
      BYTE other = sub_419414(argv[i], manager);
      if (!other)
         globalConsole->printf("setTeamHostility: unknown team \"%s\"", argv[i]);
      else
         setHostility(team, other, 1);
   }
   PlayerManager *p = findPlayerManager(manager);
   SimMessageEvent *ev = new SimMessageEvent;
   ev->message = 10;
   ((SimObject *)p)->postCurrentEvent(ev);   // retail: virtual slot 0x54 = SimObject::postCurrentEvent (PlayerManager.h eventTarget note)
}
break;
