// order 146 setWidescreen (id 150), retail 0x4ba91d, 173 B. hudSetMode(bool, bool) (0x509350, hudManager_p.h GUESS 0.3): first = argv[1] is "true", second = argv[2] is "true" (only with 3 arguments)
{
   if (argc < 2 || (stricmp(argv[1], "true") != 0 && stricmp(argv[1], "false") != 0))
   {
      globalConsole->printf("setWidescreen(<bool>);");
      break;
   }
   bool second = false;
   if (argc == 3)
      second = stricmp(argv[2], "true") == 0;
   SimGui::hudSetMode(stricmp(argv[1], "true") == 0, second);
   break;
}
