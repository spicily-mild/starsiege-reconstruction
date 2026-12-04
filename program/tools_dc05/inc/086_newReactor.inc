// dc05 2026-12-03 (names GUESS 0.4): newReactor(id, output, battery [, meltdown]): meltdown default 1000.0f (0x437a0000); also the current reactor (+0x2c).
{
   int defId = atoi(argv[1]);
   ReactorDefinition *rec = findReactorDefinition(defId);
   rec->id = defId;
   rec->type = 0x10;
   rec->output = atof(argv[2]);
   rec->battery = atof(argv[3]);
   if (argc == 5)
      rec->meltdown = atoi(argv[4]);
   else
      rec->meltdown = 1000.0f;
   curReactorSlot(this) = rec;
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
