// order 144 dist (id 148), retail 0x4ba7a7, 270 B: the distance of two points given as "x y z" strings (retail copies the first point, subtracts, calls Point3F::lenf 0x64d6b0)
if (argc == 3)
{
   Point3F a, b;
   sscanf(argv[1], "%f %f %f", &a.x, &a.y, &a.z);
   sscanf(argv[2], "%f %f %f", &b.x, &b.y, &b.z);
   Point3F d = a;
   sprintf((char *)this + 0xe, "%f", (d -= b).lenf());
   return (char *)this + 0xe;
}
globalConsole->printf("dist(<x y z>, <x y z>);");
return "false";
