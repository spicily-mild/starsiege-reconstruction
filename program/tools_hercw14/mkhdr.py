# builds recon/include/herc_w14_p.h from herc_p.h (hercw14 private header copy with additions)
s=open('recon/include/herc_p.h').read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a))
    s=s.replace(a,b)
rep("   char   pad301[0x314 - 0x301];\n","   char   pad301[3];\n   Point3F prevVel;                      // +0x304 (hercw14 GUESS 0.3: the velocity at the start of processCollision, copied from lVelocity +0x194)\n   char   pad310[4];\n")
rep("   char   pad218[0x220 - 0x218];","   char   pad218[0x21c - 0x218];\n   char   flag21c;                       // +0x21c (hercw14 GUESS 0.2: set once a collision surface was processed; tested with the damage branch)\n   char   pad21d[0x220 - 0x21d];")
rep("   char   padb38[0xb3c - 0xb38];","   float  rec38;                         // +0xb38 (hercw14 GUESS 0.3: the net time of the last state, see herc_w14.cpp unpackUpdate)")
rep("   char   padb44[0xb60 - 0xb44];","   Point3F rec44;                        // +0xb44 (hercw14: the position of the net state: copied from pos5dc.decoded)\n   Point3F rec50;                        // +0xb50 (hercw14: three 12-bit values (v*1/32 - 64))\n   float  rec5c;                         // +0xb5c (hercw14: a 6-bit signed value)")
rep("   char   padbf2[0xc34 - 0xbf2];","   char   padbf2[0xbfc - 0xbf2];\n   float  unkBfc;                        // +0xbfc (hercw14 GUESS 0.2: set to the net time rec38 when the update is the first or too far)\n   char   padc00[0xc18 - 0xc00];\n   bool   flagC18;                       // +0xc18 (hercw14 GUESS 0.3: the 'has aim' flag of the controlled branch of unpackUpdate)\n   char   padc19[0xc2c - 0xc19];\n   bool   flagC2c;                       // +0xc2c (hercw14: the contact flag, the pair of packUpdate's writeFlag(contact))\n   char   padc2d[3];\n   bool   flagC30;                       // +0xc30 (hercw14: set for the first update (no manager); the first byte of the 4-byte slot before blockC34)\n   char   padc31[0xc34 - 0xc31];")
rep("   char   padce8[0xcf4 - 0xce8];","   char   padce8[0xcf0 - 0xce8];\n   float  unkCf0;                        // +0xcf0 (the time of the last mode change; setMode herc_qd.cpp)")
rep("   void   sub_471f70(int part","   void   sub_475dc0(const Point3F *p, int id, float radius, float dmg);   // 0x475dc0 (vehicle_p.h veh5)\n   void   sub_475220(SimObject *other, const Point3F *hit);   // 0x475220 (vehicle_p.h veh5; there Vehicle *other)\n   void   sub_4757d4(SimObject *other, const Point3F *p, char applyDamage);   // 0x4757d4 (vehicle_p.h veh5)\n   void   sub_471f70(int part")
rep("   void   sub_4a298c();\n","   void   sub_4a298c();\n   virtual bool processCollision(MovementInfo *info);   // slot 46 (hercw14: 0x4a1c24; the script-table name Herc::initFromDefinition is a wrong guess: the body calls SimMovement::processCollision 0x588920)\n")
rep("   char   pad[0x78];\n   NavTarget *target78;","   char   pad[0x78];\n   void   sub_42a1e0(SimObject *obj);   // 0x42a1e0 (hercw14: aiManeuver_p.h name; a member of the real Navigator)\n   NavTarget *target78;")
rep("   int    unkCf4;","   float  unkCf4;")
rep("class Vehicle : public SimMovement\n","""// hercw14 stand-ins (GUESS 0.2): the collision image of the movement info and of an entry (read off 0x4a1c24: image +0x10 a TMat3F,
// +0x4c a shape block whose +0x44 holds the local centre) and the block +0x70 of the shape instance (a float at +4: scaled by 0.25 as a damage figure)
struct W14ImgShape { char pad[0x44]; Point3F center; };
struct W14Image { char pad0[0x10]; TMat3F xf; char pad1[0x4c - 0x10 - sizeof(TMat3F)]; W14ImgShape *shape; };
struct W14ShapeInner { float f0, f4; };
struct W14ShapeInst { char pad[0x70]; W14ShapeInner *inner; };
class Vehicle : public SimMovement\n""")
s="// hercw14 private copy of herc_p.h (nothing else includes it) with additions marked hercw14; request list in the report.\n"+s.replace("_HERC_P_H_","_HERC_W14_P_H_")
open('recon/include/herc_w14_p.h','w').write(s)
