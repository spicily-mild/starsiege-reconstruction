// damageObject( targetId, fValue ): retail 0x4b6114. Same as healObject with the value negated (fchs).
if (argc != 3)
{
   globalConsole->printf("damageObject( targetId, fValue );");
   return "False";
}
{
   SimObject *target = manager->findObject(argv[1]);
   SimTriggerEvent event(SimTriggerEvent::Heal, -atof(argv[2]));
   if (target)
      target->processEvent(&event);
}
break;
