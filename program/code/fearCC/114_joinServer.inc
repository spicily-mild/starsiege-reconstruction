// order 114 joinServer, retail 0x4b8dc3, 303 B (all on the global console 0x6fb57c; 0x186ad / 0x1fd39 are string tag ids)
if (argc < 2 || argc > 4)
{
   con->printf("joinServer(<connectstring>, <opt, password>, <opt, error gui>);");
   break;
}
globalConsole->setBoolVariable("Gui::ServerCreated", false);
{
   char cmd[256];
   sprintf(cmd, "GuiLoadContentCtrl(\"simCanvas\",\"%s\");", argc == 4 ? argv[3] : "MainMenu.gui");
   globalConsole->setVariable("Gui::OnErrScreen", cmd);
}
globalConsole->setIntVariable("Gui::OnExitWaitRoom", 0x186ad);
globalConsole->setIntVariable("Gui::WaitRoomCancelText", 0x1fd39);
globalConsole->setVariable("Gui::OnGameExit", "disconnect();");
globalConsole->setVariable("$client::Password", argc > 2 ? argv[2] : "");
globalConsole->setBoolVariable("Gui::LoadingFromJoin", true);
globalConsole->setIntVariable("$client::team", 4);
globalConsole->setVariable("$client::ConnectTo", argv[1]);
globalConsole->evaluate("connect($client::ConnectTo);", true, 0, 0);
return "True";
