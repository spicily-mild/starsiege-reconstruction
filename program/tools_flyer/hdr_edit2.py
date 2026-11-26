p='recon/include/flyer_p.h'
s=open(p).read()
if 'getEyePosition' not in s:
    s=s.replace("   static VehicleDef *findDef","""   virtual Point3F getEyePosition();                        // slot 72, 0x439330
   virtual void setMode(int newMode);                       // slot 55, 0x43ab60
   float  sub_43b194();                                     // 0x43b194 (GUESS 0.1: a float of the vehicle definition, +0x220)
   float  sub_43b1a4();                                     // 0x43b1a4 (+0x224)
   float  sub_43b1b4();                                     // 0x43b1b4 (+0x228)
   static VehicleDef *findDef""",1)
    open(p,'w').write(s)
print('header ok')
s=open(p).read()
if 'f220' not in s:
    s=s.replace("   Point3F podOffset[4];                 // +0x1cc\n","   Point3F podOffset[4];                 // +0x1cc\n   char   padFD2[0x220 - 0x1fc];\n   float  f220, f224, f228;              // +0x220.. (GUESS 0.1: read by 0x43b194, 0x43b1a4, 0x43b1b4)\n")
    open(p,'w').write(s)
print('header ok 2')
