// order 151 checkForFile (id 158), retail 0x4babc4, 170 B: every argument must be found by SearchPath (Win32, 0x6b31ea); a missing file gives a MessageBox (tags 0x20149 = text
// format, 0x20148 = caption, MB_ICONERROR 0x10) and exit(1). Loop shape: retail steps argc/argv before the first test. GUESS name of the command's purpose 0.4 (the 1999 scripts do not call it)
{
   int size = 0x400;
   char *filePart;
   char buf[0x400];
   argc--;
   argv++;
   while (argc)
   {
      if (!SearchPath(0, argv[0], 0, size, buf, &filePart))
      {
         sprintf(buf, SimTagDictionary::getString(manager, 0x20149), argv[0]);
         MessageBox(0, buf, SimTagDictionary::getString(manager, 0x20148), MB_ICONERROR);
         exit(1);
      }
      argc--;
      argv++;
   }
   break;
}
