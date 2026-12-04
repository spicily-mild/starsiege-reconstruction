// order 037 getPosition, retail 0x4b211f, 789 B. Tribes c_getPosition(object) is the older form; retail 1.000 is
// "getPosition(%object, [ x | y | z | rot ])": argc 2 prints "(x, y, z, zrot = deg) name" and returns "x y z"; argv[2][0] picks one value.
// The transform comes from the object itself when its type mask (+0x48) has bits 0x3200 (a SimMovement-like object, transform at +0x94), else from a
// SimObjectTransformQuery (type 0x401, processQuery = vtable slot 9, tmat at +4 of the query). Struct below is a local view (GUESS 0.2, as BeamTarget).
{
   if (argc == 1)
   {
      globalConsole->printf("getPosition(%%object, [ x | y | z | rot ])");
      break;
   }
   struct PosView : public SimContainer
   {
      TMat3F tm;                                  // +0x94
      const BitSet32 &typeMask() { return type; }   // +0x48 (as BeamTarget)
   };
   PosView *obj = (PosView *)manager->findObject(argv[1]);
   if (!obj)
   {
      globalConsole->printf("getPosition() can't find object \"%s\"", argv[1]);
      break;
   }
   TMat3F mat;
   if ((obj->typeMask() & 0x3200))   // fearcc: a BitSet32 copy + (& 0x3200), a ref temp and .test() were tried: retail copies through two temps (mov R,[tmp]; test R,0x32), all variants read worse whole-function (68.9%)
      mat = obj->tm;
   else
   {
      SimObjectTransformQuery query;
      if (obj->processQuery(&query))
         mat = query.tmat;
      else
         mat.identity();
   }
   if (argc == 2)
   {
      con->printf("(%6.3f, %6.3f, %6.3f, zrot = %6.3f) %s", mat.p.x, mat.p.y, mat.p.z, tmatHeading(&mat) * 57.29577951308232, argv[1]);
      sprintf((char *)this + 0xe, "%f %f %f", mat.p.x, mat.p.y, mat.p.z);
   }
   else switch (argv[2][0])
   {
      case 'X': case 'x':
         sprintf((char *)this + 0xe, "%f", mat.p.x);
         break;
      case 'Y': case 'y':
         sprintf((char *)this + 0xe, "%f", mat.p.y);
         break;
      case 'Z': case 'z':
         sprintf((char *)this + 0xe, "%f", mat.p.z);
         break;
      case 'R': case 'r':
         sprintf((char *)this + 0xe, "%f", tmatHeading(&mat));
         break;
      case 'D': case 'd':
         sprintf((char *)this + 0xe, "%f", tmatHeading(&mat) * 57.29577951308232);
         break;
      default:
         sprintf((char *)this + 0xe, "%f", 0.0);
   }
   return (char *)this + 0xe;
}
