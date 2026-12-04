// written (dc06 2026-12-03), retail 0x417bf0, 1341 B. allowComponent(<short name or id>, <bool>): sets the byte +0xb0 of component definitions (GUESS name: allowed, 0.3);
// keywords all / all_common (techBase has more than one of the bits 2, 1, 4) / all_alien (only bit 4) / all_human (only bit 2) / all_cybrid (only bit 1) / display.
// Shape as allowVehicle (096). STAND-INS: view of the component definition (id +0, techBase +0x14 (MountableDefinition), name tag +0xac, flag +0xb0),
// globalConsole 0x6fb57c, dcGetString = SimTagDictionary::getString 0x591378, findComponentDefinition 0x4192a8 (compType_p1.cpp; returns a MountableDefinition *).
{
   struct CompViewDC06 { int id; char pad04[0x14 - 4]; int techBase; char pad18[0xac - 0x18]; int nameTag; bool allowed; };
   extern CMDConsole *globalConsole;
   extern const char *dcGetString(int id);
   extern void *findComponentDefinition(int id);
   if (argc != 3)
   {
      globalConsole->printf("allowComponent(<short name or id>, <bool>);");
      globalConsole->printf("  keywords:");
      globalConsole->printf("    all, all_common, all_human, all_cybrid, all_alien, display");
      globalConsole->printf("  examples:");
      globalConsole->printf("    allowComponent(\"all\", true);     #allow all components");
      globalConsole->printf("    allowComponent(133, false);      #don't allow zeta reactor");
      globalConsole->printf("    allowComponent(\"display\", true); #display all components that are allowed");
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
   else if (!stricmp(argv[1], "display"))
      mode = 0x14;
   if (mode == 0)
   {
      int cid = atoi(argv[1]);
      CompViewDC06 *c = (CompViewDC06 *)findComponentDefinition(cid);
      if (c)
         c->allowed = allow;
      break;
   }
   VectorPtr<ComponentDefinition *> *list = &componentDefs;
   for (int i = 0; i < list->size(); i++)
   {
      switch (mode)
      {
         case 1:
            ((CompViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 2:
         {
            int bits = 0;
            if (((CompViewDC06 *)(*list)[i])->techBase & 2)
               bits++;
            if (((CompViewDC06 *)(*list)[i])->techBase & 1)
               bits++;
            if (((CompViewDC06 *)(*list)[i])->techBase & 4)
               bits++;
            if (bits > 1)
               ((CompViewDC06 *)(*list)[i])->allowed = allow;
            break;
         }
         case 3:
            if (((CompViewDC06 *)(*list)[i])->techBase & 4)
               if (!(((CompViewDC06 *)(*list)[i])->techBase & ~4))
                  ((CompViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 4:
            if (((CompViewDC06 *)(*list)[i])->techBase & 2)
               if (!(((CompViewDC06 *)(*list)[i])->techBase & ~2))
                  ((CompViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 5:
            if (((CompViewDC06 *)(*list)[i])->techBase & 1)
               if (!(((CompViewDC06 *)(*list)[i])->techBase & ~1))
                  ((CompViewDC06 *)(*list)[i])->allowed = allow;
            break;
         case 0x14:
            if (((CompViewDC06 *)(*list)[i])->allowed == allow)
               globalConsole->printf("%d, %s", ((CompViewDC06 *)(*list)[i])->id, dcGetString(((CompViewDC06 *)(*list)[i])->nameTag));
            break;
      }
   }
}
break;
