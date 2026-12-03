// order 135 setStaticShapeShortName, retail 0x4b9ee6, 190 B (StaticShape typeid 0x447380; sub_4573e8 sets the first name, staticShape_p.h)
if (argc != 3)
{
   con->printf("setStaticShapeShortName(shapeId, string)");
   break;
}
{
   int shapeId = atoi(argv[1]);
   if (shapeId)
   {
      StaticShape *ss = dynamic_cast<StaticShape *>(manager->findObject(shapeId));
      if (ss)
         ss->sub_4573e8(argv[2]);
   }
}
break;
