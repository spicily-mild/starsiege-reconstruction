# Status (keep this short; update at the end of every task; figures from `python3 -I scripts/status_figures.py`)

**Handoff (2026-11-18, fifth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
`tools/check_state --full`: ALL CHECKS PASSED (3 min). Figures:
- swaps.txt: 168 active lines + `m_matf.asm` = **169 files in ONE relink, identical outside `.reloc`**; 14 parked (each with its reason).
- from source: 574,933 B = **20.72% of game code**, 61,340 B = 14.65% of game data; all 48 `.reloc` pages fully inside recon files in retail order.
- status table (synced from the relink): 3,380 functions matching, 540,862 of 2,774,280 B = 19.496%.
- tu_report (all Tribes files that compile): EXACT 4,025 (686,804 B), CALLS 235, DIFF 270 (149,368 B), UNPLACED 768; 307 of 372 Tribes files compile.
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a for the current order).

**This session.** The batch of unchanged Tribes files landed (77 -> 169): the "data shift" was the delinker matching a vtable by its
bytes on zero bytes / another vtable (HANDOFF_MATCHING §8 trap 19, fixed in `delink_retail.py`), plus two shared-string files (parked).
New tools: `scripts/relink_triage.py` (run it after any failed relink), `scripts/pe_triage.py` (evidence triage), `scripts/status_figures.py`,
`tools/ssdiff status --from-relink` (run by `check_state --full`). Skills: `backport` (+ `traps.md`, batch workflow), `evidence-intake`,
`handoff`. `docs/BORLAND_QUIRKS.md` started. Details: `PROGRESS_LOG.md` (last entries).

**Inputs now on this machine** (all git-ignored): `data/ida/` (IDA function list `Starsiege_sourceAddresses.html`, two `.i64`, v3 `.idc`),
`ghidra/proj/` (Ghidra project, not opened here yet; no Ghidra installed), `ghidra/ss_names.tsv`, `data/archive/` (pre-release disc
archives, ATR 1/2 installers, official patches, vault with Dynamix tool binaries, installed game folder without media), `data/pick/`,
`data/iso/`; listings in `data/archive_lists/`. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it). Neither holds source,
maps, objects or debug info.

**Evidence found so far (PROGRESS_LOG, last entries):** 13 Dynamix tool binaries built with Borland **with assertions on**, 1998-05 to
2000-01 (`TexTable.exe`, vault `Starsiege Tools/ZEDs/bin/*`: mpMerger 1999-02-17, zedLight, zedBuild, zedShape, VT, VMerge, `dBdgfx.dll` ...).
They name 73 `code\*.cpp` files with their assert texts, among them builds of streamio, stringTable, tagDictionary, ts_material,
resManager, persist, bitstream, m_qsort, g_ddraw and the itr* files; dev trees `D:\Phoenix`, `C:\work\ds`. TexTable's 33 classes shared with
retail all have retail's size. No debug-information files anywhere. Not yet compared function by function (no tool for it yet).

**Next (in order):**
1. Second target from the tool binaries: let `find_whole.py`/`tu_report.py` take another exe, compile a recon file with assertions on
   and compare it with a tool's build of the same file (first a file that already matches retail, e.g. filrstrm, to test the 1998-runtime
   caveat; then the parked streamio, stringTable, tagDictionary). Then the ATR 1 builds (unpack the installers with 7z) and `pick/`.
2. Ghidra here + a decompile export of the **retail 1.000** exe (the current export has 1.004 addresses).
3. Pilot: rebuild ONE small Starsiege-only file whole and swap it in (plan §0a); it decides whether the brief generator / queue get built.
4. Keep back-porting, closest first: gsdevice, simGuiTextEdit, esfTrail, gOGLSfc, gfxPlugin, simGuiPlugin, netCSDelegate, simVolumetric,
   simWorld (ctor at 0x58bf50); 65 Tribes .cpp do not compile yet. `getCC()`: retail computes it inline from fTOC.
5. Parked causes to solve: shared-string `_DATA` (BORLAND_QUIRKS O3: simGuiTextWrap, simGuiArrayCtrl, simGuiSlider, simGuiTestCtrl,
   grdHeight, redbook, grdHRLM, simInteriorGrouping), dead code the linker drops (L3: shellOpenPlugin, simCollideable), `streamio`.
6. Later: `check_state` compiles in parallel with a cache; communals in `tu_report.py`; official 1.004 from the patch programs (M8).

**Pending owner questions:** commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this one disk).
**Disk:** ~940 GB free.
