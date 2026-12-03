// order 013 forceToDebrief (id 111), retail 0x4b0914, 521 B: like TRForceToDebrief (012), with the reason optional: without one the exit text is
// the tag string 0x1fe75 (mission objectives ALL_COMPLETED) or 0x1fe74; the canvas message is 0x1adc2, or 0x1add4 when not completed.
// Model: PlayDelegate::onEscape (playDelegate.cpp 0x...: same evaluate/stricmp/getString shape).
if (!isMultiplayerFlag)
{
   con->printf("must be called from a single player game");
   break;
}
if (argc != 2 && argc != 1)
{
   con->printf("forceToDebrief(<reason>)");
   break;
}
if (clientManager)
{
   SimGui::Canvas *canvas = dynamic_cast<SimGui::Canvas *>(clientManager->findObject("simCanvas"));
   SimGui::Delegate *del = canvas->getDelegate();
   if (!dynamic_cast<SimGui::PlayDelegate *>(del) && !dynamic_cast<SimGui::MapViewDelegate *>(del))
      break;
   SimGui::Control *top = canvas->getTopDialog();
   if (top && top->getTag() == 0x1adc2)
      break;
   bool completed = !stricmp(con->evaluate("missionObjStatus();", true), "ALL_COMPLETED");
   if (argc == 2)
      con->setVariable("$Dlg::ForceExit", argv[1]);
   else if (completed)
      con->setVariable("$Dlg::ForceExit", SimTagDictionary::getString(0x1fe75));
   else
      con->setVariable("$Dlg::ForceExit", SimTagDictionary::getString(0x1fe74));
   clientPM->scheduleMessage(20.0f);
   canvas->onMessage(0, completed ? 0x1adc2 : 0x1add4);
}
break;
