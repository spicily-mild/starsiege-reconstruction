// Reconstruction (partial file, twin integration). Retail 1.000 0x4e77a0-0x4e7807 (1 function, 103 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03, verified SAME-SHAPE by scripts/twin_verify.py; 0x674368 twin).
// Class, member and file names are GUESSES (confidence 0.3): the sound source's inspect writer.
// The callees are real: SimGui::SimpleText::inspectWrite (swapped simGuiSimpleText.cpp, 0x5c0d84) and
// Inspect::_write (swapped inspect.cpp, 0x591e98), declared minimally with their real names.
// Minimal declarations only; no virtual functions, no vtable.

typedef int Int32;

class Inspect
{
public:
   enum Type { Type_Invalid = -1, Type_Description, Type_StringDescription, Type_StringIndexDescription, Type_Int32 };
   void _write(Type type, const long id, int size, const void *p);
   void write(long id, Int32 v);
};

struct Inspect_Int32_g { int display; Int32 val; };

inline void Inspect::write(long id, Int32 v)
{
   Inspect_Int32_g i;
   i.val = v;
   i.display = 0;
   _write(Type_Int32, id, sizeof(Inspect_Int32_g), (const void *)&i);
}

namespace SimGui {
class SimpleText
{
public:
   void inspectWrite(Inspect *insp);   // real member, swapped simGuiSimpleText.cpp
};
}

struct SimSoundSource_g
{
   char _pad0[0x2e8];
   Int32 channel;      // +0x2e8
   char _pad1[4];
   Int32 soundId;      // +0x2f0
   void inspectWrite(Inspect *insp);
};

// 0x4e77a0
void SimSoundSource_g::inspectWrite(Inspect *insp)
{
   reinterpret_cast<SimGui::SimpleText *>(this)->inspectWrite(insp);
   insp->write(0x10c8fd, soundId);
   insp->write(0x10c8fd, channel);
}
