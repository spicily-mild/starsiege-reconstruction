// written (dc04 2026-12-03), retail 0x414e80, 213 B. TankBase(id, name, tag, ...): same layout as hercBase (names GUESS 0.2). STAND-IN local view of the definition.
{
   struct DB { char p0[0x10]; int id; char name[5]; char tag[0x58 - 0x19]; float f58, f5c, f60; int i64; float f68; };
   ((DB *)F(this)->curTank)->id = atoi(argv[1]);
   strcpy(((DB *)F(this)->curTank)->name, argv[2]);
   strcpy(((DB *)F(this)->curTank)->tag, argv[3]);
   ((DB *)F(this)->curTank)->f58 = atof(argv[4]);
   ((DB *)F(this)->curTank)->f5c = atof(argv[5]);
   ((DB *)F(this)->curTank)->f68 = atof(argv[6]);
   ((DB *)F(this)->curTank)->i64 = atoi(argv[7]);
   ((DB *)F(this)->curTank)->f60 = atof(argv[8]);
}
break;
