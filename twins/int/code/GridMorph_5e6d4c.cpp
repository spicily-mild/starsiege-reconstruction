// Reconstruction (partial file, twin integration). Retail 1.000 0x5e6d4c-0x5e6dcc (1 function, 129 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): terrain morph height helper (GridMorph).
// Minimal declarations only; no virtual functions, no vtable.

struct Pt2I_g { int x; int y; };
struct GridStride_g { char _pad[0x1c]; int xStride; int yStride; };
struct GridMorph_g
{
   float morphHeight(const Pt2I_g &p, const GridStride_g *g, float *h, float t);
};

// 0x5e6d4c
float GridMorph_g::morphHeight(const Pt2I_g &p, const GridStride_g *g, float *h, float t)
{
   int off = 0;
   switch (((p.y & 1) << 1) | (p.x & 1))
   {
      case 1:
         off = g->xStride;
         break;
      case 2:
         off = g->yStride;
         break;
      case 3:
         off = g->yStride;
         if ((p.x ^ p.y) & 2)
            off -= g->xStride;
         else
            off += g->xStride;
         break;
   }
   float avg = (h[off] + *(h - off)) * 0.5f;
   if (t >= 1.0f)
      return avg;
   return (avg - *h) * t + *h;
}
