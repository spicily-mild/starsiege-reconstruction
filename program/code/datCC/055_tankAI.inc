// written (dc04 2026-12-03), retail 0x415187, 256 B. tankAI(ai names, up to 4: +0x90/+0xb0/+0xd0/+0xf0, 0x20 B each; names GUESS 0.2). STAND-IN local view.
{
   struct AB { char p0[0x90]; char a[0x20]; char b[0x20]; char c[0x20]; char d[0x20]; };
   strcpy(((AB *)F(this)->curTank)->a, argv[1]);
   if (argc > 2)
      strcpy(((AB *)F(this)->curTank)->b, argv[2]);
   else
      ((AB *)F(this)->curTank)->b[0] = 0;
   if (argc > 3)
      strcpy(((AB *)F(this)->curTank)->c, argv[3]);
   else
      ((AB *)F(this)->curTank)->c[0] = 0;
   if (argc > 4)
      strcpy(((AB *)F(this)->curTank)->d, argv[4]);
   else
      ((AB *)F(this)->curTank)->d[0] = 0;
}
break;
