// written (dc04 2026-12-03), retail 0x41379d, 712 B. newWeapon(Abbr?, Id, Size S/M/L, Sound_Tag, Damage, TechBase letter [, Description_tag]) (Weapon.h names; argv[1] is not read)
{
   WeaponData *findWeaponData(int id);   // 0x49839c
   int __cdecl stricmp(const char *, const char *);
   int wid = atoi(argv[1]);
   // retail 0x4137ed-0x41382d: the memset and `allowed = 1` sit INSIDE the null-checked constructor path of `new` (datcc 2026-12-04): a stand-in derived
   // class whose constructor body does them (GUESS 0.4: the 1999 WeaponData constructor itself zeroes its own storage after the member constructors).
   struct WeaponDataD : WeaponData { WeaponDataD() { memset(this, 0, sizeof(WeaponData)); allowed = true; } };
   WeaponData *w = findWeaponData(wid);
   if (!w)
      w = new WeaponDataD;
   w->id = wid;
   weaponDefs.push_back((WeaponDefinition *)w);
   F(this)->curWeapon = w;
   if (!strcmp(argv[2], "internal"))
      w->loadName[0] = 0;
   else
      strcpy(w->loadName, argv[2]);
   switch (argv[3][0])
   {
      case 'S': case 's': w->size = 0; break;   // retail 0x413928: xor eax,eax; store (the header comment says 1..3: the bytes say 0, 1, 2, 3 for other)
      case 'M': case 'm': w->size = 1; break;
      case 'L': case 'l': w->size = 2; break;
      default: w->size = 3; break;
   }
   w->soundTag = atoi(argv[4]);
   w->damage = atof(argv[5]);
   F(this)->curWeapon->shotCount = 0;
   F(this)->curWeapon->techBase = 7;
   switch (argv[6][0])
   {
      case 'C': case 'c': F(this)->curWeapon->techBase = 1; break;
      case 'H': case 'h': F(this)->curWeapon->techBase = 2; break;
      case 'X': case 'x': F(this)->curWeapon->techBase = 4; break;
      case 'A': case 'a': F(this)->curWeapon->techBase = 7; break;
   }
   F(this)->curWeapon->descriptionTag = 0;
   if (argc == 8)
      F(this)->curWeapon->descriptionTag = atoi(argv[7]);
}
break;
