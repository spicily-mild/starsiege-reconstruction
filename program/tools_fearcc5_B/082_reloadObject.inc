// reloadObject( targetId, fValue ): retail 0x4b649a. SimTriggerEvent(Reload = 4, value).
if (argc != 3)
{
   globalConsole->printf("reloadObject( targetId, fValue );");
   return "False";
}
{
   SimObject *target = manager->findObject(argv[1]);
   SimTriggerEvent event(SimTriggerEvent::Reload, atof(argv[2]));
   if (target)
      target->processEvent(&event);
}
break;
