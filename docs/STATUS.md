# Status (keep this short; update at the end of every task)

**State (2026-11-17, fourth session).** Plan: `MATCHING_BUILD_PLAN.md` §9/§9a. Curated handoff: `HANDOFF_MATCHING.md` (§6 next, §8 traps).
Prompt for a new session: `NEXT_SESSION_PROMPT.md`. Step-by-step history and every 1999 difference with its evidence: `PROGRESS_LOG.md`.
- **M0** toolchain met. **M2** met: the retail exe relinks from delinked objects + the original BC5 libraries, identical outside a 541-byte
  uninitialised-byte mask and the order of `.reloc` entries; the relinked exe runs to the main menu under Wine (like retail).
- **Fourth session:** the 1999 `TS::Camera` layout is in `recon/include/ts_camera.h` (one TOC stack, lazy TOW/TOS, no fCC; evidence in
  PROGRESS_LOG) and `ts_camera` swaps in (24/24): **53 files, 275,792 B = 9.94% of game code**. New tools: `scripts/try_variants.py`,
  `tu_report --file` `hint:` lines (UNPLACED functions inside a longer neighbour); skill and HANDOFF §8 traps 15-16.
- **M4** met, **M5 in progress: 53 files of `recon/` swap in, all in ONE relink, identical** (`tools/swaps.txt` + `m_matf.asm`;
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
1. Queue (closest first, from `tables/tu_report.csv`): the TS::Camera users now unblocked (itrinstance, ts_PointArray, ts_CelAnimMesh:
   21/25 exact, notes in PROGRESS_LOG; open: how 1999 callers get `getCC()`), then gsdevice, gOGLSfc, netCSDelegate, simStarField, MissionEditor, simPlanet, ... Widen `compile_coverage.py`
   past the top 72 TUs: only 13 of the 72 are left.
2. Re-run `compile_coverage.py` + `tu_report.py` (the Camera header changes most TS files' scores).
3. Parked: `simGuiTextWrap` (code exact; retail has no `_DATA` for it, open why), `streamio` (other code where `writeString` was).
4. Later: M3 tooling, Starsiege-only code (~43% of `.text`, no source). **`.reloc` order is no longer open:** all 17 pages fully inside recon files
   already have retail's order (`scripts/reloc_pages.py`), so it converges as files swap in; the delinked rest needs only a post-link rewrite.

**Pending owner questions:** commit/push policy (nothing is pushed; `recon/` and `tribes/` must stay private).
**Disk:** about 2 GB free on `/`; the CD image is still in `~/claude/STARSIEGE1 - English.zip`, install files in `data/install1000/`.
