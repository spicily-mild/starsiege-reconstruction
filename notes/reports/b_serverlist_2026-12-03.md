# b_serverlist, blocker 0x4e4a64 (simGuiServerList.cpp), 2026-12-03

State: compareServers (p3 0x4e4a64) and clear+sort (p4 0x4e5d3c) are already in tools/swaps.txt (lines 1078-1079), so the
blockers.csv row text about them is stale. What remains in the file: onAdd 0x4e4f70, removeAddress 0x4e5c68, onRenderCell 0x4e5dfc
(port_file.py 22.7% / 22.6% / 20.5%) and the ctor 0x4e4e9c (C30).

removeAddress (strict try_func): 217 B vs 209 B, 77 insns both, SAME-SHAPE; the 8 B are two jumps: retail's two `jne` after the inline
strcmp are short, jumping to the following `jne` (0x4e5ca0, near, not threaded); ours threads them straight to the loop tail (near, +4 B each).
Round 1 (3 spellings): `== 0`, `servers[i]->address` into a local (worse, 91.7%), while-loop with i++ at the end.
Round 2: continue-form `if (strcmp) continue;`, `return` instead of `break`. None moved it. Stop rule reached; functional.
Not worked in the time left: onAdd, onRenderCell (stop rule from gsl1/gsl2). No new .new.cpp. No recon edits (work/b_serverlist/code only).

```records
blocker
  file: simGuiServerList.cpp
  note: removeAddress jump width only (two short jnes to a following jne, ours threaded near); 6 more spellings, no change
```
