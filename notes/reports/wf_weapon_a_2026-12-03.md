# wf_weapon_a (WeaponArray, 0x496204-0x497e00), 153rd run, third pass
No function reached EXACT; no part file written, no swaps line.
## Functions
0x496ad0 | WeaponArray::inspectWrite | 450 | DIFF 58.7% (try_func.py strict): tools_wf_weapon_a/inspectWrite_best.txt. Retail keeps `this` at [esp], inspectCounts pointer at [esp+0x1c], and the weapon list address 0x7208c0 in edi (loop reads [edi], [edi+0xc]); ours folds to absolute addresses. `int n=0; pairs[n]...; n++` form matches the prologue of the pair list. Reference/pointer to weaponDefs made it worse (44.8%, 22.1%). Permuter started (400 s) but returned no output.
0x4969d4 | WeaponArray::inspectRead | 250 | DIFF 82.4% (try_func.py strict; was 48.7%): tools_wf_weapon_a/inspectRead_best.txt. Findings: weapon list as `VectorPtr<WeaponData*> *v = &weaponDefs` declared after the read call (retail holds 0x7208c0 in edx, unfolded Vector indexing), `unsigned char *q = p` copy for the store, `int w = val` for the compares, `*counts` passed directly. Left: retail keeps stvLen in [esp+0xc] and loads w into ebx inside the inline read; ours keeps stvLen in ebx.
0x496870 | WeaponArray::selectBest | 355 | DIFF 68.4% (try_func.py; draft was 6.8%/60.5%): tools_wf_weapon_a/selectBest_best.txt (idx declared first). Left: retail spills `this` to [esp] and puts idx in esi, g in edi, k in ebx; ours keeps this in esi. Float compare direction `fld t; fcomp best; jbe` also differs. 6 spellings.
## Not worked
0x496204/0x4962a0 ctor/dtor (C30), 0x497b2c (544 B), 0x497d98 loadShape (744 B), 0x4978a4-0x497904 Vector helpers (no callers), 0x496ad0 permuter result.
## Requests
none. Compiler note (candidate for BORLAND_QUIRKS): a global Vector accessed through a local pointer keeps its address in a register and indexes unfolded (retail `mov edx,0x7208c0; [edx+0xc]`); with the plain global the compiler folds the address.
## Lab proposals
none
```records
class_run
  file: Weapon_rf (none written)
  retail_range: 0x496204-0x497e00
  runs: 1
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 3
  left: 5
  report: recon/notes/reports/wf_weapon_a_2026-12-03.md
```
