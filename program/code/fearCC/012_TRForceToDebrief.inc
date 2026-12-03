// order 012 TRForceToDebrief (id 110), retail 0x4b0794, 384 B: single player training only; the delegate must be a PlayDelegate (0x423128) or a
// MapViewDelegate (0x4bb864), the top dialog must not be tag 0x1adc2; sets $Dlg::ForceExit, schedules the client PlayerManager (20 s) and
// sends the canvas message 0x1adc2. (isMultiplayerFlag name is a GUESS; the byte is nonzero in single player.)
if (!isMultiplayerFlag)
{
   con->printf("TRForceToDebrief: must be called from a single player training");
   break;
}
if (argc != 2)
{
   con->printf("TRForceToDebrief(<reason>)");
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
   con->setVariable("$Dlg::ForceExit", argv[1]);
   clientPM->scheduleMessage(20.0f);
   canvas->onMessage(0, 0x1adc2);
}
break;
