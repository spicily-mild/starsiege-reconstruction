// written (dc04 2026-12-03), retail 0x413a65, 302 B. weaponInfo1(ShortName_tag, Longname_tag, SmallBmp, SmDisabledBmp, LargeBmp, LgDisabledBmp) (Weapon.h names)
if (argc != 7)
{
   con->printf("Give me all arguments dave.");
   break;
}
if (!F(this)->curWeapon)
{
   con->printf("must do newWeapon first");
   break;
}
F(this)->curWeapon->shortNameTag = atoi(argv[1]);
F(this)->curWeapon->longNameTag = atoi(argv[2]);
strcpy(F(this)->curWeapon->smallBmp, argv[3]);
strcpy(F(this)->curWeapon->smDisabledBmp, argv[4]);
strcpy(F(this)->curWeapon->largeBmp, argv[5]);
strcpy(F(this)->curWeapon->lgDisabledBmp, argv[6]);
break;
