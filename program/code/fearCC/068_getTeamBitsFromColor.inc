// order 068 getTeamBitsFromColor, retail 0x4b4dae, 137 B (color 0..3 -> bit 1<<color, else 0)
if (argc != 2)
{
   con->printf("getTeamBitsFromColor( color );");
   return "0";
}
{
   int color = atoi(argv[1]);
   BYTE bits = (color >= 0 && color < 4) ? (BYTE)(1 << color) : 0;
   sprintf((char *)this + 0xe, "%d", bits);
}
return (char *)this + 0xe;
