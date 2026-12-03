// playerManager::getPlayer(index): retail 0x4b6e09. The name of the index-th entry of the PlayerManager's client list (+0x468) copied into the return
// buffer; an index out of range returns "" (jump to the common exit).
if (argc != 2)
{
   globalConsole->printf("playerManager::getPlayer(index)");
   break;
}
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   Vector<PlayerManager::PlayerRep *> *list = &p->clients;
   int index = atoi(argv[1]);
   if (index < 0 || list->size() <= index)
      break;
   strcpy((char *)this + 0xe, (*list)[index]->name);
}
return (char *)this + 0xe;
