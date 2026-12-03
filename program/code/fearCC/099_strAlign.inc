// order 099 strAlign, retail 0x4b78d0, 360 B (callees: atoi 0x6ae17c, strlen 0x6a6894, new 0x4484b8, delete 0x44854c, stripBlanks 0x4bb840, sprintf 0x6aad50, inline strcpy)
if (argc != 4)
{
   globalConsole->printf("strAlign(width, left/right, string)");
   break;
}
{
   const char *widthArg = argv[1];
   int width = atoi(widthArg);
   char *text = new char[((int)strlen(argv[3]) < width ? width : (int)strlen(argv[3])) + 1];
   stripBlanks(text, argv[3]);
   if ((int)strlen(text) > width)
   {
      strcpy((char *)this + 0xe, text);
      ((char *)this)[width + 0xe] = 0;
   }
   else
   {
      char fmt[0x100];
      if (argv[2][0] == 'l' || argv[2][0] == 'L')
         sprintf(fmt, "%%-%ds", width);
      else
         sprintf(fmt, "%%%ds", width);
      sprintf((char *)this + 0xe, fmt, text);
   }
   delete[] text;
   return (char *)this + 0xe;
}
