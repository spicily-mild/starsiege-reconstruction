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
   int seq = atoi(argv[2]);
   float pos = atof(argv[3]);
   shape->setAnimSequence(seq, pos);
}
break;
