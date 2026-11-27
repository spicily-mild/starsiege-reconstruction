// Reconstruction (private header of recon/program/code/esMain*.cpp = Starsiege's main-program file, retail 1.000 0x401218-0x40246c;
// nothing else includes it). Every name here is a GUESS (0.2-0.5) unless a string, a table or the Tribes file (program/code/main.cpp,
// FearMain / FearGame) gives it; layouts come from the retail code at the offsets named in the comments.
//
// Evidence for the stand-in classes (their real files are not reconstructed yet; each stands for a class whose constructor is
// OUT of line in another file of retail, called by address from this file; "any name works" for such callees):
//   DatPlugin       ctor 0x40fe24 (RTTI DatPlugin, 84 B, base SimConsolePlugin)
//   ESBasePlugin    ctor 0x4aed78 (RTTI ESBasePlugin, 1164 B)
//   DynamicDataPlugin ctor 0x54f25c (RTTI DynamicDataPlugin, 40 B; Tribes has FearDynamicDataPlugin)
//   Database        ctor 0x40f158 (object of 0x44c bytes added to the client manager)
// The plugin classes whose constructors are INLINE here (their vtables and implicit destructors are emitted by this file; the
// virtual functions are defined in their own files) are declared minimally: ChatPlugin, DatabasePlugin, HercPlugin.
#ifndef _ESMAIN_P_H_
#define _ESMAIN_P_H_

#include "simGame.h"

class DatPlugin : public SimConsolePlugin { char _pad[0x54 - 0xc]; public: DatPlugin(); };
class ESBasePlugin : public SimConsolePlugin { char _pad[0x48c - 0xc]; public: ESBasePlugin(); };
class DynamicDataPlugin : public SimConsolePlugin { char _pad[0x28 - 0xc]; public: DynamicDataPlugin(); };
#include "database_p.h"   // was the stand-in `class Database : public SimObject { char _pad[0x44c - 0x4c]; public: Database(); };` (2026-11-27)

#endif
