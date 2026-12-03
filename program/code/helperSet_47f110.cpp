// Reconstruction (retail 1.000), Starsiege-only: the header helper set at retail 0x47f110-0x47f204 (10 functions, 244 B), in a file of
// the unit Vehicle (the net/persist file, vehicle_p3.cpp). First written by scripts/helper_set_files.py (2026-11-28, helperSet.inl in
// namespace hs47f110); rewritten by hand 2026-12-03 as helperSet_466f1c.cpp was: packUpdate 0x47f4b0 (vehicle_y.cpp) calls the two D
// helpers by the names vehicle_p.h gives them, ProbeA::sub_47f140 and ToggledSystem::sub_47f184 (the restart run's relink reported
// them unresolved with the namespace copy). The bodies are helperSet.inl's (order A B C D E D E R, the same spellings); the helpers
// with no caller stay in the namespace. Names GUESSES 0.2 (vehicle_p.h). Do not regenerate this file with helper_set_files.py --apply.
// No _DATA.
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"
#include "vehicle_p.h"

namespace hs47f110 {
struct HsObj154 { char pad[0x154]; float v; };
struct HsProbe154 { HsObj154 *p; float value(); };
struct HsAxis { char pad[0x44]; float value; void clear(); float get(); };
float HsProbe154::value() { if (p) return p->v; return 0.0f; }                          // 0x47f110 (A)
void HsAxis::clear() { value = 0; }                                                       // 0x47f128 (B)
float HsAxis::get() { ((CamAxis *) this)->refresh(); return value; }                     // 0x47f130 (C)
}
bool ProbeA::sub_47f140() { return on && r14->health > 0.0f; }                            // 0x47f140 (D)
namespace hs47f110 {
struct HsObjC0 { char pad[0xc0]; float v; };
struct HsProbeC0a { char pad[0x10]; HsObjC0 *p; float value(); };
float HsProbeC0a::value() { if (p) return p->v; return 0.0f; }                          // 0x47f168 (E)
}
bool ToggledSystem::sub_47f184() { return on && r14->health > 0.0f; }                     // 0x47f184 (D)
namespace hs47f110 {
struct HsProbeC0b { char pad[0x10]; HsObjC0 *p; float value(); };
float HsProbeC0b::value() { if (p) return p->v; return 0.0f; }                          // 0x47f1ac (E)
struct HsRunTimer { Timer t; bool started; HsRunTimer(); void reset(); double getElapsed(); };   // RunTimer (vehicle_p.h)
HsRunTimer::HsRunTimer() { started = false; }
void HsRunTimer::reset() { started = true; t.reset(); }
double HsRunTimer::getElapsed() { if (started) return t.getElapsed(); return 1e31; }
}
