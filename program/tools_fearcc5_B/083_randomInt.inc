// randomInt( min, max ): retail 0x4b656d. rand.getInt(min, max) (inline in retail, m_random.h) on the plugin's Random (+0x90); the upper bound is
// atoi(max) + 1 kept at least min (a template max over references: retail picks the address of one of the two temporaries).
if (argc != 3)
{
   globalConsole->printf("randomInt( min, max );");
   return "0";
}
{
   int lo = atoi(argv[1]);
   int hi = atoi(argv[2]) + 1;
   int m = max(hi, lo);
   int r = rand.getInt(lo, m);
   sprintf((char *)this + 0xe, "%d", r);
}
return (char *)this + 0xe;
