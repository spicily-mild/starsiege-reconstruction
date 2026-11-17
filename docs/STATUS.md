# Status (keep this short; update at the end of every task)

**State (2026-11-17, end of session).** Plan: `MATCHING_BUILD_PLAN.md` §9/§9a. Curated handoff: `HANDOFF_MATCHING.md`. Prompt for a new session: `NEXT_SESSION_PROMPT.md`. Step-by-step history: `PROGRESS_LOG.md`.
- **M0** toolchain met. **M2** met: the retail exe relinks from delinked objects + the original BC5 libraries, identical outside a 541-byte
  uninitialised-byte mask and the order of `.reloc` entries; the relinked exe **runs to the main menu under Wine** (like retail).
- **M4** met, **M5 in progress: 29 files of `recon/` swap in, all in ONE relink, identical** (`tools/swaps.txt` + `m_matf.asm`;
  `tools/check_state --full`, ~3 min, must print `ALL CHECKS PASSED`). That is 108,290 B = **3.90% of game code** and 2.28% of game data
  built from source. 25 are Tribes files unchanged; 4 are back-ported to 1999 (`m_matf.asm`, `gwDeviceManager`, `stringTable`, and
  `tagDictionary` via the 1999 header `recon/include/m_qsort.h`).
- **Compile coverage:** 65 of the 72 most-populated Tribes TUs compile (`scripts/compile_coverage.py`, `tables/compile_coverage.csv`).
- **Work queue:** `scripts/tu_report.py` ranks the compiling files by bytes still to fix; `--file NAME` shows the first difference per
  function (`HARNESS.md`). 1,713 of 1,979 functions exact over the 65 files.

**Next (in order):**
1. Keep back-porting from the top of `tu_report.py` (after re-running `compile_coverage.py` so objects use the current compile path):
   `simShape` 120 B, `simPreLoadManager`, `simTrigger`, `simVolume`, `resManager`, `consoleInternal`, ... Each fix: edit the copy in
   `recon/<library>/code/`, `scripts/recon_build.py`, `tu_report.py work/m4 --file NAME`, then `find_whole.py work/m4`, add a line to
   `tools/swaps.txt`, run `tools/check_state --full`. Record each 1999 difference (it is developer history) in `PROGRESS_LOG.md`.
2. **1999 class layouts in `recon/include/`** (the big lever): `simGuiTextWrap` shows a member at 0x26c in retail vs 0x25c compiled, so a
   SimGui base class differs by 16 bytes; fixing a shared header unblocks many files. Use RTTI sizes (`class_diff_retail_1004.csv`, RETAIL layouts).
3. Parked: `streamio` (retail has a type descriptor + ctor + dtor where Tribes has `writeString(const char*,int)`); the 7 TUs that do not
   compile (DirectInput 8 / later Win32 code: post-1999, not worth shimming).
4. Later: M3 tooling (auto-fixer, briefs), `.reloc` order rule (or a post-link rewrite), Starsiege-only code (~43% of `.text`, no source).

**Pending owner questions:** commit/push policy (nothing is pushed; `recon/` and `tribes/` must stay private).
**Disk:** about 2 GB free on `/`; the CD image is still in `~/claude/STARSIEGE1 - English.zip`, install files in `data/install1000/`.
