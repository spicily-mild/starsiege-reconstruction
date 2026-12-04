// Reconstruction (retail 1.000), partial file of simGuiProfilePack.cpp (SimGui::GuiProfilePack; names GUESSES 0.3, see
// guiProfilePack_p.h): retail 0x4d63d4-0x4d63f0, the qsort compare function of loadProfiles (1 function, no _DATA). It replaces the
// twin file recon/twins/int/code/J11Dbg_4d63d4.cpp (was: J11Dbg_4d63d4, "a debug trace of two values"; the callee 0x671af8 is
// stricmp, program/code/stdlib.asm in Tribes, as PlayerManager.cpp declares it). Not static here (in simGuiProfilePack.cpp it is),
// so that the part simGuiProfilePack_p1.cpp can call it from its own object.
#include <string.h>
#include "simAction.h"
#include "guiProfilePack_p.h"

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8

namespace SimGui
{

// 0x4d63d4: qsort compare of two Entry pointers by name (GUESS name compareEntries)
int __cdecl compareEntries(const void *a, const void *b)
{
   GuiProfilePack::CellItem *ea = *(GuiProfilePack::CellItem **) a;   // both loaded first, as the twin's two locals (retail order)
   GuiProfilePack::CellItem *eb = *(GuiProfilePack::CellItem **) b;
   return stricmp(ea->name, eb->name);
}

}
