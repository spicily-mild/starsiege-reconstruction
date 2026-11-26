p='recon/include/flyer_p.h'
s=open(p).read()
if 'FlyerTrack' not in s:
    a=s.index("// the object embedded at Flyer +0xce4")
    b=s.index("class Flyer : public Vehicle")
    s=s[:a]+"""// the object embedded at Flyer +0xce4 (GUESS 0.2 name; evidence: retail 0x43ff3c-0x440008 take it as `this`, keep three object references at +8, +0xc,
// +0x10 that they register with the owner (+0) for delete notices (SimObject::deleteNotify/clearNotify), a state word at +0x2c and a mode at +0x30)
class FlyerTrack
{
public:
   SimObject *owner;                     // +0
   int    pad04;
   SimObject *refA;                      // +8 (0x43ffd8)
   SimObject *refB;                      // +0xc (0x43ff78)
   SimObject *refC;                      // +0x10 (0x43ffa8)
   char   pad14[0x2c - 0x14];
   int    state2c;                       // +0x2c
   int    mode30;                        // +0x30
   void   sub_43ff3c();                  // 0x43ff3c (GUESS 0.2: mode 1)
   void   sub_43ff4c();                  // 0x43ff4c (GUESS 0.2: drops every reference, mode 2)
   void   setRefB(SimObject *o);         // 0x43ff78 (GUESS 0.2)
   void   setRefC(SimObject *o);         // 0x43ffa8
   void   setRefA(SimObject *o);         // 0x43ffd8
   void   onDeleteNotify(SimObject *o); // 0x440008 (GUESS 0.2: clears the reference to a deleted object)
   void   sub_43fc88(SimObject *o, const Point3F *p);   // 0x43fc88 (GUESS 0.1: 376 B, not written)
};

"""+s[b:]
    s=s.replace("FlyerNotify notifyCE4;","FlyerTrack notifyCE4;")
    s=s.replace("   static VehicleDef *findDef","   bool   sub_44006c(const SimEvent *ev);                   // 0x44006c (GUESS 0.2: hands event types 1..4 to the tracker)\n   static VehicleDef *findDef",1)
    open(p,'w').write(s)
print('header ok 3')
