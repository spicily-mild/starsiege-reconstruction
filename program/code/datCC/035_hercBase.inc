// written (dc04 2026-12-03), retail 0x414379, 226 B. hercBase(id, name, tag, ...): fields at 0x10/0x14/0x19/0x58.. (names GUESS 0.2). STAND-IN local view of HercDefinition.
{
   struct HB { char p0[0x10]; int id; char name[5]; char tag[0x58 - 0x19]; float f58, f5c, f60; int i64; float f68; char p6c[0x198 - 0x6c]; float f198; };
   ((HB *)F(this)->curHerc)->id = atoi(argv[1]);
   strcpy(((HB *)F(this)->curHerc)->name, argv[2]);
   strcpy(((HB *)F(this)->curHerc)->tag, argv[3]);
   ((HB *)F(this)->curHerc)->f58 = atof(argv[4]);
   ((HB *)F(this)->curHerc)->f5c = atof(argv[5]);
   ((HB *)F(this)->curHerc)->f68 = atof(argv[6]);
   ((HB *)F(this)->curHerc)->i64 = atoi(argv[7]);
   ((HB *)F(this)->curHerc)->f60 = atof(argv[8]);
   ((HB *)F(this)->curHerc)->f198 = 3.0f;
}
break;
