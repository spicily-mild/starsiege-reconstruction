// written (dc_skel 2026-12-03), retail 0x414e15, 107 B
if (!F(this)->curVehicle)
{
   con->printf("no vehicle defined");
   break;
}
{
   bool pilotable = true;
   if (argc > 1)
      pilotable = (argv[1][0] == 't' || argv[1][0] == 'T' || argv[1][0] == '1');
   F(this)->curVehicle->pilotable = pilotable;
}
break;
