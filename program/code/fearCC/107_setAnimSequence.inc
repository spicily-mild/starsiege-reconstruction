// order 107 setAnimSequence, retail 0x4b8302, 223 B
if (argc != 4)
{
   globalConsole->printf("setAnimSequence: shape-id seq-num pos");
   break;
}
{
   SimObject *obj = manager->findObject(argv[1]);
   StaticShape *shape = dynamic_cast<StaticShape *>(obj);
   if (!shape)
   {
      globalConsole->printf("setAnimSequence:  not a static shape id");
      break;
   }
   shapeSetAnim(shape, atoi(argv[2]), atof(argv[3]));
}
break;
