// written (dc02 2026-12-03), retail 0x410b34, 413 B. newFormation(name, x0, y0, rot0, x1, y1, rot1, ...): appends a ManeuverZone (0xc0 B: name, ten spots, ten rotations)
// to zoneTable (retail 0x7208f0). The 1999 script datFormation.cs: newFormation( Att2, 0,-40,0, -30,-40,0, ... ): x, y (z stays 0) and a third value
// that retail scales by 2*pi/360 (qword 0x41888c * xword 0x418894 = 1/360): written as `* 2pi / 360` (GUESS 0.4). Both error messages print on globalConsole (0x6fb57c), not on con.
// ManeuverZone / zoneTable: STAND-IN (copy of vehicleOrders.h's), see the dc02 report: needs a standins.h declaration. Names GUESS 0.3.
{
   float x, y;   // declared first: retail's x, y temps sit at [ebp-8]/[ebp-0xc], ahead of the spilled rot/spot pointers (dc_int)
   ManeuverZone zone;
   if (strlen(argv[1]) > 0x1f)
   {
      globalConsole->printf("newFormation: formation name \"%s\" is too long, %d chars max", argv[1], 0x1f);
      break;
   }
   strcpy(zone.name, argv[1]);
   int i = 2;
   int n = 0;
   float *rot = zone.value;
   Point3F *spot = zone.spot;
   for (; i < argc; i += 3)
   {
      if (n < 10)
      {
         x = atof(argv[i]);
         y = atof(argv[i + 1]);
         *spot = Point3F(x, y, 0);
         *rot = atof(argv[i + 2]) * (2 * 3.14159265358979323846) / 360.0L;
      }
      else
         globalConsole->printf("newFormation: formation \"%s\" has too many slots, %d max", argv[1], 10);
      spot++;
      rot++;
      n++;
   }
   zoneTable.push_back(zone);
}
break;
