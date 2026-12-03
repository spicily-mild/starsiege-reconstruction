// order 005 GetLeader (id 75), retail 0x4b030d, 422 B: the id (itoa) of the first member of the group argv[1] whose type has 0x10200 (0x10000|0x200)
// set; the type is read from SimObject +0x48 (BitSet32 type). The prompt text is retail's.
if (argc == 2 && serverManager)
{
   SimObject *obj = serverManager->findObject(argv[1]);
   if (obj)
   {
      SimSet *set = dynamic_cast<SimSet *>(obj);
      if (set)
      {
         // retail walks the group inline (a copy of the set pointer and the begin pointer, the entry of SimSetIterator without its stack; cond: it == end ? 0 : *it)
         SimSet *grp = set;
         SimSet::iterator it = set->begin();
         for (; (it == grp->end() ? (SimObject *)0 : *it); it++)
         {
            if ((*it)->getType().test(0x10200))
            {
               itoa((*it)->getId(), (char *)this + 0xe, 10);   // retBuf (header request: named member)
               return (char *)this + 0xe;
            }
         }
      }
   }
}
globalConsole->printf("error:  GetLeader( %group );");
return "False";
