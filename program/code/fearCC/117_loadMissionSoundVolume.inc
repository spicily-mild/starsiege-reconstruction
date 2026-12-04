// order 117 loadMissionSoundVolume, retail 0x4b8ff8, 52 B
if (argc != 1)
{
   con->printf("loadMissionSoundVolume();");
   break;
}
if (clientManager)
   missionBriefSetVolumes(clientManager);
break;
