// Reconstruction (retail 1.000), Starsiege-only: the header helper set that opens 114 game files (scripts/helper_sets.py lists them).
// Ten small out-of-line helpers, the same bytes in every copy, and almost never called (calls only from code of the same file, e.g. the
// orbit camera's updateAxes calls its own copy of the axis get). They are the per-file copies of inline functions of the 1999 game
// headers. WHY Borland emitted them in files that never call them: an inline is never emitted unreferenced (scripts/probes/inline_emit.py,
// 2026-11-28, every flag set), but a NON-inline file-local definition is: a member defined out of its class inside an anonymous namespace,
// or a static function taking the holder, gives helper A's exact 24 bytes with no caller (the 103rd session's "static function emits
// nothing" was objdis --head 0 hiding non-public symbols). So the 1999 header most likely held file-local non-inline definitions; which
// spelling (no anonymous namespace or header static function in the Tribes headers) is open. That also explains why a copy opens its file.
// Workaround (tables/workarounds.csv W-054): each copy is a partial file that includes this text inside its own namespace, so the 114
// copies get distinct symbols. Included with no guard, inside a namespace; the includer has <timer.h> and
// taggedClassESDestroyEvent_p.h (CamAxis, whose refresh 0x484010 the axis get calls).
// Order: retail has two orders (90 files A..., 24 files with the axis pair first): define HELPERSET_AXIS_FIRST for the second,
// and HELPERSET_NO_AXIS as well when the file defines the pair itself under its callers' names; HELPERSET_ADE gives the short chain A D E.
// Names: all GUESSES 0.1 (the classes are unknown; only the axis pair (CamAxis clear/get) and RunTimer (vehicle_p.h) have a model).
// Spellings found by try_func.py (2026-11-28): the two pointer probes need `if (p) return p->v; return 0.0f;` (a local, or ?:, loads
// the pointer into eax, retail into edx); RunTimer::getElapsed returns 1e31 when never started (double at the end of the copy).

struct HsObj154 { char pad[0x154]; float v; };
struct HsProbe154 { HsObj154 *p; float value(); };                       // A: *this ? (*this)->+0x154 : 0
struct HsAxis { char pad[0x44]; float value; void clear(); float get(); };  // B, C: CamAxis::clear / CamAxis::get
struct HsObj1c { char pad[0x1c]; float v; };
struct HsArmed1 { bool on; char pad[0x13]; HsObj1c *p; bool test(); };   // D: on && p->+0x1c > 0
struct HsObjC0 { char pad[0xc0]; float v; };
struct HsProbeC0a { char pad[0x10]; HsObjC0 *p; float value(); };        // E: +0x10 ? +0x10->+0xc0 : 0
struct HsArmed2 { bool on; char pad[0x13]; HsObj1c *p; bool test(); };   // D again (a second class of the same shape)
struct HsProbeC0b { char pad[0x10]; HsObjC0 *p; float value(); };        // E again
struct HsRunTimer { Timer t; bool started; HsRunTimer(); void reset(); double getElapsed(); };   // RunTimer (vehicle_p.h)

#if defined(HELPERSET_A)   // helper A alone (24 B): opens 9 files, 5 of them right after the previous file's static exit function
float HsProbe154::value() { if (p) return p->v; return 0.0f; }
#elif defined(HELPERSET_ADE)   // the short chain "A D E" (92 B) that opens the ECM and thermal diffuser files (ecm_p1.cpp, thermalDiffuser_p1.cpp)
float HsProbe154::value() { if (p) return p->v; return 0.0f; }
bool HsArmed1::test() { return on && p->v > 0.0f; }
float HsProbeC0a::value() { if (p) return p->v; return 0.0f; }
#else
#ifndef HELPERSET_AXIS_FIRST
float HsProbe154::value() { if (p) return p->v; return 0.0f; }
void HsAxis::clear() { value = 0; }
float HsAxis::get() { ((CamAxis *) this)->refresh(); return value; }
#else
#ifndef HELPERSET_NO_AXIS   // the includer defines the axis pair under the names its callers use (helperSet_430bd0.cpp)
void HsAxis::clear() { value = 0; }
float HsAxis::get() { ((CamAxis *) this)->refresh(); return value; }
#endif
float HsProbe154::value() { if (p) return p->v; return 0.0f; }
#endif
bool HsArmed1::test() { return on && p->v > 0.0f; }
float HsProbeC0a::value() { if (p) return p->v; return 0.0f; }
bool HsArmed2::test() { return on && p->v > 0.0f; }
float HsProbeC0b::value() { if (p) return p->v; return 0.0f; }
HsRunTimer::HsRunTimer() { started = false; }
void HsRunTimer::reset() { started = true; t.reset(); }
double HsRunTimer::getElapsed() { if (started) return t.getElapsed(); return 1e31; }
#endif
