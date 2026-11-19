typedef unsigned short UInt16;
extern void wr(int, void *);
struct B { UInt16 b; B() { b = 0; } B(UInt16 s) { b = s; } operator unsigned int() const { return b; } };
struct B2 { UInt16 b; B2(UInt16 s) { char tmp[116]; b = s; } operator unsigned int() const { return b; } };
struct B3 { UInt16 b; B3(UInt16 s) { struct { char x[116]; } t; b = s; } operator unsigned int() const { return b; } };
struct B4 { UInt16 b; B4(UInt16 s) { char m[] = "abc"; b = s; } operator unsigned int() const { return b; } };
struct Img { UInt16 f; B g() const { return B(f); } B2 g2() const { return B2(f); } B3 g3() const { return B3(f);} B4 g4() const { return B4(f);} };
void fa(Img &im) { UInt16 t = im.g() & 0x3f; wr(2, &t); }
void fb(Img &im) { UInt16 t = im.g2() & 0x3f; wr(2, &t); }
void fc(Img &im) { UInt16 t = im.g3() & 0x3f; wr(2, &t); }
void fd(Img &im) { UInt16 t = im.g4() & 0x3f; wr(2, &t); }
