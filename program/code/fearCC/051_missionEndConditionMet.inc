// order 051 missionEndConditionMet, retail 0x4b36c9, 120 B
{
   PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (p)
      p->missionEnd();
}
break;
