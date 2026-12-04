// order 105 playAnimSequence, retail 0x4b8085, 352 B (type bit 0x1000 = StaticShape, 0x200 = Vehicle (SimVehicleObjectType); vehicle function 0x479640 = stand-in vehPlayAnim, GUESS 0.2)
if (argc != 3 && argc != 4)
{
   globalConsole->printf("playAnimSequence: shape-id seq-num [forward(t/f)]");
   break;
}
{
   SimObject *obj = manager->findObject(argv[1]);
   if (!obj)
   {
      globalConsole->printf("playAnimSequence: can't find object \"%s\"", argv[1]);
      break;
   }
   int seq = atoi(argv[2]);
   char forward = 1;
   if (argc > 3)
   {
      switch (argv[3][0])
      {
         case '-': case '0': case 'F': case 'f':
            forward = 0;
      }
   }
   if ((obj->getType() & (1 << 12)))
      ((StaticShape *) obj)->playAnimSequence(seq, forward);   // was shapePlayAnim (stand-in), 2026-12-04
   else if ((obj->getType() & (1 << 9)))
      ((Vehicle *) obj)->sub_479640(seq, forward);   // was vehPlayAnim (stand-in), 2026-12-04
   else
      globalConsole->printf("playAnimSequence: \"%s\" is neither a StaticShape nor Vehicle", argv[1]);
}
break;
