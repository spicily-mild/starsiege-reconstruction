p='recon/include/esBeamRenderImage_p.h'
s=open(p).read()
s=s.replace("#include <bitstream.h>","#include <bitstream.h>\n#include <shieldState.h>\n#include <simDamageEv.h>\n#include <math.h>",1)
s=s.replace("   int ff0;                           // +0xf0","   float ff0;                         // +0xf0 (a float: 0x492cf8 computes fabs(data->f6c - ff0); resetState only zeroes it)")
s=s.replace("   char pad5c[0x6c - 0x5c];\n","   char pad5c[0x68 - 0x5c];\n   float f68;                         // +0x68 (momentum scale - 1, 0x492cf8)\n",1)
s=s.replace("   char pad7c[0xa4 - 0x7c];","   char pad7c[0x94 - 0x7c];\n   float f94, f98;                    // +0x94/+0x98: damage at age fraction 1 / 0 (0x492cf8)\n   char pad9c[0xa4 - 0x9c];",1)
s=s.replace("class ESBeam : public SimContainer","""// what 0x492cf8 reads from the object it hit and from the beam's target (GUESS 0.3: a vehicle-like SimMovement; type bits 2, 0x200, 0x800000)
class BeamVictim : public BeamTarget
{
public:
   char pad_c8[0x360 - 0xc8];
   unsigned char b360;                // +0x360 (read when type & 0x800000)
   char pad361[0x428 - 0x361];
   int i428;                          // +0x428 (read when type & 0x200)
   char pad42c[0xa04 - 0x42c];
   ShieldState shield;                // +0xa04 (getLevelFraction, as ShieldState_p2)
};

// the collision record 0x492cf8 receives (GUESS 0.3, resembles Tribes' SimCollisionInfo: +4 the object hit); the hit block of 0x492f58 starts at +0x1c
struct BeamCollision
{
   int pad0;
   BeamVictim *obj;                   // +4
   char pad8[0x1c - 8];
   BeamHit hit;                       // +0x1c
};

class ESBeam : public SimContainer""",1)
s=s.replace("   BeamTarget *target;                // +0x530","   BeamVictim *target;                // +0x530")
s=s.replace("   void spawnExplosion(","   void sub_492cf8(BeamCollision *ev);   // 0x492cf8\n   void spawnExplosion(",1)
open(p,'w').write(s)
