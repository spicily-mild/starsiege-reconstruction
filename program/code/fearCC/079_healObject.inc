// healObject( targetId, fValue ): retail 0x4b6040. SimTriggerEvent(Heal = 3, value) sent to the target (esfPlugin.cpp activateObject shape; Tribes simEv.h)
if (argc != 3)
{
   globalConsole->printf("healObject( targetId, fValue );");
   return "False";
}
{
   SimObject *target = manager->findObject(argv[1]);
   SimTriggerEvent event(SimTriggerEvent::Heal, atof(argv[2]));
   if (target)
      target->processEvent(&event);
}
break;
