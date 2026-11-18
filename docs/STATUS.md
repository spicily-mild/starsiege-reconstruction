# Status (keep this short; update at the end of every task)

**Handoff (2026-11-18, end of the fourth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (moved from the old Linux PC; setup in
`docs/WSL2_SETUP.md`). `tools/check_state --full` passes here exactly as on the old machine: ALL CHECKS PASSED, **77 files** in
`tools/swaps.txt`, 107,231 bytes differ, 0 outside .reloc (2 min 20 s). `.venv/` is no longer tracked (`.gitignore`).
Committed and verified = the 77-file state. Work in progress = the batch below.

**Batch in progress: ~94 Tribes files that compile byte-identical to 1999** (`tools/swaps_batch_wip.txt`, 170 active lines, parked ones
commented with reasons; recon copies committed). Found by `compile_coverage.py --all` (307 of 372 Tribes .cpp compile, 4,260 of 5,298
functions exact; `work/tuall.log`) + `scripts/find_ready.py`. State: all 171 swaps link, every swapped file lands at its retail address
(`scripts/swap_shift.py`), bytes off outside .reloc 125,907 (was 1,314,206). **Open: data-segment shifts**, first -20 B at 0x6f4bd4
(`TS::RenderItem` vtable at the end of terrainPlugin's data is not laid out there; two attempted fixes had no effect, both reverted).
To resume: `cp tools/swaps_batch_wip.txt tools/swaps.txt && tools/check_state --m4`, then `python3 -I scripts/anchor_shift.py` and
`swap_shift.py`; `scripts/find_pins.py OBJ` for a file that grew. Never commit `tools/swaps.txt` unless `--full` passes; otherwise
`git checkout tools/swaps.txt` before committing. `scripts/batch_swap.py` automates parking but stops when a committed file grows.
Delinker fixes this session (HANDOFF_MATCHING §8 traps 17-18): dropped-object check, `--prep-only` placement check (run by check_state),
communals a later swap keeps are dropped from earlier objects (`scripts/omf_communal.py`), communal pins (`tools/communal_pins.txt`).

**Old Windows PC** (archives HANDOFF.md item 11 lists as unexamined: beta discs, ATR pre-release builds, Action Pack CD, Ghidra project):
now `DESKTOP-43J488R` at 192.168.1.107 (DHCP; was .121), share `\\192.168.1.107\claude`. Guest access is refused; connect with the
owner's account (`net use Z: \\192.168.1.107\claude /user:"DESKTOP-43J488R\NO ONE" * /persistent:yes`; ask the owner, never store
the password in the repo). Copy read-only into `data/` (untrusted data rules). Retail disc 2 is examined (media only, PROGRESS_LOG).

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
1. Finish the batch (above). Then `--full`, `swap_coverage.py`, a PROGRESS_LOG entry, commit both repos.
2. Queue (`work/tuall.log`, all Tribes TUs): gsdevice, simGuiTextEdit, esfTrail, gOGLSfc, gfxPlugin, simGuiPlugin, netCSDelegate (needs no
   timeDemo now), simVolumetric, simWorld (ctor at 0x58bf50); 65 Tribes .cpp do not compile yet. `getCC()`: retail computes it inline from
   fTOC (PROGRESS_LOG); add to ts_camera.h when porting simInteriorShape/simInterior.
3. Parked: shared-string `_DATA` (simGuiTextWrap, simGuiArrayCtrl, simGuiSlider, redbook, grdHRLM, simInteriorGrouping; precompiled
   header theory untested), trap 17 dead code (shellOpenPlugin, simCollideable), `streamio`.
4. Evidence: `RemapArt.exe` (disc 1, Borland, links Darkstar GFXBitmap/Persistent/StreamIO) as a second 1999 build of shared files;
   the old Windows PC's archives.
5. Later: M3 tooling, Starsiege-only code (~43% of `.text`, no source).

**Pending owner questions:** commit/push policy (nothing is pushed; `recon/` and `tribes/` must stay private).
**Disk:** plenty (WSL2, ~950 GB free). CD images in `data/cd_images/`, disc 1 unpacked in `data/install1000/`.
