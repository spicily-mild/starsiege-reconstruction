// order 045 createServer, retail 0x4b2eb5, 444 B (reconstruction; the toupper loop over the name is retail's inline strcpy + a per-char loop; local names are GUESSES)
// callees: printf, strlen 0x6a6894, toupper 0x6ad474, atoi 0x6ae17c, evaluate x6, evaluatef, setupServerManager 0x402004
{
   if (argc < 2)
   {
      con->printf("createServer serverName [noPlayers] [password]");
      break;
   }
   char serverName[0x40];  // GUESS size 0x40 (was 0x400): retail buffer at [ebp-0xd98] lies inside the 0x400 span, the frame (0x3e4 + 2 probe pages) allows < 0x2b0 B
   strcpy(serverName, argv[1]);
   int nameLen = (int)strlen(serverName);
   char *cp;
   int ci;
   for (ci = 0, cp = serverName; ci < nameLen; ci++, cp++)
      *cp = toupper(*cp);
   int noPlayers = 5;
   if (argc > 2)
      noPlayers = atoi(argv[2]);
   const char *password = "";
   if (argc > 3)
      password = argv[3];
   globalConsole->evaluate("focusClient();", false, 0, 0);
   globalConsole->evaluate("deleteServer();", false, 0, 0);
   globalConsole->evaluate("newServer();", false, 0, 0);
   globalConsole->evaluate("focusServer();", false, 0, 0);
   globalConsole->evaluate("newNetProvider(ip);", false, 0, 0);
   globalConsole->evaluatef("newNetSession(\"%s\",\"%s\",%d,%s);", serverName, serverName, noPlayers + 1, password);
   setupServerManager();
   globalConsole->evaluate("focusClient();", true, 0, 0);
}
break;
