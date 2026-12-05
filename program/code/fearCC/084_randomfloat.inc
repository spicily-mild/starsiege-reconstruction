// randomFloat( min, max ) (usage text says "limit"): retail 0x4b668f. rand.getFloat(min, max) (inline in retail) with max kept at least min + 0.001
// (constant 0x4bb748 = 0.001f); the result printed with "%f" as a double.
if (argc != 3)
{
   globalConsole->printf("randomFloat( limit );");
   return "0.0";
}
{
   float lo = atof(argv[1]);
   float hi = atof(argv[2]);
   float m = max(hi, lo + 0.001f);
   float r = rand.getFloat(lo, m);
   sprintf((char *)this + 0xe, "%f", r);
}
return (char *)this + 0xe;
