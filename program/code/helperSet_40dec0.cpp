// Reconstruction (retail 1.000), Starsiege-only: helper A alone (1 function, 24 B; it opens the file) at retail 0x40dec0-0x40ded8, in a file of
// the unit InputConfig::Plugin. Written by scripts/helper_set_files.py (2026-11-28): the text is recon/include/helperSet.inl,
// the same in each of the 114 copies; the namespace keeps the copies apart (workaround W-054). Names GUESSES 0.1. The file name
// is a placeholder: the 1999 file is not decided. No _DATA.
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"

#define HELPERSET_A
namespace hs40dec0 {
#include "helperSet.inl"
}
