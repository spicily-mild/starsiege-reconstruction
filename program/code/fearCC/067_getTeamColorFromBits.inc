// order 067 getTeamColorFromBits, retail 0x4b4d41, 109 B
if (argc != 2)
{
   con->printf("getTeamColorFromBits( color );");
   return "0";
}
{
int bits = atoi(argv[1]);   // frame round (2026-12-04): atoi result kept in a slot, as getTeamNameFromTeamId
sprintf((char *)this + 0xe, "%d", sub_4194c4((char)bits));
}
return (char *)this + 0xe;
