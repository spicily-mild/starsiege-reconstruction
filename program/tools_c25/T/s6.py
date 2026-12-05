PRE = '''struct Bq { int pad[12]; int attribute; int pad2; int w, h; int getHeight() { return h; } int gh2() const { return h; } int gh3() const { int r = h; return r; } int gh4() const { return this->h; } };
inline int freeH(const Bm *b) { return b->h; }
struct BMA2 { Bm **array; int x; int indexRemap; int numBitmaps; int getRealIndex(int) const;
  Bm *gb(int in) const { if (!indexRemap) return array[in]; int ndx = getRealIndex(in); return ndx == -1 ? 0 : array[ndx]; }
  Bm *gb2(int in) const { Bm *r; if (!indexRemap) r = array[in]; else { int ndx = getRealIndex(in); if (ndx == -1) r = 0; else r = array[ndx]; } return r; } };
struct R2 { BMA2 *o; BMA2 *get() const { return o; } };
'''
FUNCS = [
 ('q0', 'exty = bma->get()->getBitmap(13)->getHeight();'),
 ('q1', 'exty = freeH(bma->get()->getBitmap(13));'),
 ('q2', 'BMA *a = bma->get(); exty = a->getBitmap(13)->getHeight();'),
 ('q3', 'BMA *a = bma->get(); Bm *b = a->getBitmap(13); exty = b->getHeight();'),
 ('q4', 'exty = (*bma->get()).getBitmap(13)->getHeight() + 0;'),
 ('q5', 'exty = bma->get()->getBitmap(13)->getHeight() + exty2;'),
 ('q6', 'exty = bma->get()->getBitmap(tag)->getHeight();'),
]
