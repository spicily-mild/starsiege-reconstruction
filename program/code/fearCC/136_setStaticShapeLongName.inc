// order 136 setStaticShapeLongName, retail 0x4b9fa4, 190 B (StaticShape typeid 0x447380; sub_457480 sets the second name, staticShape_p.h)
if (argc != 3)
{
   con->printf("setStaticShapeLongName(shapeId, string)");
   break;
}
{
   int shapeId = atoi(argv[1]);
   if (shapeId)
   {
      StaticShape *ss = dynamic_cast<StaticShape *>(manager->findObject(shapeId));
      if (ss)
         ss->sub_457480(argv[2]);
   }
}
break;
