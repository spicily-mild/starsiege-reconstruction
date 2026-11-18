# Status (keep this short; update at the end of every task; figures from `python3 -I scripts/status_figures.py`)

**Handoff (2026-11-18, sixth session; packages A3 and B1 done).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
`tools/check_state --full`: ALL CHECKS PASSED (3 min). Figures (`python3 -I scripts/status_figures.py`):
- swaps.txt: 176 active lines + `m_matf.asm` = **177 files in ONE relink, identical outside `.reloc`**; 26 parked (each with its reason).
- from source: 590,678 B = **21.29% of game code**, 62,597 B = 14.95% of game data.
- status table (synced from the relink): 3,464 functions matching, 555,326 of 2,774,280 B = 20.017%.
- tu_report (all Tribes files that compile): EXACT 4,025 (686,804 B), CALLS 235, DIFF 270 (149,368 B), UNPLACED 768; 307 of 372 Tribes files compile.
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a for the current order).

**This session (sixth).** A3: the Ghidra retail export now has 13,918 functions (see below). B1: of the 20 Tribes files whose functions
are all exact, **8 are swapped in** (169 -> 177: RVecAlloc, g_surfac, gdmanag, gwDialog, gwtool, inspect, p_edge, ts_light; their zero
or tiny `_DATA` is placed by the delinker from the object's own fixups when the swaps line gives no `_DATA` address), **11 are parked as
shared-string `_DATA`** (F3: `.sae`, `.dtb`, `.bay` strings with no copy of their own in retail) and **simPalette is parked** because one
131-character message string of the Tribes file does not occur in retail (a 1999 text difference; B2/B3 list). No code was edited.
Fifth session (tools `relink_triage.py`, `pe_triage.py`, `status_figures.py`, the skills, trap 19): `PROGRESS_LOG.md`.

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
(A3, B1 done) B2 near misses (1-4 bytes:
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
