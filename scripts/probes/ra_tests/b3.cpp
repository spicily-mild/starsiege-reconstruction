#include <bitset.h>
extern void wr(int, void *);
struct Img { BitSet16 flags; BitSet16 flagsGet() const { return flags; } };
void pre(){ char s[] = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"; wr(1, s); }
void fb(Img &im) { { BitSet16 t = im.flagsGet() & 0x3f; wr(2, &t); } }
void fc(Img &im) { BitSet16 faces = im.flags; wr(2, &faces); }
