// Reconstruction (retail 1.000), Starsiege-only: the header helper set at retail 0x430bd0-0x430cc4 (10 functions, 244 B), in a file of
// the unit Tank. Written by scripts/helper_set_files.py (2026-11-28): the text is recon/include/helperSet.inl,
// the same in each of the 114 copies; the namespace keeps the copies apart (workaround W-054). Names GUESSES 0.1. The file name
// is a placeholder: the 1999 file is not decided. No _DATA.
// 2026-11-28: the axis pair is defined under the names tank_p2c calls it by (tank_p.h Axis::clear 0x430bd0, Axis::get 0x430bd8; the
// ilink32 run with the namespace copy reported them unresolved), so this copy no longer needs a delinked part to carry the names.
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"
#include "tank_p.h"

void Axis::clear() { value = 0; }                                          // 0x430bd0
float Axis::get() { ((CamAxis *) this)->refresh(); return value; }         // 0x430bd8

#define HELPERSET_AXIS_FIRST
#define HELPERSET_NO_AXIS
namespace hs430bd0 {
#include "helperSet.inl"
}
