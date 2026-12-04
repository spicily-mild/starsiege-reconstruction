// written (dc04 2026-12-03), retail 0x41445b, 164 B. hercPos(...): +0x70 f, +0x74 = -3 * f70 (retail 0x4188c8 = -3.0f), +0x78/+0x7c/+0x80, +0x19c/+0x1a0 ratios (names GUESS 0.2). STAND-IN local view.
if (F(this)->curHerc == 0)
{
   con->printf("must do newHerc first");
   break;
}
{
   struct HP { char p0[0x70]; float f70, f74, f78, f7c, f80; char p84[0x19c - 0x84]; float f19c, f1a0; };
   ((HP *)F(this)->curHerc)->f70 = atof(argv[1]);
   ((HP *)F(this)->curHerc)->f74 = -3.0f * ((HP *)F(this)->curHerc)->f70;
   ((HP *)F(this)->curHerc)->f78 = atof(argv[2]);
   ((HP *)F(this)->curHerc)->f7c = atof(argv[3]);
   ((HP *)F(this)->curHerc)->f80 = atof(argv[4]);
   ((HP *)F(this)->curHerc)->f19c = ((HP *)F(this)->curHerc)->f78 / ((HP *)F(this)->curHerc)->f7c;
   ((HP *)F(this)->curHerc)->f1a0 = ((HP *)F(this)->curHerc)->f78 / ((HP *)F(this)->curHerc)->f80;
}
break;
