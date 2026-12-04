// written (dc02 2026-12-03), retail 0x4117d3, 276 B. newTurret(turretId): finds the definition with that id (retail 0x443020 = Turret::findDef, register argument; here the
// STAND-IN findTurretDef, the header turret_p.h has the class) or creates one (new 0x40 B, constructor inlined: Vector at +0x30 with initial size 5 via 0x418e2c,
// +8/+0xc/+0x24 = 0; TurretDefinition has no constructor in DatPlugin_p.h: HEADER REQUEST, see the dc02 report), appends it to turretDefs (0x71e4c4) and makes it
// the current turret (+0x28) with +0x48 = &def->v30. The 1999 scripts: datTurret.cs newTurret(1); turretBase(...). Names GUESS 0.4.
{
   TurretDefinition *findTurretDef(int id);       // STAND-IN for Turret::findDef (0x443020)
   if (argc != 2)
   {
      con->printf("newTurret: baseId");
      break;
   }
   int id = atoi(argv[1]);
   TurretDefinition *def = findTurretDef(id);
   if (!def)
   {
      def = new TurretDefinition;
      def->name8 = 0;   // retail inlines a constructor here (+8, +0xc, +0x24 = 0); DatPlugin_p.h has none
      def->nameC = 0;
      def->name24 = 0;
      def->w0 = id;
      turretDefs.push_back(def);
   }
   F(this)->curTurret = def;
   F(this)->curVehicleMount = &def->v30;
}
break;
