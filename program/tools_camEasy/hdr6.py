import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("class SimCameraEasy : public SimObject\n","""struct RecordHost;
StreamIO *sub_41a498(RecordHost *host, class Vehicle *v);   // 0x41a498 (as herc_p.h/tank_p.h: the recorder's stream for an object, or 0; same mangled name)
extern void sub_409dac(SimObject *cam, StreamIO *s);        // 0x409dac (GUESS 0.3, as playerPacketStream_p.h)
extern void sub_409fdc(SimObject *cam, StreamIO *s);        // 0x409fdc (GUESS 0.3, as playerPacketStream_p.h)

class SimCameraEasy : public SimObject
""",1)
s=s.replace("   void clearMode();","   void recordStart();                     // 0x409e84 (GUESS name 0.3: writes the mode and its parameters into the recording)\n   void clearMode();",1)
open(p,'w').write(s)
