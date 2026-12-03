struct Big { int a[29]; };
class BS { unsigned short b; public: BS(){b=0;} BS(unsigned short s){b=s;} operator unsigned int() const {return b;} };
inline Big mk() { Big r; return r; }
struct Img { int pad; BS flags;
  BS fa() { Big x = mk(); return flags; }
  BS fb() { Big r; return flags; }
  BS fc() { Big r; BS q = flags; return q; }
};
extern void g(int); extern void gp(void *, int);
void __fastcall f2(Img *i, int *q) { int a = q[0]; gp(&a, 4); { unsigned short t = i->fa() & 0x3f; gp(&t, 2); } }
void __fastcall f3(Img *i, int *q) { int a = q[0]; gp(&a, 4); { unsigned short t = i->fb() & 0x3f; gp(&t, 2); } }
void __fastcall f4(Img *i, int *q) { int a = q[0]; gp(&a, 4); { unsigned short t = i->fc() & 0x3f; gp(&t, 2); } }
