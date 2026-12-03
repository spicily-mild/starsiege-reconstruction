// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446370 turretScore (GUESS name 0.2), 164 B incl. four float constants).
// A piecewise score of a value a: 0.5 outside the band (e, d) around c, else a is rescaled to 0..1 by the distance to the band edge and mapped
// through a two-piece curve with its knee at b (0.18 at the knee, 0.5 at the middle is the neutral value). Arguments are all floats, stdcall (ret 0x14).
float __stdcall turretScore(float a, float b, float c, float d, float e)
{
   if (a <= c)
   {
      if (a <= e)
         return 0.5f;
      a = (c - a) / (c - e);
   }
   else
   {
      if (a >= d)
         return 0.5f;
      a = (a - c) / (d - c);
   }
   if (a <= b)
      return 0.18f * a / b;
   return (a - b) / (1.0f - b) * 0.32f + 0.18f;
}
