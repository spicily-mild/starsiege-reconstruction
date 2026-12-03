// order 106 stopAnimSequence, retail 0x4b81e5, 285 B (vehicle function 0x479718 = stand-in vehStopAnim, GUESS 0.2)
if (argc != 3)
{
   globalConsole->printf("stopAnimSequence: shape-id seq-num");
   break;
}
{
   SimObject *obj = manager->findObject(argv[1]);
   if (!obj)
   {
      globalConsole->printf("stopAnimSequence: can't find object \"%s\"", argv[1]);
      break;
   }
   int seq = atoi(argv[2]);
   if (obj->getType().test(1 << 12))
      shapeStopAnim(obj, seq);
   else if (obj->getType().test(1 << 9))
      vehStopAnim(obj, seq);
   else
      globalConsole->printf("stopAnimSequence: \"%s\" is neither a StaticShape nor Vehicle", argv[1]);
}
break;
