// Reconstruction (partial file, twin integration). Retail 1.000 0x4e404c-0x4e406f (1 function, 35 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3).
struct J11TextBase2 { virtual bool onAdd(); char _pad[0x2fc]; };    // size 0x300
struct J11B4e404c : J11TextBase2 {
   bool onAdd(); void setBitmapArray(int a);
   int bmaTag;                                                      // +0x300
};
// 0x4e404c
bool J11B4e404c::onAdd()
{
   if (!J11TextBase2::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}
