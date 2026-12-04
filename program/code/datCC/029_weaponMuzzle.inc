// written (dc04 2026-12-03), retail 0x413c0f, 387 B. weaponMuzzle(MuzzleShape, Trans MuzzleShape, FaceCamera, FlashColor R, G, B, FlashRange) (Weapon.h names)
{
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   if (!F(this)->curWeapon)
   {
      con->printf("must do newWeapon first");
      break;
   }
   F(this)->curWeapon->hasFlash = true;
   if (!stricmp(argv[1], "none"))
      F(this)->curWeapon->muzzleShape[0] = 0;
   else
      strcpy(F(this)->curWeapon->muzzleShape, argv[1]);
   if (!stricmp(argv[2], "none"))
      F(this)->curWeapon->transMuzzleShape[0] = 0;
   else
      strcpy(F(this)->curWeapon->transMuzzleShape, argv[2]);
   F(this)->curWeapon->faceCamera = argv[3][0] == 'T' || argv[3][0] == 't';   // DIFF: retail has the int pattern (al=1, dec), ours setne   // STAND-IN: retail stores the int result of the comparison (xor/inc, not setne): the member is not a bool
   F(this)->curWeapon->flashColor.set(atof(argv[4]) * (1.0L / 255), atof(argv[5]) * (1.0L / 255), atof(argv[6]) * (1.0L / 255));
   F(this)->curWeapon->flashRange = atof(argv[7]);
}
break;
