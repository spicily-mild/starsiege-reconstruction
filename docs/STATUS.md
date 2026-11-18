# Status (keep this short; update at the end of every task)

**Moved to the Windows PC (WSL2 Ubuntu, 2026-11-18):** `tools/check_state --full` reproduces the old machine exactly (ALL CHECKS PASSED,
77 files, 107,231 bytes differ, 0 outside .reloc) in 2 min 20 s. Setup: `docs/WSL2_SETUP.md`. Open: `.venv/` is tracked in git (1,135 files)
and shows as modified after the rebuild; it should be untracked and ignored.

**Batch progress (2026-11-18, WSL2):** all 171 swaps of `tools/swaps_batch_wip.txt` now link and every swapped file lands at its
retail address (`swap_shift.py`); bytes differing outside .reloc fell from 1,314,206 to 125,907. Fixed in `delink_retail.py`: communals a
later swap keeps are dropped from earlier objects (`omf_communal.py`, placeholder COMDEF so ILINK32 does not crash); `tools/communal_pins.txt`
exports communals whose retail copy is in a delinked block (type descriptors named only by other descriptors; find them with
`scripts/find_pins.py OBJ`); simConsolePlugin gets `_DATA=6eef78` (its vtables). **Open:** data shifts, first -20 B at 0x6f4bd4
(`TS::RenderItem` vtable at the end of terrainPlugin's data is not laid out there; two attempted fixes did not change it), then
`anchor_shift.py` lists the rest. Committed `tools/swaps.txt` (77 files) still passes `--full` with the new delinker.

**IN PROGRESS (2026-11-18, end of fourth session): batch of ~94 unchanged Tribes files, NOT yet passing.** Committed state = 77 files
(`tools/swaps.txt`, `check_state --full` passes). The batch list is `tools/swaps_batch_wip.txt` (170 active lines, 12 parked with reasons);
the recon copies are committed in `recon/`. How it was found: `compile_coverage.py --all` (every Tribes .cpp: 307 of 372 compile,
4,260 of 5,298 functions exact; `work/tuall.log`), then `scripts/find_ready.py work/tuall.log` (124 fully exact, 106 whole).
**Update:** the 3 placement conflicts are parked in `swaps_batch_wip.txt` (167 active lines). `scripts/batch_swap.py` automates the
loop (round = `check_state --m4`); its first run showed a +52 B growth INSIDE simGuiConsolePlugin (committed, start correct, ends late),
so a candidate makes it lay out a communal (trap 18 variant the placement check misses); the tool now stops there instead of parking
later files. Next: find that communal in `work/retail_relink/x.map` (symbols in its linked range that are not its own) and park the
candidate defining it; `scripts/omf_communal.py` (drop a communal from an object, keeping references) is ready to hook into
`delink_retail.py` as the real fix for trap 18. **To resume:** `cp tools/swaps_batch_wip.txt tools/swaps.txt`; re-run `delink_retail.py --swaps work/m4/all.swaps --prep-only` until `PREP: 0`, then `tools/check_state --m4`;
on a shift run `python3 -I scripts/swap_shift.py` (first swapped file off its retail address; the culprit is usually just before it).
simDictionary and simev were parked while chasing the +52 B shift that simLightGrp's communals caused; they may be innocent: retry them.
When it passes: `--full`, `swap_coverage.py`, PROGRESS_LOG entry, commit both repos.
**Tools added this session (committed with this note):** `delink_retail.py --prep-only` (all placement failures, link-order overlaps and
communal-ownership conflicts at once, seconds instead of a 70 s relink each), the ILINK32 dropped-object check (trap 17), 3-digit object names,
clear SWAP FAILED messages; `scripts/find_ready.py`, `scripts/swap_shift.py`, `compile_coverage.py --all`.

**State (2026-11-17, fourth session).** Plan: `MATCHING_BUILD_PLAN.md` §9/§9a. Curated handoff: `HANDOFF_MATCHING.md` (§6 next, §8 traps).
Prompt for a new session: `NEXT_SESSION_PROMPT.md`. Step-by-step history and every 1999 difference with its evidence: `PROGRESS_LOG.md`.
- **M0** toolchain met. **M2** met: the retail exe relinks from delinked objects + the original BC5 libraries, identical outside a 541-byte
  uninitialised-byte mask and the order of `.reloc` entries; the relinked exe runs to the main menu under Wine (like retail).
- **Fourth session:** the 1999 `TS::Camera` layout is in `recon/include/ts_camera.h` (one TOC stack, lazy TOW/TOS, no fCC; evidence in
  PROGRESS_LOG); Camera users, 18 unchanged Tribes files found by widening coverage to 150 TUs, and simGuiActiveCtrl, g_ddraw,
  netPlugin (+1999 `netCSDelegate.h`) swap in: **77 files, 367,879 B = 13.26% of game code, 35,584 B = 8.50% of data**; all 35
  `.reloc` pages fully inside recon files in retail order. Parked: simGuiArrayCtrl (".sae" data), shellOpenPlugin (trap 17). New tools: `scripts/try_variants.py`,
  `tu_report --file` `hint:` lines (UNPLACED functions inside a longer neighbour), `port_file` places an ambiguous `_DATA`;
  skill and HANDOFF §8 traps 15-16.
- **M4** met, **M5 in progress: 77 files of `recon/` swap in, all in ONE relink, identical** (`tools/swaps.txt` + `m_matf.asm`;
  `tools/check_state --full`, ~4 min, must print `ALL CHECKS PASSED`). Third session added ts_material, simTreeView, gwCanvas, ircClient,
  simBase, gOGLDev (46 -> 52 files; `swap_coverage.py`: 269,188 B = **9.70% of game code**, 22,684 B = 5.42% of game data). `.reloc` order: solved in
  practice (pages fully inside recon files keep retail's order, `scripts/reloc_pages.py`).
- **1999 headers** (private `recon/include/`, searched first): `m_qsort.h`, `persist.h`, `streamio.h`, `bitstream.h`, `fxRenderImage.h`,
  `ts_material.h` (+ haze statics, finishRender), `simGuiCanvas.h`, `simGuiCtrl.h`, `gwCanvas.h` (no onWindowPosChanged), `grdBlock.h`. Sizes now equal retail RTTI for the classes they define.
- **Compile coverage:** 63 of the 72 most-populated Tribes TUs compile against the 1999 headers (Tribes `streamio` and `simGuiCtrl`
  originals no longer do; their `recon/` copies are what build). `tu_report.py`: 1,694 of 1,895 functions exact over those 63 files.

- **Back-port tooling (new):** `scripts/port_file.py NAME [--init]` (build + report + find_whole + swaps line), `scripts/funcdiff.py OBJ SYM`
  (aligned diff vs retail), `tools/check_state --m4` (recon-only relink, ~70 s; `--full` stays the gate), skill `.claude/skills/backport`, and a
  PreToolUse hook blocking `recon/include` / `delink_retail.py` edits while check_state runs. See `HANDOFF_MATCHING.md` §6/§7.

**Next (in order):**
1. Queue (`work/tu150.log` / `tables/tu_report.csv`, 150 TUs): gsdevice, simGuiTextEdit, esfTrail, gOGLSfc, gfxPlugin, simGuiPlugin,
   netCSDelegate (needs no timeDemo now), simVolumetric, simWorld (ctor at 0x58bf50), ... 59 of 150 TUs do not compile yet.
   `getCC()`: retail computes it inline from fTOC (PROGRESS_LOG); add to ts_camera.h when porting simInteriorShape/simInterior.
   Trap 17 (ILINK32 drops unreferenced objects): open how the 1999 link kept dead code; it blocks shellOpenPlugin. Older queue: gsdevice, gOGLSfc, netCSDelegate, simStarField, MissionEditor, simPlanet, ... Widen `compile_coverage.py`
   past the top 72 TUs: only 13 of the 72 are left.
2. Re-run `compile_coverage.py` + `tu_report.py` (the Camera header changes most TS files' scores).
3. Parked: `simGuiTextWrap` (code exact; retail has no `_DATA` for it, open why), `streamio` (other code where `writeString` was).
4. Later: M3 tooling, Starsiege-only code (~43% of `.text`, no source). **`.reloc` order is no longer open:** all 17 pages fully inside recon files
   already have retail's order (`scripts/reloc_pages.py`), so it converges as files swap in; the delinked rest needs only a post-link rewrite.

**Pending owner questions:** commit/push policy (nothing is pushed; `recon/` and `tribes/` must stay private).
**Disk:** about 2 GB free on `/`; the CD image is still in `~/claude/STARSIEGE1 - English.zip`, install files in `data/install1000/`.
