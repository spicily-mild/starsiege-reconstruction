// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/chatPlugin_w15*.cpp, the ChatPlugin console plugin
// (retail 0x54e168-0x54ed1c). Nothing else includes it. netStats_p.h also declares ChatPlugin (inline constructor, in the main-program
// file); this copy is the same class (RTTI ChatPlugin 12 B, base SimConsolePlugin@0, vtable 0x6b4bf4, 6 slots) with no members of its own.
// sources.py (2026-12-05): no Tribes ChatPlugin, no fork, no debug-build name. Names of members/callees outside the retail RTTI are GUESSES.
#ifndef _CHATPLUGIN_W15_P_H_
#define _CHATPLUGIN_W15_P_H_
#include "simConsolePlugin.h"
#include "simGame.h"
#include "simEv.h"
#include "PlayerManager.h"
#include "vehicle_p.h"
#include "chatScheduler_p.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

class ChatPlugin : public SimConsolePlugin
{
public:
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);
};

// 0x478cc4 (vehicle_p1.cpp, swapped)
Vehicle *findGhostPlayer(SimGroup *root);
// 0x54dfc4 / 0x54e038 (chatHelpers_54dfc4.cpp, swapped; GUESS names there)
void chat54dfc4SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);
void chat54e038SendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4);
#endif
