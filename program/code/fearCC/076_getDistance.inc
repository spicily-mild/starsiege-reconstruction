// order 076 getDistance, retail 0x4b5634, 324 B (both objects by name in the SERVER manager; slot 0x24 = processQuery with a SimObjectTransformQuery (type 0x401); distance of the two translations; avar "%f")
if (argc == 3)
{
   SimObject *obj1 = serverManager->findObject(argv[1]);
   SimObject *obj2 = serverManager->findObject(argv[2]);
   if (obj1 && obj2)
   {
      SimObjectTransformQuery q1;
      SimObjectTransformQuery q2;
      if (obj1->processQuery(&q1) && obj2->processQuery(&q2))
      {
         Point3F d = q1.tmat.p;
         d -= q2.tmat.p;
         float dist = d.len();
         return avar("%f", dist);
      }
   }
}
else
   con->printf("getDistance( obj1, obj2 );");
return "0";
