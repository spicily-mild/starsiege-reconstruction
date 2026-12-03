// order 032 orbitCamera (id 7), retail 0x4b16fb, 226 B: orbitCamera(objName): the camera object "orbitCamera" is attached to the named object; a group
// (dynamic_cast SimSet, typeid 0x4024d0) goes to 0x406f34 (an empty 4-byte function in retail, simCameraOrbit.h sub_406f34() declares it WITHOUT the two
// register arguments: stand-in overload below, header request), anything else to 0x406cc0 (vehicleAttachCamera, simCameraOrbit.h, GUESS 0.2).
if (argc == 2)
{
   SimObject *obj = manager->findObject(argv[1]);
   SimObject *cam = manager->findObject("orbitCamera");
   if (obj && cam)
   {
      if (dynamic_cast<SimSet *>(obj))
         sub_406f34(cam, obj);
      else
         vehicleAttachCamera(cam, (Vehicle *)obj);
   }
   else
      con->printf("getPosition: could not find object '%s'", argv[1]);
   break;
}
con->printf("orbitCamera objName");
break;
