// order 131 roundingErrorTest, retail 0x4b9d4d, 246 B. The 12 floats are copied from a static template at 0x6c9a44 (values decoded from it).
// The two %f arguments are the value itself and the two precision ones the value rounded to one decimal (retail pushes v, v, r, r).
{
   float vals[12] = { 10.01f, 10.02f, 10.03f, 10.04f, 10.05f, 10.06f, 10.07f, 10.08f, 10.09f, 10.044f, 10.045f, 10.046f };
   for (int i = 0; i < 12; i++)
   {
      char text[256];
      sprintf(text, "orig: %f, precision: %.1f, truncated: %f, truncated precision: %.1f", (double)vals[i], (double)vals[i],
              (double)((int)((vals[i] + 0.05f) * 10.0f) * 0.1L), (double)((int)((vals[i] + 0.05f) * 10.0f) * 0.1L));
      con->printf(text);
   }
}
return "True";
