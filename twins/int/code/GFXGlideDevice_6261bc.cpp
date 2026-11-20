// Reconstruction (partial file, twin integration). Retail 1.000 0x6261bc-0x6261e3 (1 function, 40 B, no _DATA).
// Code from recon/twins/job05.cpp (twin job05, GFXSoftwareDevice::create, verified SAME-SHAPE by scripts/twin_verify.py; 0x6261bc twin).
// Names: GFXGlideDevice::create is the real name (recon/gfx gdmanag.cpp calls it); the object is built with new of 0x40 B. The new (operator new, size 0x40) and the constructor
// (retail 0x625ecc, delinked) are retail functions not in a swapped file; their twin names are kept.
// No virtual function, no vtable: the object is 0x40 bytes of padding here, only its size matters for the new call.

struct HWND__;
typedef HWND__ *HWND;
struct GFXDevice_g;

struct GFXGlideDevice
{
   char _pad[0x40];
   GFXGlideDevice(HWND hApp, HWND hSurface);   // retail 0x625ecc (delinked)
   static GFXDevice_g *create(HWND hApp, HWND hSurface);
};

// 0x6261bc
GFXDevice_g *GFXGlideDevice::create(HWND hApp, HWND hSurface)
{
   GFXDevice_g *gwsurface = reinterpret_cast<GFXDevice_g *>(new GFXGlideDevice(hApp, hSurface));
   return gwsurface;
}
