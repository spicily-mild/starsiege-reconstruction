// written (dc04 2026-12-03), retail 0x4155a9, 213 B. FlyerBase(id, name, tag, ...): same layout as hercBase (names GUESS 0.2). STAND-IN local view of the definition.
{
   struct DB { char p0[0x10]; int id; char name[5]; char tag[0x58 - 0x19]; float f58, f5c, f60; int i64; float f68; };
   ((DB *)F(this)->curFlyer)->id = atoi(argv[1]);
   strcpy(((DB *)F(this)->curFlyer)->name, argv[2]);
   strcpy(((DB *)F(this)->curFlyer)->tag, argv[3]);
   ((DB *)F(this)->curFlyer)->f58 = atof(argv[4]);
   ((DB *)F(this)->curFlyer)->f5c = atof(argv[5]);
   ((DB *)F(this)->curFlyer)->f68 = atof(argv[6]);
   ((DB *)F(this)->curFlyer)->i64 = atoi(argv[7]);
   ((DB *)F(this)->curFlyer)->f60 = atof(argv[8]);
}
break;
