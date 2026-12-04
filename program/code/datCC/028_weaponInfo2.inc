// written (dc_skel 2026-12-03), retail 0x413b93, 124 B
if (argc != 4)
{
   con->printf("Give me all arguments dave.");
   break;
}
if (!F(this)->curWeapon)
{
   con->printf("must do newWeapon first");
   break;
}
F(this)->curWeapon->techLevel = atoi(argv[1]);
F(this)->curWeapon->combatValue = atof(argv[2]);
F(this)->curWeapon->mass = atof(argv[3]);
break;
