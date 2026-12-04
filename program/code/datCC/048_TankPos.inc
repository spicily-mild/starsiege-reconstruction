// written (dc04 2026-12-03), retail 0x414f55, 160 B. TankPos(...): like hercPos but +0x74 = -f70 and the ratios at +0x194/+0x198 (names GUESS 0.2). STAND-IN local view.
if (F(this)->curTank == 0)
{
   con->printf("must do newTank first");
   break;
}
{
   struct TP { char p0[0x70]; float f70, f74, f78, f7c, f80; char p84[0x194 - 0x84]; float f194, f198; };
   ((TP *)F(this)->curTank)->f70 = atof(argv[1]);
   ((TP *)F(this)->curTank)->f74 = -((TP *)F(this)->curTank)->f70;
   ((TP *)F(this)->curTank)->f78 = atof(argv[2]);
   ((TP *)F(this)->curTank)->f7c = atof(argv[3]);
   ((TP *)F(this)->curTank)->f80 = atof(argv[4]);
   ((TP *)F(this)->curTank)->f194 = ((TP *)F(this)->curTank)->f78 / ((TP *)F(this)->curTank)->f7c;
   ((TP *)F(this)->curTank)->f198 = ((TP *)F(this)->curTank)->f78 / ((TP *)F(this)->curTank)->f80;
}
break;
