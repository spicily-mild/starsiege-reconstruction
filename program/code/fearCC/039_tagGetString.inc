// order 039 tagGetString, retail 0x4b25f7, 166 B: SimTagDictionary::getString(manager, id) (static, manager in eax); the dictionary is object id 26
// (SimDefaultTagDictionaryId, simEvDcl.h, retail 0x1a).
if (argc == 2)
{
   SimObject *dict = manager->findObject(SimDefaultTagDictionaryId);   // frame round (2026-12-04): retail stores the lookup result in a slot, then tests it
   if (dict)
   {
      int tag = atoi(argv[1]);
      con->printf("%d: %s", tag, SimTagDictionary::getString(manager, tag));
   }
   else
      con->printf("No Tagdictionary loaded");
}
else
   con->printf("tagGetString id");
break;
