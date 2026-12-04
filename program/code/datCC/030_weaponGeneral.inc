// written (dc04 2026-12-03), retail 0x413d92, 203 B. weaponGeneral(Reload, Lock_time, Converge T/F [, flag F]) (Weapon.h names)
if (!F(this)->curWeapon)
{
   con->printf("must do newWeapon first");
   break;
}
F(this)->curWeapon->reloadTime = atof(argv[1]);
F(this)->curWeapon->cooldownTime = atof(argv[2]);
F(this)->curWeapon->hasCooldown = F(this)->curWeapon->cooldownTime != 0;   // DIFF: retail xor/inc pattern, ours setne (bool/char/int/ternary variants tried)
if (argv[3][0] == 't' || argv[3][0] == 'T')
   F(this)->curWeapon->converge = true;
else
   F(this)->curWeapon->converge = false;
if (argc > 4)
{
   if (argv[4][0] == 'f' || argv[4][0] == 'F')
      F(this)->curWeapon->flagD7 = false;
   else
      F(this)->curWeapon->flagD7 = true;
}
break;
