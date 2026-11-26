import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("   void setTarget(SimObject *t);           // 0x409554 (GUESS name 0.3)\n","""   void setTarget(SimObject *t);           // 0x409554 (GUESS name 0.3)
   bool onEasyEvent(const SimEvent *event);   // 0x40b5d0 (GUESS name 0.2: the event 0x447)
   bool onSimObjectTransformQuery(SimObjectTransformQuery *q);   // 0x409860
   void tick();                            // 0x409878 (GUESS name 0.3)
   void onDeleteNotify(SimObject *object);   // slot 18, 0x40a1cc
   void clearMode();                       // 0x40a1ac (GUESS name 0.3)
""")
open(p,'w').write(s)
