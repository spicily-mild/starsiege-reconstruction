// order 003 flushConsoleScheduler (id 92), retail 0x4b0209, 211 B: the same replace on the server manager, then on the client manager
// (GUESS: the 1999 source wrote it twice; no loop in retail). SimManager::unregisterObject, delete, addObject(new SimConsoleScheduler)
if (serverManager)
{
   SimObject *sched = serverManager->findObject((SimObjectId)0x2b);
   if (sched)
   {
      serverManager->unregisterObject(sched);
      delete sched;
      serverManager->addObject(new SimConsoleScheduler);
   }
}
if (clientManager)
{
   SimObject *sched = clientManager->findObject((SimObjectId)0x2b);
   if (sched)
   {
      clientManager->unregisterObject(sched);
      delete sched;
      clientManager->addObject(new SimConsoleScheduler);
   }
}
break;
