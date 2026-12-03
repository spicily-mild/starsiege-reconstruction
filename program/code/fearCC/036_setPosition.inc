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
      mat.postTranslate(pos);
      obj->postCurrentEvent(new SimObjectTransformEvent(mat));
   }
   else
      con->printf("setPosition: could not find object '%s'", argv[1]);
}
else
   con->printf("setPosition objName x y z [zrot [xrot]]");
break;
