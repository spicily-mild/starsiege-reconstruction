// getConnection(playerNum): retail 0x4b7294. Server only. The connection string (PlayerRep +0x44, address) of findClient(playerNum), "" if none.
if (argc != 2 || SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   globalConsole->printf("getConnection(playerNum) only on server");
   break;
}
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   PlayerManager::PlayerRep *rep = p->findClient(atoi(argv[1]));
   if (rep)
      strcpy((char *)this + 0xe, rep->address);
   else
      ((char *)this)[0xe] = 0;
}
return (char *)this + 0xe;
