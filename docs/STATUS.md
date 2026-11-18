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
`ghidra/proj/` (1.004 Ghidra project from the old PC, not opened here), `ghidra/proj_retail/` (retail 1.000, analysed here), `ghidra/ss_names.tsv`, `data/archive/` (pre-release disc
archives, ATR 1/2 installers, official patches, vault with Dynamix tool binaries, installed game folder without media), `data/pick/`,
`data/iso/`; listings in `data/archive_lists/`. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it). Neither holds source,
maps, objects or debug info.

**Evidence found so far (PROGRESS_LOG, last entries):** 13 Dynamix tool binaries built with Borland **with assertions on**, 1998-05 to
2000-01 (`TexTable.exe`, vault `Starsiege Tools/ZEDs/bin/*`: mpMerger 1999-02-17, zedLight, zedBuild, zedShape, VT, VMerge, `dBdgfx.dll` ...).
They name 73 `code\*.cpp` files with their assert texts, among them builds of streamio, stringTable, tagDictionary, ts_material,
resManager, persist, bitstream, m_qsort, g_ddraw and the itr* files; dev trees `D:\Phoenix`, `C:\work\ds`. TexTable's 33 classes shared with
retail all have retail's size. No debug-information files anywhere. Not yet compared function by function (no tool for it yet). Table of all 75 distinct exes/dlls on
hand: `tables/evidence_builds.csv` (`scripts/pe_triage.py`).

**Next:** `docs/WORK_PACKAGES.md` (written for a cheaper model: one package at a time, each with a gate and a stop rule). Order:
(A3 done) B1 swap in the 20 files whose functions are all exact -> B2 near misses (1-4 bytes:
SimPlaceContainer, ts_partInstance, simdebris, simGuiComboBox) -> C1 compare back-ported files with the assertion-on tool binaries
(has a go/no-go calibration) -> C2 unpack the pre-release installers -> D1 faster `check_state` -> D2 hook precision -> D3 placement
checks for shared-string `_DATA`. For a stronger model: larger back-ports (gsdevice, simGuiTextEdit, ...), the pilot on one
Starsiege-only file (plan §0a M5b; candidates: event classes at 0x420fa8-0x422764), the causes of the parked files (quirks O3, L3).
The share copy is complete and verified (1,161 of 1,164 files; 3 IDA working files were locked on the old PC).

**Ghidra retail export: done, A3 done (sixth session).** `data/ghidra_export_retail/` (13,918 functions, **retail addresses**, 3 min to
regenerate with `tools/ghidra_export`; Java 25 installed) covers 12,316 of the 13,376 function-table rows = 92.08%; the other 1,060 are
741 type descriptors, 316 thunks and 3 rows that are not function starts (`python3 -I scripts/export_gaps.py`, `tables/export_gaps.csv`).
Use `scripts/gfn.py data/ghidra_export_retail 0xADDR`; `data/ghidra_export` is the 1.004 one.

**Pending owner questions:** commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this one disk).
**Disk:** ~940 GB free.
