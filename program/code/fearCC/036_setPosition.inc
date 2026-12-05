// order 036 setPosition, retail 0x4b1b33, 1516 B. Tribes c_setPosition(object,pos) is the older form; retail 1.000 takes
// "setPosition objName x y z [zrot [xrot]]" (strings at 0x6cabc5.., 0x6cabd4, 0x6cabfc), builds the matrix with inline preRotateX/Z, posts a new SimObjectTransformEvent with postCurrentEvent (slot 0x54).
if (argc > 4)
{
   float px, py, pz;   // fearcc6: retail keeps the three floats as A-region scalars ([ebp-0x19c..0x1a4], x first), not a Point3F
   float zrot = 0, xrot = 0;   // GUESS names: -0x1a8 (argv[5]) is the z angle, -0x1ac (argv[6]) the x angle
   sscanf(argv[2], "%f", &px);
   sscanf(argv[3], "%f", &py);
   sscanf(argv[4], "%f", &pz);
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
      mat.postTranslate(Point3F(px, py, pz));   // fearcc6: the inline ctor's three by-value parameters are the A temps [ebp-0x1ec..0x1f4]; the by-value Point3F is the B temp [ebp-0xc6c]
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
// fearcc6 (2026-12-04): px,py,pz as A scalars + Point3F(px,py,pz) by value: whole function 72.3% -> 81.6% (try_func.py strict), case 6 running diff -28 -> -4.
// Still one A slot short: retail has target [ebp-0x1f8], result temp of the new-expression [ebp-0x1fc] (2 uses), raw operator new result [ebp-0x200] (11 uses), in
// that order; ours allocates raw before the result/ev slot. Tried: no named ev (target then stays in a register, slots 3 -> 2, 151 EXACT), `ev` declared first,
// `postCurrentEvent(ev = new ...)`: none gives the order target, result, raw.
