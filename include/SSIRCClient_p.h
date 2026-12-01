// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/ssircClient.cpp (nothing else includes it).
// SSIRCClient: RTTI 2324 B = sizeof(IRCClient) (Tribes layout, 28 vtable slots, same as IRCClient's); base IRCClient@0 (verified RTTI,
// class_history ladder 0215 2308 .. 1000 2324). Console name "SSIRCClient" is in console.cs (newObject( "", SSIRCClient )), so the
// class name is verified. It adds no data member; it overrides two virtuals of IRCClient: newMessage(Channel *, const char *) slot 24
// and statusMessage(DWORD, ...) slot 25 (Tribes names, ircClient.h lines 250/256). The class id of its TaggedClass is 0x288 (guess name
// SSIRCClientId, 0.3; read from the static initialiser 0x55a0ec).
#ifndef _SSIRCCLIENT_P_H_
#define _SSIRCCLIENT_P_H_
#include "ircClient.h"

#define SSIRCClientId 0x288   // guessed name (0.3)

class SSIRCClient : public IRCClient
{
public:
   typedef IRCClient Parent;
   DECLARE_PERSISTENT(SSIRCClient);
   SSIRCClient();                                            // 0x559fec (retail: IRCClient ctor, then the vtable stores)
   virtual void newMessage(Channel *c, const char *message); // slot 24, 0x55a008
   virtual void statusMessage(DWORD tag, ...);               // slot 25, 0x55a058
};
#endif
