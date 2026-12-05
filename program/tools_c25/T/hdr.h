struct Bm { int pad[12]; int attribute; int pad2; int w, h; int getHeight() const { return h; } };
struct BMA { Bm **array; int x; int indexRemap; int numBitmaps;
  int getRealIndex(int) const;
  int getCount() const { return numBitmaps; }
  Bm *getBitmap(int in) const { if (!indexRemap) return array[in]; else { int ndx = getRealIndex(in); if (ndx == -1) return 0; else return array[ndx]; } }
};
struct Res { BMA *obj; BMA *get() const { return obj; } };
struct Mgr { Res *load(const char*, bool); };
extern void g(int); extern int h(int); extern const char *nm(Mgr*, int);
Bm *mk(int); struct Bm2 { int pad[5]; int h; int getH(); int getH2() const { return h; } };
