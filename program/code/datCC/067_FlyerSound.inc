// written (dc04 2026-12-03), retail 0x415b47, 188 B. flyerSound(startup, shutdown, fly, damagedFly) sound ids at +0x1fc..+0x208 (names GUESS 0.3, from the usage string). STAND-IN local view.
if (argc != 5)
{
   con->printf("flyerSound: startup shutdown fly damagedFly");
   break;
}
if (F(this)->curFlyer == 0)
{
   con->printf("must do new flyer first");
   break;
}
{
   struct FS { char p0[0x1fc]; int startup, shutdown, fly, damagedFly; };
   ((FS *)F(this)->curFlyer)->startup = atoi(argv[1]);
   ((FS *)F(this)->curFlyer)->shutdown = atoi(argv[2]);
   ((FS *)F(this)->curFlyer)->fly = atoi(argv[3]);
   ((FS *)F(this)->curFlyer)->damagedFly = atoi(argv[4]);
}
break;
