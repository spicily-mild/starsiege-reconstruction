p='recon/include/flyer_p.h'
s=open(p).read()
if 'FlyerDef' not in s:
    s=s.replace("class Flyer : public Vehicle","""// the Flyer vehicle definition (retail 0x4421d4 setVehicleType reads +0x1c8 the pod count and +0x1cc.. a Point3F per pod, 12 B each; GUESS 0.3 names)
class FlyerDef : public VehicleDef
{
public:
   char   padFD[0x1c8 - sizeof(VehicleDef)];
   int    numPods;                       // +0x1c8
   Point3F podOffset[4];                 // +0x1cc
};

class Flyer : public Vehicle""")
    s=s.replace("   char   padC42[0xf50 - 0xc42];","""   char   padC42[0xd68 - 0xc42];
   char   flagD68;                       // +0xd68 (cleared by setVehicleType; GUESS 0.2)
   char   padD69[0xd74 - 0xd69];
   unsigned char *podPart[4];            // +0xd74 (Damage parts found by id table 0x6b9704; 0 when the shape has none; GUESS 0.3)
   unsigned char *partD84;               // +0xd84 (the part 0x32; GUESS 0.2)
   unsigned char *partD88[4];            // +0xd88 (the parts of id table 0x6b9714; GUESS 0.3)
   char   padD98[0xee8 - 0xd98];
   int    podZero[12];                   // +0xee8 (the first numPods are cleared; GUESS 0.2)
   Point3F podPos[4];                    // +0xf18 (pod node positions; GUESS 0.3)
   int    unkF48;                        // +0xf48
   TS::ShapeInstance::Thread *thread;   // +0xf4c (GUESS 0.3: a thread created on the shape instance)""")
    s=s.replace("   static VehicleDef *findDef","   virtual void setVehicleType(int id);                     // slot 64, 0x4421d4\n   static VehicleDef *findDef")
    open(p,'w').write(s)

s=open('recon/include/flyer_p.h').read()
s=s.replace("unsigned char *podPart[4];","int podPart[4];").replace("unsigned char *partD84;","int partD84;").replace("unsigned char *partD88[4];","int partD88[4];")
open('recon/include/flyer_p.h','w').write(s)

s=open('recon/include/flyer_p.h').read()
if 'onSimMessageEvent' not in s:
    s=s.replace("class Flyer : public Vehicle","""// the object embedded at Flyer +0xce4 (GUESS 0.2): retail 0x43760c hands it the deleted object (function 0x440008, 100 B, clears references to it)
struct FlyerNotify { char pad[4]; void sub_440008(SimObject *o); };   // 0x440008 (GUESS 0.2; size unknown)

class Flyer : public Vehicle""",1)
    s=s.replace("   static VehicleDef *findDef","""   virtual void onDeleteNotify(SimObject *);                // slot 18, 0x43760c
   virtual void onRemove();                                 // slot 14, 0x4381b4
   virtual int vfunc61();                                   // slot 61, 0x4391a8
   virtual bool vfunc65();                                  // slot 65, 0x4391c8
   bool   onSimMessageEvent(const SimMessageEvent *ev);     // 0x4386cc (processEvent case 0x401)
   void   sub_4379bc(int a);                                // 0x4379bc (GUESS 0.1: stops and releases the vehicle's sounds; called by onRemove with 0)
   void   sub_43c3cc();                                     // 0x43c3cc (GUESS 0.1: the 0x401 message handler)
   bool   sub_46ab2c(const SimMessageEvent *ev);            // 0x46ab2c (a Vehicle member in retail)
   static VehicleDef *findDef""",1)
    s=s.replace("   char   padC42[0xd68 - 0xc42];","   char   padC42[0xce4 - 0xc42];\n   FlyerNotify notifyCE4;                // +0xce4\n   char   padCE8[0xd68 - 0xce8];")
    open('recon/include/flyer_p.h','w').write(s)
