// order 147 setHudLabel (id 151), retail 0x4ba9ca, 238 B. HudManager 0x50a190 (text) / 0x50a1b8 (position, Point2F by value) / 0x50a1e8 (visible), hudManager_p.h GUESS names
{
   if (argc != 6)
   {
      globalConsole->printf("setHudLabel(index, txt, posX, posY, visible);");
      break;
   }
   SimGui::HudManager *hud = SimGui::hudSub5093b8();
   if (hud)
   {
      int index = atoi(argv[1]);
      hud->setStatusText(index, argv[2]);
      hud->sub_50a1b8(index, Point2F(atof(argv[3]), atof(argv[4])));
      hud->setStatusVisible(index, stricmp(argv[5], "true") == 0);
   }
   break;
}
