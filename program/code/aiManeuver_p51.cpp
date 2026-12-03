// Reconstruction (partial file p51 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d904-0x42da08 (260 B): the file's
// two stack-built events, as communal blocks: LocalNavigationTimedOutEvent (type descriptor 0x42d904, vtable block 0x6b9050, destructor 0x42d96c)
// and LocalNavigationArrivedEvent (descriptor 0x42d988, destructor 0x42d9ec, same bytes). Evidence: recon/include/aiManeuverEv_p.h, tools/communal_pins.txt.
#include "aiManeuverEv_p.h"

// stand-in user of both events so the compiler emits their communal blocks (GUESS; no retail function lies here)
void aiTailsUse(SimObject *v)
{
   LocalNavigationTimedOutEvent a(1);
   v->processEvent(&a);
   LocalNavigationArrivedEvent b(1);
   v->processEvent(&b);
}
