// Reconstruction (partial file, twin integration). Retail 1.000 0x626e3c-0x626e61 (1 function, 38 B, no _DATA).
// Code from recon/twins/job07.cpp (twin job07: Surface::setSurfaceAlphaBlend, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the surface's alpha-blend colour setter (Glide surface).
// No calls, no virtual function, no vtable.
struct ColorF_g { float red; float green; float blue; };
struct Surface_g
{
   char _pad[0x7c];
   ColorF_g alphaColor;      // +0x7c
   float alphaBlend;         // +0x88
   void setSurfaceAlphaBlend(ColorF_g *color, float alpha);
};

// 0x626e3c
void Surface_g::setSurfaceAlphaBlend(ColorF_g *color, float alpha)
{
   alphaColor = *color;
   alphaBlend = alpha;
}
