// Reconstruction (retail 1.000), Starsiege-only: SSIRCClient, the game's IRCClient subclass (console.cs: newObject( "", SSIRCClient )).
// All member names other than the two IRCClient virtuals are GUESSES. No Tribes file (sources.py: only the base IRCClient).
//
// FILE BOUNDS (evidence). Start 0x559fe4: Persistent::Base_vfunc_5 (getClass) of SSIRCClient, right after the three chat 'say' wrappers
// 0x559f34-0x559fe4 that close chatScheduler.cpp's file (its comment). End 0x55a65c: the CDAudio::Redbook constructor starts the next file
// (vtable user CDAudio at 0x55a65c); the 792 B block 0x55a344-0x55a65c is the type descriptors (ThreadBase, VectorPtr<IRCClient::Person*>,
// VectorPtr<IRCClient::Channel*>, ...) of this file, emitted by the compiler. Data 0x6e8e88 (the TaggedClass object) to 0x6e8f78.
#include "SSIRCClient_p.h"
#include "console.h"
#include "simTagDictionary.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

// 0x559f34 (chatHelpers_559f34.cpp; the retail helper passes its last stack argument unchanged to ChatDispatcher::say, here the message)
void chat559f34SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);

IMPLEMENT_PERSISTENT_TAG(SSIRCClient, SSIRCClientId);   // 0x559fe4 getClass, 0x55a0ec static init

// 0x559fec
SSIRCClient::SSIRCClient()
{
}

// 0x55a008
void SSIRCClient::newMessage(Channel *c, const char *message)
{
   IRCClient::newMessage(c, message);
   if (c && c->flags.test(CHANNEL_PRIVATE) && c->name[0] != '#' && c->name[0] != '&')
      chat559f34SendDelayed(manager, manager->getId(), 0, message, 0, 0.0f);
}

// 0x55a058
void SSIRCClient::statusMessage(DWORD dwTag, ...)
{
   char buffer[2048];
   va_list pArgs;
   va_start(pArgs, dwTag);
   const char *message = SimTagDictionary::getString(manager, dwTag);
   vsprintf(buffer, message, pArgs);
   if (strnicmp(buffer, "<F4>", 4) && strnicmp(buffer, "<F5>", 4))
      Console->setVariable("$IRCMsg::Status", buffer);
   else
      Console->setVariable("$IRCMsg::Status", buffer + 4);
}
