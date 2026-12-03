// order 077 getGroupDistance, retail 0x4b5778, 1550 B. Smallest distance between two objects or the members of SimSets (type descriptor 0x4024d0 = SimSet, members +0x58, count +0x4c).
// Four shapes: set/set (one query struct re-used: first position kept in a Point3F, queried again per member), set/object, object/set, object/object.
// Initial value 0x72fc6f7c = 1e31f; the result is returned only below 0x6258d727 = 1e21f (GUESS: the two literals are floats). Argument count != 3 returns "0" without usage text.
if (argc == 3)
{
   SimObject *obj1 = serverManager->findObject(argv[1]);
   SimObject *obj2 = serverManager->findObject(argv[2]);
   if (!obj1 || !obj2)
   {
      con->printf("getDistance( obj1, obj2 );");
      break;
   }
   float best = 1e31f;
   SimSet *set1 = dynamic_cast<SimSet *>(obj1);
   SimSet *set2 = dynamic_cast<SimSet *>(obj2);
   if (set1 && set2)
   {
      SimObjectTransformQuery q;
      for (int i = 0; i < set1->size(); i++)
      {
         SimObject *a = (*set1)[i];
         if (a->processQuery(&q))
         {
            Point3F pa = q.tmat.p;
            for (int j = 0; j < set2->size(); j++)
               if ((*set2)[j] != a)
               {
                  SimObject *b = (*set2)[j];
                  if (b->processQuery(&q))
                  {
                     Point3F d = pa;
                     d -= q.tmat.p;
                     float dist = d.lenf();
                     if (dist < best)
                        best = dist;
                  }
               }
         }
      }
   }
   else if (set1)
   {
      for (int i = 0; i < set1->size(); i++)
      {
         SimObject *a = (*set1)[i];
         SimObjectTransformQuery q1;
         SimObjectTransformQuery q2;
         if (a != obj2 && a->processQuery(&q1) && obj2->processQuery(&q2))
         {
            Point3F d = q1.tmat.p;
            d -= q2.tmat.p;
            float dist = d.len();
            if (dist < best)
               best = dist;
         }
      }
   }
   else if (set2)
   {
      for (int j = 0; j < set2->size(); j++)
      {
         SimObject *b = (*set2)[j];
         SimObjectTransformQuery q1;
         SimObjectTransformQuery q2;
         if (obj1 != b && obj1->processQuery(&q1) && b->processQuery(&q2))
         {
            Point3F d = q1.tmat.p;
            d -= q2.tmat.p;
            float dist = d.len();
            if (dist < best)
               best = dist;
         }
      }
   }
   else
   {
      SimObjectTransformQuery q1;
      SimObjectTransformQuery q2;
      if (obj1 != obj2 && obj1->processQuery(&q1) && obj2->processQuery(&q2))
      {
         Point3F d = q1.tmat.p;
         d -= q2.tmat.p;
         best = d.len();
      }
   }
   if (best < 1e21f)
      return avar("%f", best);
}
return "0";
