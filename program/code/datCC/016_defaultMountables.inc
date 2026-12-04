// written (dc_skel 2026-12-03), retail 0x411795, 62 B
{
   for (int i = 1; i < argc; i++)
      F(this)->curVehicle->defaultMountables[i - 1] = atoi(argv[i]);
}
break;
