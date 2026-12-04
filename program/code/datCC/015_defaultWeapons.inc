// written (dc_skel 2026-12-03), retail 0x411758, 61 B
{
   for (int i = 1; i < argc; i++)
      F(this)->curVehicle->defaultWeapons[i - 1] = atoi(argv[i]);
}
break;
