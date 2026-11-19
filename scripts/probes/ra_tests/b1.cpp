#include <bitset.h>
struct Img { BitSet16 flags; BitSet16 flagsGet() const { return flags; } const BitSet16 &flagsRef() const { return flags; } };
extern void wr(int, void *);
void fa(Img &im) { { UInt16 t = im.flagsGet() & 0x3f; wr(2, &t); } }
void fb(Img &im) { { BitSet16 t = im.flagsGet() & 0x3f; wr(2, &t); } }
void fc(Img &im) { { BitSet16 t; t = im.flagsGet() & 0x3f; wr(2, &t); } }
void fd(Img &im) { { BitSet16 t = im.flagsGet(); wr(2, &t); } }
void fe(Img &im) { { BitSet16 t(im.flags); wr(2, &t); } }
void ff(Img &im) { { UInt16 t = im.flags & 0x3f; wr(2, &t); } }
void fg(Img &im) { { UInt16 t = im.flagsRef() & 0x3f; wr(2, &t); } }
