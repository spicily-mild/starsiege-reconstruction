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
         // retail walks the group inline: SimSetIterator's Entry {set, itr} on the stack frame, operator* = (stack.empty() ? 0 : ...) reduced to itr == end ? 0 : *itr
         // (reconstruction; the struct is a local stand-in for the inlined iterator, name GUESS 0.3)
         struct SetCursor
         {
            SimSet *set;
            SimSet::iterator itr;
            SetCursor(SimSet *s) : set(s), itr(s->begin()) {}
            SimObject *operator++() { return set->end() == ++itr ? (SimObject *)0 : *itr; }
            SimObject *operator*() { return itr == set->end() ? (SimObject *)0 : *itr; }
         };
         SetCursor c(set);
         for (; *c; ++c)
         {
            if ((*c)->getType().test(0x10200))
            {
               itoa((*c)->getId(), (char *)this + 0xe, 10);   // retBuf (header request: named member)
               return (char *)this + 0xe;
            }
         }
      }
   }
}
globalConsole->printf("error:  GetLeader( %group );");
return "False";
