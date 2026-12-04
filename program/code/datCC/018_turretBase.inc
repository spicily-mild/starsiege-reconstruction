// written (dc02 2026-12-03), retail 0x4118e7, 503 B. turretBase(idTag, shapeName, hulkName, xSection, activeDistance, turretVelocity, checkFrequency, teamIndex, reArmable):
// the message of retail 0x6b6675 lists the parameter names (the data script datTurret.cs: turretBase( IDTRT_C_LAS, "cLaserTurret.dts", "HULK_10X10.DTS", 1.0, 500.0, 1.0, 0.2, 1, 1, 0 )
// has ten arguments after the id: retail's message and its argc test (11) are as written). Offsets of the current turret definition (+0x28 of this): +4 idTag, +8 and +0xc
// strnew copies (inline strnew of base.h; its parameter spill is the [ebp-F] pair), +0x10 float(atoi), +0x14/+0x18/+0x1c atof, +0x20 team mask (1 << teamIndex for 0..3, else 0;
// stored as an int through a byte), +0x28 atoi, +0x2c bool. TurretView = STAND-IN view of TurretDefinition (names GUESS 0.3, the header has only pad bytes there).
{
   struct TurretView { int id, idTag; char *shape, *hulk; float xSection, activeDistance, turretVelocity, checkFrequency; int teamMask; int w24; int w28; bool reArmable; };
   // (the current definition is re-read from this each time, as retail does)
   if (!((TurretView *)F(this)->curTurret))
   {
      con->printf("Must use 'newTurret turretId' first");
      break;
   }
   if (argc != 11)
   {
      con->printf("turretBase: idTag shapeName hulkName xSection activeDistance turretVelocity checkFrequency teamIndex reArmable");
      break;
   }
   ((TurretView *)F(this)->curTurret)->idTag = atoi(argv[1]);
   ((TurretView *)F(this)->curTurret)->shape = strnew(argv[2]);
   ((TurretView *)F(this)->curTurret)->hulk = strnew(argv[3]);
   ((TurretView *)F(this)->curTurret)->xSection = atoi(argv[4]);
   ((TurretView *)F(this)->curTurret)->activeDistance = atof(argv[5]);
   ((TurretView *)F(this)->curTurret)->turretVelocity = atof(argv[6]);
   ((TurretView *)F(this)->curTurret)->checkFrequency = atof(argv[7]);
   int team = atoi(argv[8]);
   unsigned char mask = (team >= 0 && team < 4) ? (1 << team) : 0;
   ((TurretView *)F(this)->curTurret)->teamMask = mask;
   ((TurretView *)F(this)->curTurret)->w28 = atoi(argv[9]);
   ((TurretView *)F(this)->curTurret)->reArmable = atoi(argv[10]) != 0;
}
break;
