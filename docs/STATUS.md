# Status (keep this short; update at the end of every task)

**State (2026-11-17, end of second session).** Plan: `MATCHING_BUILD_PLAN.md` §9/§9a. Curated handoff: `HANDOFF_MATCHING.md` (§6 next, §8 traps).
Prompt for a new session: `NEXT_SESSION_PROMPT.md`. Step-by-step history and every 1999 difference with its evidence: `PROGRESS_LOG.md`.
- **M0** toolchain met. **M2** met: the retail exe relinks from delinked objects + the original BC5 libraries, identical outside a 541-byte
  uninitialised-byte mask and the order of `.reloc` entries; the relinked exe runs to the main menu under Wine (like retail).
- **M4** met, **M5 in progress: 46 files of `recon/` swap in, all in ONE relink, identical** (`tools/swaps.txt` + `m_matf.asm`;
  `tools/check_state --full`, ~4 min, must print `ALL CHECKS PASSED`). `scripts/swap_coverage.py`: 46 files, 218,790 B = **7.89% of game code**, 16,492 B = 3.94% of game data from source.
  Session start was 29 files / 3.90% of game code.
- **1999 headers** (private `recon/include/`, searched first): `m_qsort.h`, `persist.h`, `streamio.h`, `bitstream.h`, `fxRenderImage.h`,
  `ts_material.h`, `simGuiCanvas.h`, `simGuiCtrl.h`, `gwCanvas.h`, `grdBlock.h`. Sizes now equal retail RTTI for the classes they define.
- **Compile coverage:** 63 of the 72 most-populated Tribes TUs compile against the 1999 headers (Tribes `streamio` and `simGuiCtrl`
  originals no longer do; their `recon/` copies are what build). `tu_report.py`: 1,694 of 1,895 functions exact over those 63 files.

- **Back-port tooling (new):** `scripts/port_file.py NAME [--init]` (build + report + find_whole + swaps line), `scripts/funcdiff.py OBJ SYM`
  (aligned diff vs retail), `tools/check_state --m4` (recon-only relink, ~70 s; `--full` stays the gate), skill `.claude/skills/backport`, and a
  PreToolUse hook blocking `recon/include` / `delink_retail.py` edits while check_state runs. See `HANDOFF_MATCHING.md` §6/§7.

**Next (in order):**
1. Coverage tables are current as of 183ac94; re-run `compile_coverage.py 72 -j 6` and `tu_report.py` only if recon changed since. Keep back-porting closest first: `ts_material` (resolveRender pairs,
   prepareRender statics), `ircClient`, `simTreeView`, `gwCanvas` (out-of-line `surfaceChanged`, 0x569954), `simBase`, `gOGLDev`, ...
2. **Big lever: the 1999 `TS::Camera`** (444 B vs 400; layout notes in `PROGRESS_LOG.md`) blocks `itrinstance`, `ts_PointArray`,
   `ts_camera` and most TS rendering files.
3. Parked: `simGuiTextWrap` (code exact; retail has no `_DATA` for it, open why), `streamio` (other code where `writeString` was).
4. Later: M3 tooling, Starsiege-only code (~43% of `.text`, no source). **`.reloc` order is no longer open:** all 17 pages fully inside recon files
   already have retail's order (`scripts/reloc_pages.py`), so it converges as files swap in; the delinked rest needs only a post-link rewrite.

**Pending owner questions:** commit/push policy (nothing is pushed; `recon/` and `tribes/` must stay private).
**Disk:** about 2 GB free on `/`; the CD image is still in `~/claude/STARSIEGE1 - English.zip`, install files in `data/install1000/`.
