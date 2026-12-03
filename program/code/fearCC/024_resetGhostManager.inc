// order 024 resetGhostManager (id 3), retail 0x4b1227, 158 B: server only; activates every ghost manager of the set 0x24
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("resetGhostManager: only works in server");
   break;
}
{
   SimSet *set = (SimSet *)manager->findObject(0x24);
   for (SimSet::iterator it = set->begin(); it != set->end(); it++)
      ((Net::GhostManager *)*it)->activate();
}
break;
