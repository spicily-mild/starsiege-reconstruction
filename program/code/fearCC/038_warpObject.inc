// order 038 warpObject, retail 0x4b2434, 451 B: moves the named object to where easyCamera is (strings 0x6cacb6.. 0x6cad19).
// The query (type 0x401 = SimObjectTransformQuery, tmat at +4) is built before both lookups (retail stores 0x401 first).
if (argc == 2)
{
   SimObjectTransformQuery query;
   SimObject *camera = manager->findObject("easyCamera");
   SimObject *target = manager->findObject(argv[1]);
   if (camera)
   {
      if (camera->processQuery(&query))
      {
         if (target)
         {
            SimObject *t = target;   // frame round (2026-12-04): same temps as setPosition (copy of the object pointer, event pointer local)
            SimEvent *ev = new SimObjectTransformEvent(query.tmat);
            t->postCurrentEvent(ev);
         }
         else
            con->printf("Object %s not found", argv[1]);
      }
      else
         con->printf("easyCamera does not recognize query");
   }
   else
      con->printf("Object \"easyCamera\" not enabled");
}
else
   con->printf("warpObject objName");
break;
