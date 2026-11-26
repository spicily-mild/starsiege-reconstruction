// Reconstruction (partial file, twin integration). Retail 1.000 0x4e3280-0x4e32bf (1 function, 61 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02, TextList_g::findEntry, verified SAME-SHAPE by scripts/twin_verify.py; 0x4e3280 twin).
// Class, member and file names are GUESSES (confidence 0.3): SimGui::TextList::findEntry (the class is GuiTextEdit+GuiTextList).
// Callees: the C runtime stricmp (cdecl) and getNumEntries at 0x4e3504 (not in a swapped file).

int __cdecl stricmp(const char *, const char *);   // C runtime

struct TLEntry_g { int stdTag; char *text; void *data; };
namespace SimGui {
struct GuiTextList   // was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList
{
   char _pad3[0x2ec];
   TLEntry_g *textList;   // +0x2ec
   int getNumEntries();
   int findEntry(const char *text);
};

// 0x4e3280
int GuiTextList::findEntry(const char *text)
{
   for (int i = 0; i < getNumEntries(); i++)
   {
      if (stricmp(textList[i].text, text) == 0)
         return i;
   }
   return -1;
}

} // namespace SimGui
