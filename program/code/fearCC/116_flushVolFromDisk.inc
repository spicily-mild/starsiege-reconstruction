// order 116 flushVolFromDisk, retail 0x4b8f75, 131 B: same shape as 115 (usage printf, client manager test, StringTable::insert(argv[1]), a 0x......(manager, entry)
// bool call, "flushed \"%s\" to disk" / a second message). GUESS: the second call is a stand-in (isVolumeOpen) and the else message is a guess; not matched
if (argc != 2)
{
   con->printf("flushVolFromDisk(<volName>);");
   break;   // retail: usage printf then jmp to the common exit (fearcc3)
}
if (clientManager)
{
   if (isVolumeOpen(clientManager, stringTable.insert(argv[1], false)))
      con->printf("flushed \"%s\" to disk", argv[1]);
   else
      con->printf("\"%s\" not on disk", argv[1]);
}
break;
