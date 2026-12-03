// order 109 objectsWithinRadius, retail 0x4b8665, 474 B; object type 0x4075e8 (388 B descriptor) is unknown: stand-in ObjPos (position at +0xbc), GUESS 0.2
if (argc < 5)
{
   globalConsole->printf("objectsWithinRadius: (object-id) x y radius");
   break;
}
{
   float x = atof(argv[argc - 3]);
   float y = atof(argv[argc - 2]);
   float radius = atof(argv[argc - 1]);
   radius *= radius;
   int count = 0;
   for (int i = 1; i < argc - 3; i++)
   {
      int id = (int)atof(argv[i]);
      ObjPos *obj = dynamic_cast<ObjPos *>(manager->findObject(id));
      if (!obj)
      {
         globalConsole->printf("objectsWithinRadius: can't find pos of object %i", id);
         continue;
      }
      Point2F d = obj->pos;
      d.x -= x;
      d.y -= y;
      if (m_dot(d, d) < radius)
         count++;
   }
   itoa(count, (char *)this + 0xe, 10);
   return (char *)this + 0xe;
}
