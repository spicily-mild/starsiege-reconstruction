// order 098 strlen, retail 0x4b7885, 75 B
{
   int len;   // frame round (2026-12-04): retail keeps the length in a slot ([ebp-0x778]), set in both branches
   if (argc < 2)
      len = 0;
   else
      len = strlen(argv[1]);
   sprintf((char *)this + 0xe, "%d", len);
}
return (char *)this + 0xe;
