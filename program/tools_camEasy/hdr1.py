import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("   SimObject *target;      // +0x4c\n","   int    mode;            // +0x4c (0..5: which camera mode the tick 0x409878 runs; 0 = none, set by the 0x40b30c.. starters; GUESS 0.4)\n")
s=s.replace("   char   paddc[0x104 - 0xdc];\n","""   SimObject *obj1;        // +0xdc (deleteNotify keeps it valid: 0x40b2ac; onDeleteNotify tests +0xdc and +0xe0)
   SimObject *obj2;        // +0xe0
   int    unke4;           // +0xe4
   float  unke8;           // +0xe8
   Point3F pa;             // +0xec
   Point3F pb;             // +0xf8   (0xdc..0x104 = 0x28 B are cleared together by the unmount event)
""")
s=s.replace("//   0x04c SimObject *target   (set to 0 by 0x403/0x415; the mount event 0x414 tests it)","//   0x04c int mode            (cleared by 0x402/0x415; the mount event 0x414 tests it; the tick 0x409878 switches on 0..5)")
s=s.replace("//   0x104, 0x17c","//   0x0dc SimObject *obj1, 0x0e0 *obj2 (0x40b2ac sets both with deleteNotify), 0x0e4 int, 0x0e8 float, 0x0ec Point3F, 0x0f8 Point3F (the 0x40b30c..0x40b4c4 starters)\n//   0x104, 0x17c")
s=s.replace("   bool onEasyEvent(const SimEvent *event);   // 0x40b5d0 (GUESS name 0.2: the event 0x447)\n","   bool onEasyEvent(const SimEvent *event);   // 0x40b5d0 (GUESS name 0.2: the event 0x447)\n   bool onSimObjectTransformQuery(SimObjectTransformQuery *q);   // 0x409860\n   void tick();                            // 0x409878 (GUESS name 0.3)\n   void onDeleteNotify(SimObject *object);   // slot 18, 0x40a1cc\n   void clearMode();                       // 0x40a1ac (GUESS name 0.3)\n")
open(p,'w').write(s)
