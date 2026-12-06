p='recon/include/flyer_w15_p.h'
s=open(p).read()
s=s.replace("   int    pad04;\n","   char   flag04;                        // +4 (flyerw15 GUESS 0.2: tested by 0x43a9f0; was int pad04)\n   char   pad05[3];\n",1)
s=s.replace("   int    mode30;                        // +0x30\n","   int    mode30;                        // +0x30\n   int    pad34;                         // +0x34 (flyerw15)\n   int    mode38;                        // +0x38 (flyerw15 GUESS 0.2: tested with mode30 by 0x43a9f0)\n",1)
s=s.replace("   void   sub_43a9f0(void *a, int b, float c, float d);     // 0x43a9f0 (flyerw15 GUESS 0.2: impact damage / crash event)","   void   sub_43a9f0(const Point3F *pos, float vn, float dotC);   // 0x43a9f0 (flyerw15 GUESS 0.3: crash damage / message 0x15 after a hit)")
s=s.replace("struct FlyerHullAxis","struct W15ShapeInner { float f0, f4; };\nstruct W15ShapeInst { char pad[0x70]; W15ShapeInner *inner; };   // obj594 viewed as in herc_w14_p.h (+0x70 -> +4 float)\nstruct FlyerHullAxis",1)
open(p,'w').write(s)
