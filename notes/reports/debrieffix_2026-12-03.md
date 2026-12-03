# debrieffix 2026-12-03 (debriefDelegate.cpp)
Finding: the "one DIFF, 2,106 B" is a measuring artifact, not a mismatch. onMessage 0x542600 is 312 B and EXACT (port_file.py 100.0%, debriefDelegate_p2 is in tools/swaps.txt line 916). port_file takes the length up to the next function in the file (onAdd 0x542e3c), and the 1,796 B function at 0x542738 (buildScreen, GUESS 0.2) is declared but not written (class_runs.csv: "other agent"), so the candidate length differs (312 vs 2106 = 312 + 1796 - 2).
Whole file: NOT swappable as one: 0x542738 (1796 B) and 0x543478 are unwritten; onRemove 0x5425b8 is register-choice only (debrief_2026-11-28); debriefDelegate_p3 (onAdd + helpers, 0x542e3c) fails on its data (6e6514: 5 bytes differ: ours ".sae" literal vs retail "n();" string tail; p3 was not swapped); ctor waits for the whole class (C30). swap_preflight not run on the whole file because it cannot pass with 0x542738 missing.
Nothing edited besides work/debrieffix/ copy. Next useful work: write 0x542738 (blockmap.py 0x542738 0x542e3c), then fix the p3 literal order.
```records
log
  session: debrieffix 2026-12-03
  text: debriefDelegate onMessage 0x542600 exact and swapped; the 2106 B DIFF is port_file length artifact from unwritten 0x542738 (1796 B); whole file not swappable until 0x542738 and 0x543478 are written
```
