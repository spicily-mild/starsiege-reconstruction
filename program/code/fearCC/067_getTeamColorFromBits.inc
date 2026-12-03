// order 067 getTeamColorFromBits, retail 0x4b4d41, 109 B
if (argc != 2)
{
   con->printf("getTeamColorFromBits( color );");
   return "0";
}
sprintf((char *)this + 0xe, "%d", sub_4194c4((char)atoi(argv[1])));
return (char *)this + 0xe;
