// damageArea( objectId, posx, posy, posz, radius, damage ): retail 0x4b61ea. Position = the object's position (SimMovement, else SimCollideable;
// transform.p at +0xbc) + the three offsets; a SimDamageEvent (type 0x433, damageType 3 = Concussion, origin -1) goes to ssRadiusDamage 0x44bec8
// (staticShape_p.h, GUESS name 0.2; arguments pos, zero dir, table 0x6b9cc0, radius, 1000.0, event, -1, manager).
if (argc != 7)
{
   globalConsole->printf("damageArea( objectId, posx, posy, posz, radius, damage );");
   return "False";
}
{
   Point3F pos(0.0f, 0.0f, 0.0f);
   SimObject *obj = 0;
   obj = manager->findObject(argv[1]);
   if (obj)
   {
      SimMovement *mov = dynamic_cast<SimMovement *>(obj);
      if (mov)
         pos = mov->getTransform().p;
      else
      {
         SimCollideable *col = dynamic_cast<SimCollideable *>(obj);
         if (col)
            pos = col->getTransform().p;
         else
         {
            con->printf("damageArea:  illegal object");
            break;
         }
      }
   }
   SimDamageEvent ev;
   ev.origin = -1;
   ev.damageType = SimDamageEvent::Concussion;
   ev.damageValue = atof(argv[6]);
   pos.x += atof(argv[2]);
   pos.y += atof(argv[3]);
   pos.z += atof(argv[4]);
   float radius = atof(argv[5]);
   ssRadiusDamage(&pos, Point3F(0.0f, 0.0f, 0.0f), ssDamageTable, radius, 1000.0f, &ev, -1, manager);
}
break;
