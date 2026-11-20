// Reconstruction (partial file, twin integration). Retail 1.000 0x626220-0x62623e (1 function, 31 B, no _DATA).
// Code from recon/twins/job05.cpp (twin job05: GFXGlideDevice disable, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3); the device's disable (real base GFXDevice, real class GFXGlideDevice).
// The class is named _g here so that it does not collide with the real class (GFXGlideDevice_6261bc.cpp, GFXGlideDevice_628544.cpp).
// The surface is polymorphic (its virtual destructor is called through the vtable by delete), but NO virtual function is
// defined or declared in the derived class, so no vtable is emitted. The base's fields are written as padding:
// enabled at +0x14 (GFXDevice base), m_pSurface at +0x3c.
struct GFXSurface_g
{
   virtual void s0(); virtual void s1();
   virtual void lockSurface();
   virtual void s3();
   virtual ~GFXSurface_g();
   char _pad[0x58];
   int lockCount;
};
struct GFXGlideDevice_g
{
   char _pad0[0x14];
   bool enabled;
   char _pad1[0x3c - 0x15];
   GFXSurface_g *m_pSurface;
   void disable();
};

// 0x626220
void GFXGlideDevice_g::disable()
{
   delete m_pSurface;
   m_pSurface = 0;
   enabled = false;
}
