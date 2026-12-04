// written (dc04 2026-12-03), retail 0x413e5d, 252 B. weaponShot(FireOffset X, Y, Z [, FireTime]) (Weapon.h names)
if (!F(this)->curWeapon)
{
   con->printf("must do newWeapon first");
   break;
}
if (F(this)->curWeapon->shotCount >= 3)
{
   con->printf("no room for more shots on this weapon");
   break;
}
{
   F(this)->curWeapon->shots[F(this)->curWeapon->shotCount].fireOffset.set(atof(argv[1]), atof(argv[2]), atof(argv[3]));
   if (argc > 4 && F(this)->curWeapon->shotCount)
      F(this)->curWeapon->shots[F(this)->curWeapon->shotCount].fireTime = atof(argv[4]);
   F(this)->curWeapon->shotCount++;
}
break;
