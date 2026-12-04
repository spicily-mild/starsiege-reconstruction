// written (dc04 2026-12-03), retail 0x415aa8, 159 B. flyerNav(maxlean, maxBank, ...) 5 columns at +0x230..+0x240 (names GUESS 0.2). STAND-IN local view.
if (argc != 6)
{
   con->printf("flyerNav: maxlean maxBank");
   break;
}
if (F(this)->curFlyer == 0)
{
   con->printf("must do new flyer first");
   break;
}
{
   struct FN { char p0[0x230]; float f230, f234, f238, f23c, f240; };
   ((FN *)F(this)->curFlyer)->f230 = atof(argv[1]);
   ((FN *)F(this)->curFlyer)->f234 = atof(argv[2]);
   ((FN *)F(this)->curFlyer)->f238 = atof(argv[3]);
   ((FN *)F(this)->curFlyer)->f23c = atof(argv[4]);
   ((FN *)F(this)->curFlyer)->f240 = atof(argv[5]);
}
break;
