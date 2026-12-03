// order 044 snow, retail 0x4b2d07, 430 B. DRAFT BELOW IS DISABLED: it needs #include "snowfall.h" in fearPlugin_cc.cpp (request; I may not edit that file).
// Enable by removing the /* */ and the break below once the include exists.
{
   Snowfall *snow = dynamic_cast<Snowfall *>(manager->findObject(0x274));
   if (!snow)
   {
      snow = new Snowfall;
      manager->addObject(snow);
   }
   if (argc != 2 && argc != 4)
   {
      con->printf("snow:  intensity [wind-x wind-y]");
      break;
   }
   float intensity;
   Point3F wind(0, 0, 0);
   sscanf(argv[1], "%f", &intensity);
   if (argc > 2)
   {
      sscanf(argv[2], "%f", &wind.x);
      sscanf(argv[3], "%i", &wind.y);
   }
   snow->setIntensity(intensity);
   if (IsEqual(intensity, 0.0f))
      snow->setRendering(false);
   else
      snow->setRendering(true);
   snow->setWind(wind);
}
break;
