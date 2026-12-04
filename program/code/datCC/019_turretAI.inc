// written (dc02 2026-12-03), retail 0x411ade, 157 B. turretAI(fireBayesNetName): the current turret's +0x24 string = strnew copy of the argument (inline strnew of base.h).
{
   if (!F(this)->curTurret)
   {
      con->printf("Must use 'newTurret turretId' first");
      break;
   }
   if (argc != 2)
   {
      con->printf("turretAI: fireBayesNetName");
      break;
   }
   ((TurretDefinition *)F(this)->curTurret)->name24 = strnew(argv[1]);
}
break;
