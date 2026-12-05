// order 068 getTeamBitsFromColor, retail 0x4b4dae, 137 B (color 0..3 -> bit 1<<color, else 0)
if (argc != 2)
{
   con->printf("getTeamBitsFromColor( color );");
   return "0";
}
{
   // fearcc5_A: direct-argument spelling (retail passes the cast byte straight to sprintf, no slot): EXACT. 127/139 keep their offsets only together with the sm copy of case 137.
   int color = atoi(argv[1]);
      sprintf((char *)this + 0xe, "%d", (BYTE)((color >= 0 && color < 4) ? (1 << color) : 0));
}
return (char *)this + 0xe;
