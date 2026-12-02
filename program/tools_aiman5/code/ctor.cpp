#include <string.h>
template<int N> struct Clr { char b[N]; Clr() { memset(this, 0, N); } };
class Nav {
public:
   float unk00, unk04; bool unk08; char p9[3];
   Clr<0x38> s0c; Clr<0x34> s44; Clr<0x28> s78; 
   Clr<0x44> sa0;
   Clr<0x1c> se4;
   Clr<0x70> s100; Clr<0xc> s170; Clr<0x18> s17c; Clr<4> s194; Clr<2> s198; char p[2];
   Nav();
   void sub_42d834(bool);
};
Nav::Nav()
{
   unk00 = 0; unk04 = 0;
   sub_42d834(false);
   unk08 = false;
}
