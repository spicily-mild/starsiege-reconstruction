// order 073 getHUDName, retail 0x4b534a, 395 B (type bits 0x4200 = vehicle kinds: Vehicle::sub_46fca4(-1); bit 0x1000 = shape: StaticShape::sub_454a78(-1))
if (argc == 2)
{
   int objId = atoi(argv[1]);   // fc_int2: retail keeps the id in a local
   SimObject *obj = manager->findObject(objId);
   if (obj)
   {
      if (obj->getType() & 0x4200)
      {
         Vehicle *veh = dynamic_cast<Vehicle *>(obj);
         if (veh)
            return (const char *)veh->sub_46fca4(-1);
      }
      else if (obj->getType() & 0x1000)
      {
         StaticShape *shape = dynamic_cast<StaticShape *>(obj);
         if (shape)
            return shape->sub_454a78(-1);
      }
   }
   return SimTagDictionary::getString(manager, 0x1fc77);
}
con->printf("GetHUDName( objectId );");
return SimTagDictionary::getString(manager, 0x1fc77);
