// 0x548364: leave the screen: back to the simulation when it was opened from there ($Gui::InputConfigFromSim), else close the dialog
void InputConfigDelegate::saveAndLeave()
{
   if (Console->getBoolVariable("$Gui::InputConfigFromSim", false))
   {
      Console->evaluate("GoToSimRes();", false);
      Console->setBoolVariable("$Gui::ResumeNoFade", true);
      const char *config = Console->getVariable("$Gui::ModifyInputConfig");
      Console->setVariable("$client::InputConfig", config);
      Console->evaluate("exec(strcat(\"keymaps\\\\\", $client::InputConfig));", true);
      ((Object275 *) manager->findObject(0x275))->fn459750();
   }
   else
      canvas->onMessage(0, 0x186af);
}

