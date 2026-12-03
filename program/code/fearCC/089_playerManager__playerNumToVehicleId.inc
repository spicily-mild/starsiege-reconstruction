// playerManager::playerNumToVehicleId(playerNum): retail 0x4b703b. findClient(playerNum)->playerObj (PlayerRep +0xbc, a Vehicle) id (+0x3c) as "%d", else "".
// The usage branch prints on the global console and answers "0".
if (argc != 2)
{
   globalConsole->printf("playerManager::playerNumToVehicleId(playerNum)");
   sprintf((char *)this + 0xe, "0");
   return (char *)this + 0xe;
}
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   PlayerManager::PlayerRep *rep = p->findClient(atoi(argv[1]));
   if (rep && rep->playerObj)
      sprintf((char *)this + 0xe, "%d", rep->playerObj->getId());
   else
      ((char *)this)[0xe] = 0;
}
return (char *)this + 0xe;
