// order 093 getDate, retail 0x4b7510, 118 B (retail: argc==1 -> 0x6b2f2c(buf) [a CRT date call]; else a second CRT call into a local, a conversion 0x6b27c0 and an inline strcpy
// into this+0xe, then strlen: probably strips a trailing newline. GUESS shape, not matched)
if (argc == 1)
   _strdate((char *)this + 0xe);
else
{
   time_t t;   // round 2026-12-04: retail 0x6b2f94 is time(&t) (GetLocalTime), 0x6b27c0 ctime(&t) (GUESS 0.6: a 24 B unnamed library entry in rtl_scan_retail.csv); the old draft had _strdate(tmp)
   time(&t);
   strcpy((char *)this + 0xe, ctime(&t));
   ((char *)this)[0xd + strlen((char *)this + 0xe)] = 0;
}
return (char *)this + 0xe;
