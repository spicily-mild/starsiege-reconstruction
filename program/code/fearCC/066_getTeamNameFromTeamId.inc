// order 066 getTeamNameFromTeamId, retail 0x4b4ce9, 88 B
if (argc != 2)
{
   con->printf("getTeamNameFromTeamId( id );");
   return "Neutral";
}
{
int teamId = atoi(argv[1]);   // frame round (2026-12-04): retail keeps the atoi result in a slot ([ebp-0x4c0]), then loads its low byte
return getTeamName((BYTE)teamId, manager);
}
