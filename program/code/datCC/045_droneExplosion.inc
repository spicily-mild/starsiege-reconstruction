// written (dc_skel 2026-12-03), retail 0x414d8f, 134 B
if (!F(this)->curVehicle)
{
   con->printf("no vehicle defined");
   break;
}
if (argc != 3)
{
   con->printf("droneExplosion allwaysFieryDeath_t/f extraExplosionImpulse");
   break;
}
F(this)->curVehicle->alwaysFiery = (argv[1][0] == 't' || argv[1][0] == 'T' || argv[1][0] == '1');
F(this)->curVehicle->explosionImpulse = atof(argv[2]);
break;
