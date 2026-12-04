// written (dc06 2026-12-03), retail 0x41812d, 1876 B. allowWeapon(<short name or keyword>, <bool>): sets the byte +0x178 of weapon definitions with id >= 100 (0x64);
// keywords as allowComponent plus all_ammo (+0xd4 set) / all_energy (+0xd4 clear) / all_locking (+0xd5 set, or id 110 or 150). Names GUESS 0.3.
// STAND-INS: view of the weapon definition (id +0, techBase +0x94, ammo flag +0xd4, locking flag +0xd5, name tag +0xa0, allowed +0x178), globalConsole,
// dcGetString (SimTagDictionary::getString 0x591378), findWeaponData 0x49839c (void * return here).
{
   struct WeapViewDC06 { int id; char pad04[0x94 - 4]; int techBase; char pad98[0xa0 - 0x98]; int nameTag; char pada4[0xd4 - 0xa4]; char ammo, locking; char padd6[0x178 - 0xd6]; bool allowed; };
   extern CMDConsole *globalConsole;
   extern const char *dcGetString(int id);
   if (argc != 3)
   {
      globalConsole->printf("allowWeapon(<short name or keyword>, <bool>);");
      globalConsole->printf("  keywords:");
      globalConsole->printf("    all, all_common, all_human, all_cybrid, all_alien");
      globalConsole->printf("    all_ammo, all_energy, all_locking");
      globalConsole->printf("  examples:");
      globalConsole->printf("    allowWeapon(\"all\", true);    #allow all weapons");
      globalConsole->printf("    allowWeapon(101, false);      #don't allow lasers");
      globalConsole->printf("    allowWeapon(\"display\", true); #display all weapons that are allowed");
      break;
   }
   bool allow = !stricmp(argv[2], "true");
   int mode = 0;
   if (!stricmp(argv[1], "all"))
      mode = 1;
   else if (!stricmp(argv[1], "all_common"))
      mode = 2;
   else if (!stricmp(argv[1], "all_alien"))
      mode = 3;
   else if (!stricmp(argv[1], "all_human"))
      mode = 4;
   else if (!stricmp(argv[1], "all_cybrid"))
      mode = 5;
   else if (!stricmp(argv[1], "all_ammo"))
      mode = 6;
   else if (!stricmp(argv[1], "all_energy"))
      mode = 7;
   else if (!stricmp(argv[1], "all_locking"))
      mode = 8;
   else if (!stricmp(argv[1], "display"))
      mode = 0x14;
   if (mode == 0)
   {
      int wid = atoi(argv[1]);
      WeapViewDC06 *c = (WeapViewDC06 *)(void *)findWeaponData(wid);
      if (c)
         c->allowed = allow;
      break;
   }
   VectorPtr<WeaponDefinition *> *list = &weaponDefs;
   for (int i = 0; i < list->size(); i++)
   {
      if (((WeapViewDC06 *)(*list)[i])->id < 0x64)
         continue;
      switch (mode)
      {
         case 1:
            ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 2:
         {
            int bits = 0;
            if (((WeapViewDC06 *)(*list)[i])->techBase & 2)
               bits++;
            if (((WeapViewDC06 *)(*list)[i])->techBase & 1)
               bits++;
            if (((WeapViewDC06 *)(*list)[i])->techBase & 4)
               bits++;
            if (bits > 1)
               ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         }
         case 3:
            if (((WeapViewDC06 *)(*list)[i])->techBase & 4)
               if (!(((WeapViewDC06 *)(*list)[i])->techBase & ~4))
                  ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 4:
            if (((WeapViewDC06 *)(*list)[i])->techBase & 2)
               if (!(((WeapViewDC06 *)(*list)[i])->techBase & ~2))
                  ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 5:
            if (((WeapViewDC06 *)(*list)[i])->techBase & 1)
               if (!(((WeapViewDC06 *)(*list)[i])->techBase & ~1))
                  ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 6:
            if (((WeapViewDC06 *)(*list)[i])->ammo)
               ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 7:
            if (!((WeapViewDC06 *)(*list)[i])->ammo)
               ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 8:
            if (((WeapViewDC06 *)(*list)[i])->locking || ((WeapViewDC06 *)(*list)[i])->id == 110 || ((WeapViewDC06 *)(*list)[i])->id == 150)
               ((WeapViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 0x14:
            if (((WeapViewDC06 *)(*list)[i])->allowed == allow)
               globalConsole->printf("%d, %s", ((WeapViewDC06 *)(*list)[i])->id, dcGetString(((WeapViewDC06 *)(*list)[i])->nameTag));
            break;
      }
   }
}
break;
