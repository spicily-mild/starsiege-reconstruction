// written (dc04 2026-12-03), retail 0x4157eb, 299 B. flyerExhaust(shapeT, shapeNT, numSources): two shape names at +0x188/+0x1a8 (the second = the first when omitted),
// the source count (last argument) at +0x1c8 and the 4 x 12 B offsets at +0x1cc cleared (count > 4: count = 0). Names GUESS 0.3. STAND-IN local view.
if (argc < 3 || argc > 4)
{
   con->printf("flyerExhaust(shapeT,shapeNT,numSources)");
   break;
}
{
   struct FX { char p0[0x188]; char shapeT[0x20]; char shapeNT[0x20]; int count; char offsets[48]; };
   strcpy(((FX *)F(this)->curFlyer)->shapeT, argv[1]);
   if (argc == 4)
      strcpy(((FX *)F(this)->curFlyer)->shapeNT, argv[2]);
   else
      strcpy(((FX *)F(this)->curFlyer)->shapeNT, ((FX *)F(this)->curFlyer)->shapeT);
   ((FX *)F(this)->curFlyer)->count = atoi(argv[argc - 1]);
   if (((FX *)F(this)->curFlyer)->count <= 4)
      memset(((FX *)F(this)->curFlyer)->offsets, 0, ((FX *)F(this)->curFlyer)->count * 12);
   else
      ((FX *)F(this)->curFlyer)->count = 0;
}
break;
