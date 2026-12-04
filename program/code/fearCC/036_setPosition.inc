// order 036 setPosition, retail 0x4b1b33, 1516 B. Tribes c_setPosition(object,pos) is the older form; retail 1.000 takes
// "setPosition objName x y z [zrot [xrot]]" (strings at 0x6cabc5.., 0x6cabd4, 0x6cabfc), builds the matrix with inline preRotateX/Z, posts a new SimObjectTransformEvent with postCurrentEvent (slot 0x54).
if (argc > 4)
{
   Point3F pos;
   float zrot = 0, xrot = 0;   // GUESS names: -0x1a8 (argv[5]) is the z angle, -0x1ac (argv[6]) the x angle
   sscanf(argv[2], "%f", &pos.x);
   sscanf(argv[3], "%f", &pos.y);
   sscanf(argv[4], "%f", &pos.z);
   if (argc > 5)
      sscanf(argv[5], "%f", &zrot);
   if (argc > 6)
      sscanf(argv[6], "%f", &xrot);
   zrot = 0.017453292f * zrot;   // 0x4bb72c, degrees to radians (GUESS)
   xrot = 0.017453292f * xrot;
   SimObject *obj = manager->findObject(argv[1]);
   if (obj)
   {
      TMat3F mat;
      mat.identity();
      mat.postRotateX(xrot);
      mat.postRotateZ(zrot);
      Point3F pcopy = pos;   // round 1 (fearcc): retail copies pos into a named temp [ebp-0x1ec] first
      Point3F pcopy2 = pcopy;   // round 2: retail postTranslate takes the point by value (second copy, [ebp-0xc6c])
      mat.postTranslate(pcopy2);
      SimObject *target = obj;   // round 3: retail copies the object pointer into [ebp-0x1f8] before the event is built
      SimEvent *ev = new SimObjectTransformEvent(mat);   // round 4: the new-expression result is stored in a temp [ebp-0x1fc] before the virtual call
      target->postCurrentEvent(ev);
   }
   else
      con->printf("setPosition: could not find object '%s'", argv[1]);
}
else
   con->printf("setPosition objName x y z [zrot [xrot]]");
break;
