// scratch (lead, 2026-12-02): the constructor 0x425c98 as nested member structs with implicit constructors (a Point3F inside) and
// one memset per struct in the body. A clone class: only the constructor's shape is compared.
#include <string.h>
#include <ml.h>
#include <bitset.h>

class NavT
{
public:
   float unk00;
   float unk04;
   bool  unk08;
   struct SA { int vehicle; char pad[0x34]; } a;                    // +0x0c, 0x38
   struct SB { Point3F pos; char pad[0x34 - 12]; } b;               // +0x44, 0x34
   struct SC { int target, target7c; Point3F pos80; char pad[0x28 - 20]; } c;   // +0x78, 0x28
   struct SD { char pad[0x34]; int unkD4; Point3F unkD8; } d;       // +0xa0, 0x44
   struct SE { int maneuver; char pad[0x18]; } e;                   // +0xe4, 0x1c
   struct SF { BitSet32 flags; char pad[0x6c]; } f;                 // +0x100, 0x70
   struct SG { char pad[0xc]; } g;                                  // +0x170, 0xc
   struct SH { Point3F p; char pad[0xc]; } h;                       // +0x17c, 0x18
   struct SI { bool b194, b195, b196, b197; } i;                    // +0x194, 4
   struct SJ { bool b198, b199; } j;                                // +0x198, 2
   NavT();
   void sub_42d834(bool);
};

NavT::NavT()
{
   memset(&a, 0, sizeof(a));
   memset(&b, 0, sizeof(b));
   memset(&c, 0, sizeof(c));
   memset(&d, 0, sizeof(d));
   memset(&f, 0, sizeof(f));
   memset(&e, 0, sizeof(e));
   memset(&g, 0, sizeof(g));
   memset(&h, 0, sizeof(h));
   memset(&i, 0, sizeof(i));
   memset(&j, 0, sizeof(j));
   unk00 = 0.0f;
   unk04 = 0.0f;
   i.b194 = true;
   i.b195 = true;
   i.b196 = true;
   sub_42d834(false);
   unk08 = false;
   d.unkD4 = 0;
   d.unkD8.set(0.0f, 0.0f, 0.0f);
}
