// written (dc06 2026-12-03), retail 0x41773e, 1202 B. allowVehicle(<short name or id>, <bool>): sets the +0x17c flag of vehicle definitions (VehicleF::flag17c);
// keywords all / all_tanks / all_hercs / all_human / all_cybrid / display (display lists the ones whose flag equals the bool). Names GUESS 0.3.
// Kind +0x6c: 2 = skipped, 1 = tank, 0 = herc (GUESS, from the keyword order); techBase +8 bit 2 = human, bit 1 = cybrid (GUESS).
// STAND-INS: globalConsole (0x6fb57c), dcGetString = SimTagDictionary::getString 0x591378 (DatPlugin_cc.cpp includes neither header: HEADER REQUEST).
{
   extern CMDConsole *globalConsole;
   extern const char *dcGetString(int id);
   if (argc != 3)
   {
      globalConsole->printf("allowVehicle(<short name or id>, <bool>);");
      globalConsole->printf("  keywords:");
      globalConsole->printf("    all, all_tanks, all_hercs, all_human, all_cybrid, display");
      globalConsole->printf("  examples:");
      globalConsole->printf("    allowVehicle(\"all\", true);     #allow all vehicles");
      globalConsole->printf("    allowVehicle(5, false);        #don't allow basilisks");
      globalConsole->printf("    allowVehicle(\"display\", true); #display all vehicles that are allowed");
      break;
   }
   bool allow = !stricmp(argv[2], "true");
   int mode = 0;
   if (!stricmp(argv[1], "all"))
      mode = 1;
   else if (!stricmp(argv[1], "all_tanks"))
      mode = 2;
   else if (!stricmp(argv[1], "all_hercs"))
      mode = 3;
   else if (!stricmp(argv[1], "all_human"))
      mode = 4;
   else if (!stricmp(argv[1], "all_cybrid"))
      mode = 5;
   else if (!stricmp(argv[1], "display"))
      mode = 0x14;
   if (mode == 0)
   {
      VehicleF *v = (VehicleF *)findVehicleDefinition(atoi(argv[1]));
      if (v)
         v->flag17c = allow;
      break;
   }
   VectorPtr<VehicleDefinition *> *list = &vehicleDefs;
   for (int i = 0; i < list->size(); i++)
   {
      if (((VehicleF *)(*list)[i])->w6c == 2 || !((VehicleF *)(*list)[i])->pilotable || ((VehicleF *)(*list)[i])->flag0c)
         continue;
      switch (mode)
      {
         case 1:
            ((VehicleF *)(*list)[i])->flag17c = allow;
            break;
         case 2:
            if (((VehicleF *)(*list)[i])->w6c == 1)
               ((VehicleF *)(*list)[i])->flag17c = allow;
            break;
         case 3:
            if (((VehicleF *)(*list)[i])->w6c == 0)
               ((VehicleF *)(*list)[i])->flag17c = allow;
            break;
         case 4:
            if (((VehicleF *)(*list)[i])->techBase & 2)
               ((VehicleF *)(*list)[i])->flag17c = allow;
            break;
         case 5:
            if (((VehicleF *)(*list)[i])->techBase & 1)
               ((VehicleF *)(*list)[i])->flag17c = allow;
            break;
         case 0x14:
            if (((VehicleF *)(*list)[i])->flag17c == allow)
               globalConsole->printf("%d, %s", ((VehicleF *)(*list)[i])->id, dcGetString(*(int *)((char *)(*list)[i] + 0x10)));
            break;
      }
   }
}
break;
