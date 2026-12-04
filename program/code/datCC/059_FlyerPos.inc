// written (dc04 2026-12-03), retail 0x41567e, 160 B. FlyerPos(...): +0x70, +0x22c, +0x210/+0x214/+0x218 (+0x7c copies +0x218), +0x21c (names GUESS 0.2). STAND-IN local view.
if (F(this)->curFlyer == 0)
{
   con->printf("must do newFlyer first");
   break;
}
{
   struct FP { char p0[0x70]; float f70; char p74[0x7c - 0x74]; int i7c; char p80[0x210 - 0x80]; float f210, f214; int i218; float f21c; char p220[0x22c - 0x220]; float f22c; };
   ((FP *)F(this)->curFlyer)->f70 = atof(argv[1]);
   ((FP *)F(this)->curFlyer)->f22c = atof(argv[2]);
   ((FP *)F(this)->curFlyer)->f210 = atof(argv[3]);
   ((FP *)F(this)->curFlyer)->f214 = atof(argv[4]);
   ((FP *)F(this)->curFlyer)->i218 = atof(argv[5]);
   ((FP *)F(this)->curFlyer)->i7c = ((FP *)F(this)->curFlyer)->i218;
   ((FP *)F(this)->curFlyer)->f21c = atof(argv[6]);
}
break;
