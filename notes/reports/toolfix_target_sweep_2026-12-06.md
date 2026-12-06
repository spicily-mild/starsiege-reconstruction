# toolfix: scripts/target_sweep.py (191st, 2026-12-06)

Gate: `.venv/bin/python -I scripts/probes/target_sweep_gate.py` -> GATE PASSED (12 checks, about 90 s). Rounds used: 1 (no fix round needed).
Files: scripts/target_sweep.py (edited in place), scripts/probes/target_sweep_gate.py (new). Scratch work/t191/target_sweep/.

## Defects
1. compareNames (cause not reproduced as a miss). With today's map (01:34) and objects the seeded copy reads WRONG ("expected 0x4aedb4, retail 0x530f68")
   BEFORE my change, so the first-use miss could not be rebuilt (no stale object or map left; DEFS has no multi-address name today).
   Weak spot found: known() (line ~145) took the UNION of swapped-object publics, the demangled map and the name rows, so a name with two
   definitions accepted either address. Now: a name an active swapped object defines is read only from those objects; two definitions ->
   WRONG "defined by two swapped files (a in f1, b in f2)". Gate b (seed copy), b2 (scratch swaps list with fearPlugin_p1 twice; `--swaps`). State: fixed and gated as far as reproducible.
2. Silent drops: both `except Exception` (swapped publics loop, compile_src) now count by reason and exception type (`swapped object unreadable for the publics (X)`, `compile attempt raised X (retried once)`, `compile attempt returned no object`); swapped-object and funcdiff exceptions carry the type too. All 0 on the gate runs.
3. Unknown names: summary prints UNKNOWN calls and UNKNOWN data per tier; seeds from tables/function_names_retail.csv (any confidence), tables/placeholder_names.csv (global rows), recon/ declarations with `// ... 0xADDR` (1,504 declarations); OK by our records / INCONSISTENT per fixup (function verdict INCONSISTENT); end-of-run "INCONSISTENT name" and "INCONSISTENT address" lines with files. Reproduced: 0x74c2cc _gSquadSlots/_squadDefs, 0x74c2dc _squadVehicles vs gSelectVehicleA, 0x74d85c _gFlag_74d85c/_gPlaybackMode, 0x74c16c _gSquadTable vs _gSaveGame (map) / gSaveGame / pilotTable. Not reproduced: 0x483d68 axisSet(Axis*)/(CamAxis*) (no file of the two tiers or the gate reaches it).
4. Displacement: not a defect. Borland writes the displacement into the data and the OMF disp field is 0 in all 102,811 fixups of work/m4; fixups() returns the stored dword as addend, so target = v - addend is right. Seeds: vehicle_m3d.cpp gSaveGame.flag16f0 (retail 0x74d85c) OK; index changed to [0x16f1] -> WRONG "expected 0x74c16c, retail 0x74c16b".

## Figures (before -> after)
- swapped every 33: 435 functions, 78,712 B, 0 WRONG, 0 UNKNOWN (unchanged). From line 17 (`--start 16`): 413 functions, 0 WRONG.
- `--tier second` (99 functions, 23,265 B): OK 88 / 21,569 B, OK-WITH-UNKNOWN 10 / 1,144 B, INCONSISTENT 0, WRONG 1 / 552 B. Unknown 13 of 546 judged (calls 10, data 3); 1 fixup OK by our records.
- `--tier functional` (86 functions, 55,145 B): OK 74 / 42,906 B, OK-WITH-UNKNOWN 11 / 10,011 B, INCONSISTENT 0, WRONG 1 / 2,228 B. Unknown 25 of 641 (calls 20, data 5); 18 OK by our records.
- Left out (second): fixups outside a public function 8, twin symbol not found 2; (functional): not placed by tu_report 7. 14 resp. 24 INCONSISTENT addresses printed.

## Findings (WRONG rows, new to us)
- second: toolPlugin.cpp ToolPlugin::FopenOrSave 0x5a36dc: `operator delete(void*)` expected 0x448508, retail 0x44854c = operator delete[](void*): `.venv/bin/python -I scripts/target_sweep.py --tier second --out work/x.csv`.
- functional: hercf_w9_p7.cpp sub_49d620 0x49d620: `Axis::get()` expected 0x430bd8, retail 0x49c4c4 = hs49c4bc::HsAxis::get() (same command with --tier functional). Both may be a stand-in name, not a code difference: bytes were judged functional/second-tier on the masked compare.
- INCONSISTENT address lines worth reading: 0x6b4810 _unk6b4810 (vehicle_p2h.cpp) vs _stepLimit (map); 0x6c5b10 _throttleReverse (herc_qb.cpp) vs _backturnReversed (map); 0x6c5b12 _unk6c5b12 vs squawkChat (fearPlugin_cc.cpp); 0x5af408 two names for Sfx::Manager::play; 0x46fca4 Vehicle::getName (PlayerManager_wpme.cpp) vs Vehicle::sub_46fca4 (vehicle_m5.cpp).
- Many INCONSISTENT address lines are only stand-in names of drafts (J11P..., job08, left2): evidence, not errors.

## Still left out / friction
- Seeds read member names in header comments (aiManeuver_p.h f14, unk00 ...) as claimed names: noisy, low confidence. Not filtered.
- The compareNames first-use miss itself could not be shown on today's state; if it recurs, run with the old map kept.
- Friction: tier runs take 90 s each and share the compile scratch; a run reading the same recon file twice (second + functional) recompiles it.
