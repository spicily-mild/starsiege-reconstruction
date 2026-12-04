// written (dc_skel 2026-12-03), retail 0x415916, 147 B
{
   int i = atoi(argv[1]);
   if (i < 4 && argc == 5)
   {
      F(this)->curFlyer->exhaust[i].x = atof(argv[2]);
      F(this)->curFlyer->exhaust[i].y = atof(argv[3]);
      F(this)->curFlyer->exhaust[i].z = atof(argv[4]);
   }
}
break;
