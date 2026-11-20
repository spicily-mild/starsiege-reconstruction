// Reconstruction (partial file, twin integration). Retail 1.000 0x628544-0x628583 (1 function, 61 B, no _DATA).
// Code from recon/twins/left1.cpp (twin left1, GFXGlideDevice::clearToIndex, verified SAME-SHAPE by scripts/twin_verify.py; 0x628544 twin).
// Class, member and file names are GUESSES (confidence 0.3). The clear goes through the Glide clear pointer (a guess, a retail global).
// No static data is defined here.

struct PalEntry_g { unsigned char r, g, b, f; };
struct PalData_g { int _p; PalEntry_g colors[256]; };
extern void (__stdcall *glideClear_g)(unsigned int color, int a, int b);
struct GlideDev_g
{
   char _pad[0x30];
   PalData_g *palette;
   void clearToIndex(int index);
};

// 0x628544
void GlideDev_g::clearToIndex(int index)
{
   unsigned int c;
   if (palette)
   {
      PalEntry_g e = palette->colors[index];
      c = (e.r << 16) | (e.g << 8) | e.b;
   }
   else
      c = 0;
   glideClear_g(c, 0, 0);
}
