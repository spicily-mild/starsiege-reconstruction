// order 108 isGroupDestroyed, retail 0x4b83e1, 644 B (serverManager = head local [ebp-0x14]; ObjHazard::notBit2 = vehicle_p.h stand-in for "+0x1fc bit 2 clear"; names GUESS 0.3)
if (argc < 2)
{
   globalConsole->printf("isGroupDestroyed: groupId [, objectId, groupId,...] ");
   break;
}
{
for (int i = 1; i < argc; i++)
{
   SimObject *obj = serverManager->findObject(argv[i]);
   if (obj)
   {
      SimSet *set = dynamic_cast<SimSet *>(obj);
      if (set)
      {
         for (SimSetIterator it(set); *it; ++it)
         {
            if ((*it)->getType().test(1 << 9))
               return "False";
            if ((*it)->getType().test(1 << 12) && ((ObjHazard *)*it)->notBit2())
               return "False";
         }
      }
      else
      {
         if (obj->getType().test(1 << 9))
            return "False";
         if (obj->getType().test(1 << 12) && ((ObjHazard *)obj)->notBit2())
            return "False";
      }
   }
   else
   {
      globalConsole->printf("isGroupDestroyed: object not found: %s", argv[i]);
      return "False";
   }
}
return "True";
}
