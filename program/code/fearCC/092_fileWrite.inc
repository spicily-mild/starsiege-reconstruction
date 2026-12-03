// order 092 fileWrite, retail 0x4b7397, 377 B (names GUESS 0.4: FileRWStream per the call shapes 0x55ea08/0x55eb6c, tribes filstrm.h)
if (argc < 4)
{
   globalConsole->printf("fileWrite(filename, append/overwrite, string0, ... , stringn)");
   return "False";
}
{
   FileRWStream file(true);
   file.open(argv[1], false);
   if (file.getStatus())
   {
      globalConsole->printf("fileWrite: error opening \"%s\"", argv[1]);
      return "False";
   }
   if (argv[2][0] == 'o' || argv[2][0] == 'O')
      file.setPosition(0);
   else
      file.setPosition(file.getSize());
   for (int i = 3; i < argc; i++)
      file.write(strlen(argv[i]), argv[i]);
   file.write(2, "\r\n");
   if (file.getStatus())
   {
      globalConsole->printf("fileWrite: error writing to \"%s\"", argv[1]);
      return "False";
   }
}
break;
