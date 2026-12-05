// order 118 Pick (ids 119,120,121 share the body; the mode is 0, 1 for 0x78, 2 for 0x79: collectObjects' mode), retail 0x4b902c, 422 B
{
   int mode = 0;
   if (id == 0x78)
      mode = 1;
   else if (id == 0x79)
      mode = 2;
   if (argc == 1)
   {
      con->printf("pick(%%obj1 | %%set1, ..., %%objN | %%setN) returns random vehicle and/or staticShape from list and sets of objects");
      sprintf((char *)this + 0xe, "0");
      return (char *)this + 0xe;
   }
   VectorPtr<SimObject *> list;
   for (int i = 1; i < argc; i++)
   {
      SimObject *o = manager->findObject(argv[i]);
      if (o)
         collectObjects(o, list, mode);
   }
   if (list.size() == 0)
   {
      globalConsole->printf("pick() no objects to pick from");
      sprintf((char *)this + 0xe, "0");
      return (char *)this + 0xe;
   }
   static bool seeded = false;     // 0x6c9a40
   if (!seeded)
   {
      srand(GetTickCount());   // retail: call 0x6b3154 (import thunk GetTickCount, no argument) then srand
      seeded = true;
   }
   SimObject *picked = list[::rand() % list.size()];
   sprintf((char *)this + 0xe, "%d", picked->getId());
   return (char *)this + 0xe;
}
