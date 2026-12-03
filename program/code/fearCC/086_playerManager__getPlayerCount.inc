// order 086 playerManager::getPlayerCount (name from retail 0x4b6d83: GUESS 0.2; init id 80), 134 B: clients.size() at PlayerManager+0x468
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   sprintf((char *)this + 0xe, "%d", p->clients.size());
}
return (char *)this + 0xe;
