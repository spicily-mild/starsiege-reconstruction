// Reconstruction (partial file, twin integration). Retail 1.000 0x4e2c90-0x4e2d84 (2 functions, 244 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02: compareEntries_guess, TextList2_g::createEntry; verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). SimTagDictionary::getString is the real swapped function
// (simTagDictionary.cpp), declared with its real name.
#include <string.h>

struct SimManager;
struct SimTagDictionary { static const char *getString(SimManager *manager, int tag); };

// 0x4e2c90
struct TLEntry_g { int stdTag; char *text; void *data; };
int _USERENTRY compareEntries_guess(const void *a, const void *b)
{
   const TLEntry_g *e1 = (const TLEntry_g *)a;
   const TLEntry_g *e2 = (const TLEntry_g *)b;
   return stricmp(e1->text, e2->text);
}

// 0x4e2cac
namespace SimGui {
struct GuiTextList   // was TextList2_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList
{
   char _pad[0x44];
   SimManager *manager;
   TLEntry_g createEntry(int stdTag, const char *text);
};
TLEntry_g GuiTextList::createEntry(int stdTag, const char *text)
{
   TLEntry_g entry;

   entry.stdTag = stdTag;
   if (stdTag)
   {
      const char* temp = SimTagDictionary::getString(manager, stdTag);
      entry.text = new char[strlen(temp) + 1];
      strcpy(entry.text, temp);
      return entry;
   }

   if (text)
   {
      entry.text = new char[strlen(text) + 1];
      strcpy(entry.text, text);
   }
   else
      entry.text = NULL;

   entry.data = NULL;
   return entry;
}

} // namespace SimGui
