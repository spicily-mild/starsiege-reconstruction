// order 115 copyVolToDisk, retail 0x4b8ef2, 131 B (isVolumeOpen / StringTable::insert use are GUESSES from the call shape: insert(argv[1]) then 0x460ed4(client manager, entry))
if (argc != 2)
{
   con->printf("copyVolToDisk(<volName>);");
   break;   // retail: usage printf then jmp to the common exit (fearcc3)
}
if (clientManager)
{
   if (isVolumeOpen(clientManager, stringTable.insert(argv[1], false)))
      con->printf("copied \"%s\" to disk", argv[1]);
   else
      con->printf("\"%s\" already on disk", argv[1]);
}
break;
