// order 139 getVehicleNavMarkerLocation (id 146), retail 0x4ba2f4, 316 B. The marker at Vehicle +0xb1c (Vehicle::markerB1c, struct NavMarker in vehicle_m5.h) is
// answered as a SimObject: processQuery (slot 9) with a SimObjectTransformQuery (type 0x401, tmat.p at +0x2c of the query = the three floats printed)
if (argc == 2)
{
   Vehicle *veh = dynamic_cast<Vehicle *>(serverManager->findObject(atoi(argv[1])));
   if (veh && veh->markerB1c)
   {
      SimObjectTransformQuery q;
      if (((SimObject *)veh->markerB1c)->processQuery(&q))
      {
         sprintf((char *)this + 0xe, "%f %f %f", q.tmat.p.x, q.tmat.p.y, q.tmat.p.z);
         return (char *)this + 0xe;
      }
      globalConsole->printf("getVehicleNavMarkerLocation: could not process query");
   }
   else
      globalConsole->printf("getVehicleNavMarkerLocation: could not locate vehicle");
}
else
   globalConsole->printf("getVehicleNavMarkerLocation(<Vehicle ID>);");
return "false";
