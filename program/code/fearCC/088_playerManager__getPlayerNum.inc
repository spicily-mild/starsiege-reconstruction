// playerManager::getPlayerNum(index): retail 0x4b6f20. The id (+0) of the index-th client of the list at PlayerManager +0x468 as "%d"; "0" when out of range.
if (argc != 2)
{
   globalConsole->printf("playerManager::getPlayerNum(index)");
   break;
}
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   Vector<PlayerManager::PlayerRep *> *list = &p->clients;
   int index = atoi(argv[1]);
   if (index >= 0 && list->size() > index)
   {
      sprintf((char *)this + 0xe, "%d", (*list)[index]->id);
      return (char *)this + 0xe;
   }
   sprintf((char *)this + 0xe, "0");
}
return (char *)this + 0xe;
