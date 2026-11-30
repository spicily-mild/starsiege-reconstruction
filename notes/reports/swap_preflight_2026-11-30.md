# swap_preflight.py (toolchain agent, 2026-11-30)
Files: `scripts/swap_preflight.py` (new), gate `scripts/probes/swap_preflight_gate.py` (new), `docs/HARNESS.md` section "Swap preflight",
`docs/TOOL_INDEX.md` regenerated. Nothing committed; no check_state run started; swaps.txt and recon/ sources untouched.
Use: `python3 -I scripts/swap_preflight.py SRC TEXT_ADDR [DATA_ADDR] [KEY=HEX ...] [--obj OBJ]`, and `--at 0xADDR[-0xEND]` (owner only, instant).
Compiles into `work/preflight/<stem>/`; first line `PREFLIGHT PASS` / `PREFLIGHT FAIL (n reasons)`, exit 0 / 1; blocks 1 strict, 2 owner, 3 place, 4 extern.

Gate, round 1 of 2 (test parts cut by the gate script from the draft at recon f899042 into work/preflight_gate/): G1-G5 all met.
- G1 addLine alone at 0x524ef8 (cut as a non-first part: no static float, no simAction/grdBlock/grdFile headers): FAIL (2 reasons):
  `placement: shared-string _DATA (BORLAND_QUIRKS O3): _DATA at 0x6ded9e is not a multiple of 4` and
  `strict 94.8%  14 bytes differ, first at +0x12 (0x524f0a): REGISTERS ONLY (funcdiff -S identical): record it as functional`.
  Extra: the tool retries and prints that the placement pass accepts `... 524ef8 6deda3` (O3b strips ".sae", MIDDW widens to 0x6deda0).
- G2 onPreRender + onRender + addLine at 0x524c48 6ded90: FAIL: `owner: recon/program/code/simGuiHudIntDamage_p1.cpp (line 718) already
  holds data [0x6ded90, 0x6ded9c) and text [0x524c48, 0x524d04)` (also simGuiHudChat_p3 text 0x524d04 and _p2 text 0x5251dc).
- G3 addLine with `SimGui::teamIndex(BYTE)` put back: FAIL: `unresolved external SimGui::teamIndex(unsigned char) __fastcall
  (@SimGui@teamIndex$qqruc, retail 0x4194c4)`; the block line names teamHost_p1.cpp (line 1063) and the name its object has there.
- G4 `--at 0x524c48`: `tools/swaps.txt:718  recon/program/code/simGuiHudIntDamage_p1.cpp 524c48 6ded90   text [0x524c48, 0x524d04)  (prep.log)`.
- G5 every 40th active line (25 lines, each as if new, own line left out): 25 of 25 PASS, 0 false FAIL. Compared: 166 functions,
  25,476 B of _TEXT, 202 externals (138 inside other swapped files, 21 in library code); 1 of the 25 is an .asm line (object of work/m4).
  One run: median 3.8 s, 1.6 s to 4.5 s (compile 2.5 s, placement 1.5 s); a failing run with both placement retries 7.5 s.
Reused: calibrate.compile_at, accept_run's raw-byte rule, funcdiff (plain, -s, -S, XT), delink_retail --prep-only on the one object,
obj_externs.fixups/layout, probes/lib_extern_check's library rule, the ranges of work/m4/prep.log and tables/split_verified.csv.
NOT checked (a PASS is a hint; check_state --full is the proof): bytes of the communals the object keeps; names OTHER swapped files use
for addresses inside the new object (it must define them); link order and communal ownership over the whole list (traps 17-18);
externals referenced only from communals; import thunks, library data; _INIT_/_EXIT_; ranges of lines newer than work/m4/prep.log
(start address only, counted in the output); tools/swaps_batch_wip.txt (check_state does not use it). Each failure kind has one known case.
