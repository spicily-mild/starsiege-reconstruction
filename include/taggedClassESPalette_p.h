// Reconstruction (private header of taggedClassESPalette*.cpp, retail 1.000 0x4bd928-0x4bdadc; nothing else includes it). Not a 1999 header.
// Layout from retail 0x4bd928 (Ghidra): controller +0 int count, +4 pointer to an array of 0x24-byte entries, +8 and +0xc float state
// (last value, last time), +0x10 float (the $pref::*Detail value, see esMain_bp1.cpp). Entry: floats 0..4 (range lo, range hi, three
// output levels), +0x14 pointer to the output float, +0x18 max step, +0x1c rate, +0x20 current offset. All names are GUESSES (0.2).
#ifndef _TAGGEDCLASSESPALETTE_P_H_
#define _TAGGEDCLASSESPALETTE_P_H_
struct DetailEntry
{
   float lo, hi, outLo, outMid, outHi;
   float *out;
   float maxStep, rate, offset;
};
class DetailCtl
{
public:
   int count;
   DetailEntry *entries;
   float lastValue;
   float lastTime;
   float value;
   char _pad2[0xa4 - 0x14];
   void update(float t, float k, float s);
};
#endif
