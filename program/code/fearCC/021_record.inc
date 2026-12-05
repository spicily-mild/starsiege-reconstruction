// order 021 record (id 33), retail 0x4b0f91, 493 B: client only; refuses while a recording is running or the game is already entered; the file name is
// argv[1] with '\' and ' ' replaced by '_' (default "recording"), "recordings\%s.rec", then "recordings\%s%d.rec" until GetFileAttributes says
// the file is free; sets $recorderFileName. The refusal condition is a GUESS (retail 0x4b0fe5-0x4b101a: isServer / state at [+0x4c]+0x9e8 == 2 / recordingOk).
{
if (SimGame::get()->getManager(SimGame::SERVER) == manager)
{
   con->printf("can only record from client");
   break;
}
{
   PlayerPacketStreamClient *ppsc = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (ppsc)
   {
      struct Chk { static bool already(PlayerPacketStreamClient *ppsc) { return (!ppsc->isServer && *(int *)(*(char **)((char *)ppsc + 0x4c) + 0x9e8) == 2 && ppsc->recordingOk); } };   // GUESS: retail materialises the && chain as 0/1 and tests it (an inline helper)
      if (Chk::already(ppsc))   // +0x4c: a Net::PacketStreamClient member, offset unnamed (header request)
         con->printf("already recording");
      else
         con->printf("you must start recording BEFORE you enter a game");
      break;
   }
}
char name[0x80];
char path[0x80];
if (argc > 1)
{
   strcpy(name, argv[1]);
   int n = 0;
   char *p = name;
   while ((int)strlen(name) > n)
   {
      if (*p == '\\' || *p == ' ')
         *p = '_';
      n++;
      p++;
   }
}
else
   strcpy(name, "recording");
sprintf(path, "recordings\\%s.rec", name);
int count = 0;
while (GetFileAttributes(path) != -1)
   sprintf(path, "recordings\\%s%d.rec", name, count++);
con->setVariable("recorderFileName", path);
con->printf("Recording file set to \"%s\"", path);
break;
}
