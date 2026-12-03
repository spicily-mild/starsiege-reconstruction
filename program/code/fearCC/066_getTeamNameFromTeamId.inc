// order 066 getTeamNameFromTeamId, retail 0x4b4ce9, 88 B
if (argc != 2)
{
   con->printf("getTeamNameFromTeamId( id );");
   return "Neutral";
}
return getTeamName((BYTE)atoi(argv[1]), manager);
