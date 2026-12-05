# taggedclasse2 report 2026-12-05
Bounds: the brief range 0x4bd928-0x4bdadc is NOT TaggedClass<ESPalette> (that class ends in esPalette.cpp at 0x4bd924). It is one function
0x4bd928 (436 B) plus 24 B literals 0x4bdac4-0x4bdadc (float 1e-12, double 0.1, floats 0, 1, 0.5): the update method of the detail
controllers (DetailCtl in esMain_bp1.cpp / netStats_p.h; names are GUESSES 0.2). Next file fearGuiIRCActiveTextEdit starts 0x4bdadc.
Function: DetailCtl::update(float t, float k, float s) 0x4bd928: functional (funcdiff -S identical after normalisation; port_file raw 98.1%
funcdiff.py). Only difference: setb al/and eax/test al vs retail setb dl/and edx/test dl (register). Tried: bool/int/inline/declared-early
for the flag, cpp_permuter 3 rounds (481 candidates): none moved it. Calling convention is __fastcall-like for floats: first declared param is
at ebp+0x10 (time), third at ebp+8 (scale); caller order (curTime, k, autoDetail) fits.
Files: recon/include/taggedClassESPalette_p.h (new; DetailCtl real layout, stand-in field names), recon/program/code/taggedClassESPalette.cpp,
recon/program/tools_taggedclasse2/v0.txt. Request: netStats_p.h, esMain.cpp, esMain_bp1.cpp, netStats.cpp each hold a DetailCtl stand-in
(char _pad[0x10]); layout here (count +0, entries +4, lastValue +8, lastTime +0xc, value +0x10) could replace them.
Lab proposals: none.
```records
class_run
  file: taggedClassESPalette.cpp
  retail_range: 0x4bd928-0x4bdadc
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 1
  diff: 0
  left: 0
  report: recon/notes/reports/taggedclasse2_2026-12-05.md
not_run
  range: 0x4bd8f8-0x4bd928
  name: Persistent::TaggedClass<ESPalette>
  why: the class tail lies in swapped esPalette.cpp; the brief range is a detail-controller update function, not the class
```
