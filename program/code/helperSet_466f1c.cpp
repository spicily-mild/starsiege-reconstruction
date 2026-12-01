// Reconstruction (retail 1.000), Starsiege-only: the header helper set at retail 0x466f1c-0x467010 (10 functions, 244 B), the head of the
// Vehicle file A. First written by scripts/helper_set_files.py (2026-11-28, helperSet.inl in namespace hs466f1c); rewritten by hand
// 2026-11-28 because swapped recon files call six of its helpers by the names vehicle_p.h gives them (ilink32 reported them unresolved
// with the namespace copy): C44::sub_466f1c (vehicle_m4b), Axis::sub_466f3c, ProbeA::sub_466f4c, ProbeA::sub_466f74,
// ToggledSystem::sub_466f90, ToggledSystem::sub_466fb8 (vehicle_p0d, vehicle_m4b). The bodies are helperSet.inl's (order A B C D E D E R,
// the same spellings); the axis clear and RunTimer have no caller and stay in the namespace. Names GUESSES 0.2 (vehicle_p.h). Do not
// regenerate this file with helper_set_files.py --apply. No _DATA.
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"
#include "vehicle_p.h"

float C44::sub_466f1c() { if (rec) return rec->f154; return 0.0f; }                         // 0x466f1c (A)
namespace hs466f1c {
struct HsAxis { char pad[0x44]; float value; void clear(); };
void HsAxis::clear() { value = 0; }                                                       // 0x466f34 (B)
}
float Axis::sub_466f3c() { ((CamAxis *) this)->refresh(); return value; }                // 0x466f3c (C)
bool ProbeA::sub_466f4c() { return on && r14->health > 0.0f; }                                 // 0x466f4c (D)
float ProbeA::sub_466f74() { if (q10) return q10->f; return 0.0f; }                      // 0x466f74 (E)
bool ToggledSystem::sub_466f90() { return on && r14->health > 0.0f; }                          // 0x466f90 (D)
float ToggledSystem::sub_466fb8() { if (q10) return q10->rating; return 0.0f; }               // 0x466fb8 (E)
namespace hs466f1c {
struct HsRunTimer { Timer t; bool started; HsRunTimer(); void reset(); double getElapsed(); };   // RunTimer (vehicle_p.h)
HsRunTimer::HsRunTimer() { started = false; }                                            // 0x466fd4
void HsRunTimer::reset() { started = true; t.reset(); }                                  // 0x466fe8
double HsRunTimer::getElapsed() { if (started) return t.getElapsed(); return 1e31; }     // 0x466ff4
}
