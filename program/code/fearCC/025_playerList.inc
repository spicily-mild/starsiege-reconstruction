// order 025 players, retail 0x4b12c5, 126 B
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (p)
      p->listPlayers();
   else
      con->printf("no player manager");
}
break;
