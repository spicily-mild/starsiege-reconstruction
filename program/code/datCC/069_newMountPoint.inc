// written (dc04 2026-12-03), retail 0x415c12, 439 B. newMountPoint(id, size S/M/L, damagePart, componentType...): finds or creates the 16 B record `id` in the
// current vehicle's mount vector (+0x44; at most 12), makes it current (DatPlugin +0x14: no header names it) (names GUESS 0.3). STAND-IN: raw +0x14.
{
   int damagePartId(const char *name);                  // 0x462280 (esDamage_p1.cpp)
   unsigned componentTypeFromName(const char *name);    // 0x41922c (compType_p1.cpp)
   Vector<MountPointDefinition> *vec = F(this)->curVehicleHard;   // MountPointDefinition = int w[4]: [0] id, [1] size, [2] damage part, [3] part|component mask (GUESS 0.3)
   if (vec->size() >= 12)
   {
      con->printf("newMountPoint: vehicle already has the max # of mount points (%d)", 12);
      break;
   }
   int defId = atoi(argv[1]);
   int i;
   MountPointDefinition *rec = 0;
   for (i = 0; i < vec->size(); i++)
      if ((*vec)[i].w[0] == defId)
         rec = &(*vec)[i];
   if (!rec)
   {
      vec->increment();
      rec = &(*vec)[vec->size() - 1];
      memset(rec, 0, sizeof(MountPointDefinition));
      rec->w[0] = defId;
   }
   switch (argv[2][0])
   {
      case 'S': case 's': rec->w[1] = 0; break;
      case 'M': case 'm': rec->w[1] = 1; break;
      case 'L': case 'l': rec->w[1] = 2; break;
      default: rec->w[1] = 3; break;
   }
   rec->w[2] = damagePartId(argv[3]);
   rec->w[3] = 0;
   int j;
   for (j = 4; j < argc; j++)
      rec->w[3] |= componentTypeFromName(argv[j]);
   *(MountPointDefinition **)((char *)this + 0x14) = rec;
}
break;
