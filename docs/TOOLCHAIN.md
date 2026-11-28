# Toolchain calibration

## Result (2026-11-16, `scripts/calibrate.py`)
Compiler: **Borland C++ 5.02** (bcc32 5.2, TLINK32 2.0.68) under Wine, via `tools/bcc32`.
Flags: the Tribes makefile set (`darkstar/makes/BORLAND.MAK` CPPFLAGS, without `-v`):

    -5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32

(Figures updated 2026-11-16 after the ctor/dtor rename and the switch to retail extents, see below.
Before both: base 94 exact of 172.)

Method: 199 Tribes functions (12 TUs that compile; 1.004 addresses from `verified_matches.csv`,
paired to retail 1.000 through `crossbuild_1004_1000.csv`; function extent = size in the retail analysis), compiled per flag
set, diffed against retail with OMF fixup locations masked. EXACT = same length and all unmasked bytes.

| flag set | exact / 199 | mean % |
|---|---|---|
| base (above) | 135 (157 with call targets) | 82.7 |
| `-a1` | 127 | 82.6 |
| `-O-i` | 101 | 75.6 |
| `-x` (exceptions on) | 96 | 66.4 |
| base + `-v` | 73 | 64.8 |
| `-4` / `-6` | 60 | 62.1 |
| `-O1` | 54 | 64.6 |
| `-Od` | 37 | 46.3 |
| `-k` | 17 | 25.5 |
| no `-pr` | 0 | 12.9 |

Reading: `-pr`, `-k-`, `-O2`, `-5`, `-x-` and `-a4` are pinned down. `-a8`, `-vi`, `-O-b`, `-f`/`-ff`
and `-Jg` made no difference on these functions (they do not constrain the flags). Retail was built
without `-v`. The exit test (at least 10 exact) is met.

## Caveats
- Only 12 of the 72 most-populated TUs compile: the rest need generated `*.strings.h`, DirectX 8 or
  newer Win32 headers that BC5.02 lacks. `powf` is shimmed (`-Dpowf(a,b)=...`, affects `m_pow2` only).
- Of the 172 base-set functions, 117 are at 95% or better and 16 had no matching symbol; the near
  misses (typically 98-99%) are the next thing to study (RTL helpers, inline expansion, header order).
- Retail function extent is taken as the 1.004 size (same-size pairs only). Equal size does not prove equal code.
- RTL/library identification (`cw32mt.lib`, `c0w32.obj`) is not done yet (plan step 1.4).

## Near-miss study (base flags; `scripts/near_miss.py <addr>` shows the disassembly diff)
The 78 functions that are not exact (94 are), classified:

| class | n | meaning |
|---|---|---|
| exact + call targets only (`exact_calls` column) | 23 | code identical; the rel32 target of a call to another function in the same TU differs because layout/neighbour sizes differ. Not a codegen difference. |
| prefix identical, length differs | 30 | extent artifact: my candidate extent runs to the next PUBDEF (swallows unnamed statics/inline code), or the retail extent (1.004 size) swallows the next function. Tiny functions (`StreamIO::*`, `IntNode::evalInt`) dominate. |
| real difference | 9 | see below |
| no symbol in the obj | 16 | inline-only, templates, operators or names the mangler cannot build |

Real differences:
- **Wrong table names (ctor vs dtor).** `tables/verified_matches.csv` has 0 destructor names, but 79 of
  its 125 ctor names carry 2-4 addresses. `name_match` appears to fold `~X` into `X`. Checked against the
  compiled `$bdtr` symbols: `0x56f288`-pair `DataChunker::DataBlock::DataBlock` (retail 0x55d894) and
  `FileInfo::FileInfo` (retail 0x579878) are **exact as the destructors**; `ResourceManager::ResourceManager`
  second address (retail 0x560770) is `~ResourceManager` at 95.6% (retail extent includes the next tiny
  function; rest is a call target). So some "verified" ctor names are wrong; the second address of a
  duplicated ctor name is probably the destructor. Not fixed in the table yet.
- **Source differs from Tribes** (real divergence, not toolchain): `~Dictionary` null-checks `table` before
  the delete (Tribes calls delete[] directly); `~DataChunker` has no `hc` heap-check object.
- **Calling convention of `m_qsort`**: `TagDictionary::sortIdVector` and `Dictionary::exportEntries` push the
  four qsort arguments on the stack with the Tribes header; retail passes them in eax/edx/ecx + one push
  (register convention). Starsiege's header declared it differently from Tribes (or the retail m_qsort is
  `__fastcall`). A header-level difference, not a flag difference. **Confirmed 2026-11-17:** with `m_qsort.h` declaring it without
  `__cdecl` (`recon/include/`), `tagDictionary.cpp` compiles to retail's bytes.

Conclusion: none of the non-exact functions points at a different compiler or flag set. Counting call-target
layout as equivalent, 117 of 172 match; the rest are table errors, source differences and extent artifacts.

## Ctor/dtor rename (2026-11-16)
`scripts/fix_dtor_names.py data/ghidra_export --apply` renamed **18** rows of `tables/verified_matches.csv`
from `X::X` to `X::~X` (`source_name` only; `list_name` is the IDA name and unchanged). Rule: a ctor-named
row whose 1.004 decompile has the Borland destructor shape (`if (this) { ...; if (flags & 1) operator_delete(this); }`).
Check against the calibration: all 5 destructors confirmed by compiled `$bdtr` symbols are flagged, 0 of the
10 functions that match exactly as constructors are. The list with evidence is `tables/ctor_dtor_renames.csv`.
After the rename the base set is 96 exact / 119 with call targets.
Not done / open:
- `source_loc` of renamed rows still points at the constructor's line (the dtor's line was not looked up).
- `tables/function_names_master.csv` (`best_name`) was **not** changed; rebuild it from the table or patch the
  18 addresses so the two agree.
- 64 ctor names still have more than one address; 193 ctor-named rows were not flagged. Those can be real
  constructor variants or destructors with a different shape (no deleting flag, e.g. trivial/inline). Unchecked.

## Retail-native analysis (2026-11-16)
Plan step 2.1 started. `analyze_binary.py` and `extract_rtti.py` were run directly on the retail exe
(output `work/out1000/`, regenerable: `objdump` listing in `work/text1000.asm`, then the two scripts):
13,376 function starts, 1,229 class-like RTTI entries (926 with vtables), 21,549 vtable slots.
- All 7,117 crossbuild pairs land exactly on a retail function start (1:1). So retail extents are now
  known for every pair and `calibrate.py` no longer needs the same-size restriction
  (`--same-size-only` restores the old behaviour).
- `scripts/carry_names_retail.py work/out1000` writes `tables/function_names_retail.csv`: 4,329 retail functions
  carry a 1.004 name (method prefixed `carried:`, confidence unchanged); 4,330 sit in a retail vtable by the
  retail exe's own RTTI. Independent check: of 1,818 carried vtable-based names that also sit in a retail
  vtable, the class agrees in all 1,818.
- Calibration with retail extents (base flags): 135 exact / 199, 157 with call targets forgiven (was 96/172).
  Non-exact: 22 call targets only, 9 extent/length, 10 real differences (source changes or `m_qsort`
  convention, e.g. `sortIdVector`, `exportEntries`, `~Dictionary`, `~DataChunker`, `FileWStream::open`),
  23 with no symbol.

### Remaining retail passes (2026-11-16) — `sh scripts/run_retail_passes.sh`
Runs the whole 1.004 naming pipeline on the retail exe into `work/out1000/` (git-ignored: it holds
Tribes-derived source indexes). `make_retail_function_list.py` builds the retail `function_list.csv` from the
carried IDA names (`sub_XXXXXX` for the rest). Passes: analyze_binary, extract_rtti, index_source_strings,
parse_src_classes, match_strings, verify_matches, propose_sub_names, name_virtual_overrides. Results:
- **Verification on retail bytes:** 1,728 `name_match` rows (every function that has both a 1.004 name and a
  crossbuild pair). Same `source_name` as 1.004 for 1,717; the 11 that differ are the renamed destructors (the
  retail list still carries the old IDA names). Confidence equal for 1,652, lower for 56, higher for 20. Of the 749
  1.004 functions at conf >= 70, 711 stay >= 70 on retail; the other 38 are candidates for "changed between 1.000 and
  1.004". 846 verified 1.004 names have no crossbuild pair yet (more pairing would widen this).
- **Vtable naming on retail:** 16,462 inherited slots, 1,764 named overrides, 368 sibling-vote names, 924 new
  virtuals, 983 ctor/dtor candidate functions. Backtest of override names against list names: 94.9%.
- **Class diff 1.000 vs 1.004** (`scripts/class_diff_retail.py` -> `tables/class_diff_retail_1004.csv`; RTTI
  false positives skipped): 531 classes same, 170 changed, 31 exist only in 1.004, 0 only in retail (1.004 is a
  superset). The 31 are the vehicle component definitions (`ArmorDefinition`, `EngineDefinition`, `ShieldDefinition`, ...,
  `MountableDefinition`), the mission editor (`FearMissionEditor`, `FearMissionPlugin`, `ME*` controls) and `SimCameraEdit`.
  Of the 170 changed, **145 gained exactly 2 virtual slots with no size change, all inherited from `SimGui::Control`**
  (51 -> 53 slots): 1.004 added two virtuals to `SimGui::Control`, shifting every GUI subclass vtable. 22 classes grew
  by 4-48 bytes (`LSMapper` +48, `SimGui::ScrollCtrl`/`GuiScrollCtrl`/`MatrixCtrl` +32, `ChatScheduler` +16,
  `PlayerPacketStreamClient`, `SimTed`, `SimTerrain` +8, many +4). For retail matching, use the retail layouts, not 1.004's.
- Not done: syncing `function_names_master.csv` dtor names; pairing the 846 unpaired verified names; finding which slots
  `SimGui::Control` gained (compare retail vs 1.004 vtable contents).

## RTL identification (2026-11-16, plan step 1.4)
`scripts/scan_lib.py` (results `tables/rtl_scan_retail.csv`): retail links BC5.02's **`C0W32.OBJ`** (startup) and
**`CW32MT.LIB`** (static MT RTL; 186 of 925 modules found byte-exact, relocations masked; the non-MT `CW32.LIB` finds 134)
plus **`IMPORT32.LIB`** thunks. This supports BC5.02 as the toolchain for the RTL too. Details: `docs/SPLIT_MAP.md`.

## Linker: ILINK32, not TLINK32 (2026-11-16)
`darkstar/makes/BORLAND.MAK` links with `ilink32.exe -c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+ <objs>, ... import32.lib cw32mt.lib`.
Linking a test program both ways and comparing the PE with retail 1.000 (`TOOLCHAIN` experiment, test files only):
| field | retail 1.000 | ILINK32 | TLINK32 |
|---|---|---|---|
| section names | `.text .data .tls .rdata .idata .edata .rsrc .reloc` | `.text .data .tls .rdata .idata .edata .reloc` | `CODE DATA .tls .rdata .idata .edata .reloc` (+ `.debug` with `-v`) |
| `.idata` characteristics | 0x40000040 | 0x40000040 | 0xc0000040 |
| TLS directory size (data dir 9) | 0x18 | 0x18 | 0x10 |
| linker version / subsystem version | 2.25 / 4.0 (from `-V4.0`) | 2.25 / 4.0 | 2.25 / 4.0 |
Also equal everywhere: image base 0x400000, section alignment 0x1000, file alignment 0x200, header size 0x400, stack
0x100000/0x2000, heap 0x100000/0x1000, characteristics 0x818e. So the retail exe was linked by **ILINK32** (`tools/ilink32`).
**Contribution alignment (2026-11-24, mid-dword device, docs/HARNESS.md):** ILINK32 starts every object's `_DATA` contribution on a dword
even when its SEGDEF asks for byte alignment (ACBP A=1); the gap is filled with 0x90. LEDATA records of one segment must come in offset
order (a record for offset 0 placed after the others was written at the segment's end), and a segment declared by a 16-bit SEGDEF (0x98,
as bcc32 writes `_DATA`) takes 0xA0 LEDATA records (an 0xA1 one there was misread).
**Timestamp** (and more: see "Uninitialised bytes" below): the PE timestamp is a time-dependent garbage value (retail 0x75892657 = 2032; two ILINK32 runs of the same
input differ in exactly 2 bytes, the timestamp). Every other byte of the output is deterministic, so a relink can only be
"identical except the timestamp"; patch the field to 0x75892657 as a last step.

## Assembler: TASM32 5.2 (2026-11-16)
`darkstar/makes/BORLAND.MAK` assembles `.asm` files with `tasm32.exe /t /m /ml /z /zi /w-MCP /DBORLAND`. BC5.02 does not include TASM32.
Provided by the owner: `GUI Turbo Assembler v5.1.msi` (a 2023 third-party IDE installer that bundles Borland TASM/TLINK/TD tools). The
installer was **not run**; its embedded cabinet was unpacked with 7z in a scratch directory and only `TASM32.EXE` was kept (sha256
`efcd055c...`, "Turbo Assembler Version 5.2, Copyright (c) 1988, 1999 Inprise Corporation", Win32 console, imports only `kernel32.dll`).
It lives in `~/.wine-bc5/drive_c/TASM/` (`tasm32.exe` and `BIN/TASM32.EXE`); wrapper `tools/tasm32`. Switch syntax: `/` starts a switch, so
use backslash paths (`'/i..\..\tribes\darkstar\Ml\Inc'`). **TASM crashes with more than ~13 `/i` directories.**
**Version note:** `Core/inc/types.inc` was written for an assembler where `EXTERNDEF` is not a keyword (TASM 5.0); in 5.2 it is, and the line
`EXTERNDEF equ GLOBAL` fails. `scripts/calibrate_asm.py` uses a patched copy (that one line removed) in `work/asm/shim/`; the Tribes tree is not edited.
**Calibration** (`scripts/calibrate_asm.py` -> `tables/asm_scan_retail.csv`): the 38 Tribes `.asm` files (without Tools/obs) all assemble; the
code/data segments of each are searched in retail with relocation holes wildcarded. **26 segments are found byte-identical, once each,
52,552 bytes** (22 code segments = 34,665 B = 1.25% of `.text`, and 4 data segments = 17,887 B). Examples: `m_matf.asm` (1,333 B at 0x64d6b0, the
exported `_m_Point3F_*` functions), `rn_persp.asm` (9,642 B code at 0x63d564 + 15,765 B data at 0x7099f4), `p_rastdc.asm` 6,810 B, `b_blit.asm` 3,300 B,
`rn_nptex.asm`, `p_scane.asm`, `ts_fast.asm` 1,283 B, `m_dot`, `m_base`, `m_trig` (code + 2,050 B data), `mipBlit`. So TASM 5.2 reproduces Dynamix's
object code for these modules (the 5.0/5.2 difference does not matter for them). Segments not found (19): 12 of 14 code segments have no
16-byte anchor anywhere in retail (probably modules the Starsiege link does not contain: `c_raster`, `p_rastn`, `r_raster`, `m_atan`, `m_atrig`, `m_bscan`,
`m_div`, `m_fix`, `m_log`, `m_map`, `m_mul`, `cpuid`, `stdlib`), and `rn_filln` matches 48% (a changed or different version); small `_DATA`
segments are ambiguous. These 22 code ranges are the first complete translation units confirmed byte for byte: split map rows with confidence `exact`.

## Uninitialised bytes in ILINK32 output (2026-11-16)
Besides the timestamp, ILINK32 leaves some bytes uninitialised (leaked memory; ASCII fragments appear): the PointerToRelocations/Linenumbers
and counts of each section header (12 bytes each), TimeDateStamp + ForwarderChain of each import descriptor (8 bytes each), and the pad
byte after odd-length import and DLL names. On the two-file test exe that is 130 bytes (0.22%). They depend on what the linker read, so two links
of different-but-equivalent inputs differ there (a control relink of the *original* objects differs only there). `delink.PE.uninitialised_fields()`
lists them; a relink is "identical" when it matches outside that set (`DELINK.md` stage 2).

Additional uninitialised bytes found in the retail relink (2026-11-17, `DELINK.md` stage 3): resource-directory TimeDateStamp (4 bytes in each of the 39 directories),
thunk padding (2 bytes after a 6-byte thunk followed by padding, and the byte after the last thunk), the 8 bytes between the startup tables and `c0ntw`'s data, and bytes a library
module's `LEDATA` does not define (alignment gaps). Total for the whole exe: 540 bytes (0.016%), everything else matches except the order of `.reloc` entries.

## Original non-Tribes source: RemapArt (2026-11-20)
The first test of the calibrated flags on Dynamix source that is not a Tribes file: `data/inbox_picks/dynamix_source/remapArt.cpp`
(`$Workfile: ESRemap.cpp`, "Starsiege Artwork Remapper") compiled with `calibrate.BASE` against the Tribes headers without an error;
its 9 functions searched in the three RemapArt.exe versions we hold (`find_in_retail.py OBJ --exe EXE`). In the retail-CD /
Action Pack exe (sha256 6f84bc41...) **8 of 9 are byte-equal (100%)**: yield, cleanup, findBitmapsForPalette, findPalettes,
initWindow, WndProc, initClass, WinMain. The ninth, processBitmaps (1,500 B, same size), differs in register and spill choice
only in places (funcdiff -S 86.9%: retail keeps the 8-bit bitmap pointer in edi, ours in a stack slot), the C25 kind; 15 flag
variants (`scripts/probes/remap_flags.py`) do not fix it and most make the other eight worse, so the base flags are confirmed and
the open register cases are not a flag. Either the archived source is a later revision of that one function or the compiler state
differed. The beta1 and Oct-Dec 1998 builds of RemapArt match 1-2 functions only: the source changed after them.

## Dynamix tool binaries (reference builds, 2026-11-18)
`VT.EXE`, `mpMerger.exe`, `TexTable.exe`, `zedLight.exe` were compiled with the Tribes makefile's debug configuration:
release CPPFLAGS + `dbCPPFLAGS` (`-v -vi- -pc -DDEBUG -x -Od -k`) + `-r-`. blkstrm: 17 of 21 functions byte-identical in VT.EXE
(fixups wildcarded). `scripts/tool_compare.py --compile SRC` uses this set. Reference only; retail 1.000 is the target. PROGRESS_LOG C1b.

## Is the compiler right for the hard cases? (thirteenth session, 2026-11-19, owner's question)
- Version: retail 1.000 carries the runtime banner `Borland C++ - Copyright 1996 Borland Intl.` (BORLAND_QUIRKS T1), the
  linker version 2.25 matches, and 4,025 functions compile byte-identical with bcc32 5.2 (BC++ 5.02). Some 1998/Jan 1999
  pre-release builds carry a `Copyright 1998` runtime (a later Borland release); retail does not.
- Per-file flags: `scripts/probes/flag_probe.py` compiled PlayerManager.cpp (processEvent, missionStart, updateScores) and
  simVolumetric.cpp (write, inspectRead) with 16 optimizer variants (`-O-e -O-c -O-v -O-l -O-m -O-p -O-g -O-i -Ot -Os -r- -rd
  -Ox -O1 -O-b -Oi`). None came closer than the project flags; `-O-e` (global register allocation off) changed nothing at all.
  So the open register/stack cases (quirks C10, C25, the BitSet16 gap) are source forms or compiler state, not flags.
- What could still help: another BC++ 5.0x build (5.01, or a patched 5.02 bcc32) to test the same cases; Borland's own
  optimizer notes. No better public tool is known to us for this; the open cases are a small share of the remaining bytes.
- **Other Borland releases, where they are (found 2026-11-22 through the owner's link `sites.google.com/site/es2reveng`; nothing
  downloaded or run):** `github.com/earthsiege2/borland-cpp-ide` holds the installation directories of BC++ 4.0, 4.5, 4.52, 5.0
  (commit 68856aab, the author's own CD), 5.02, C++Builder 5 and 6, one commit each; the Internet Archive has BC++ 5.0
  (`bcd50r1`), C++Builder 1.0 (`borland-c-builder-professional-v-1.0-1997-cbp-10`) and C++Builder 3 (`Borland_C_Builder_Pro_V3`);
  the site calls 5.01 "probably lost to history". **Our compiler is the stock 5.02 release:** `BCC32.EXE`, `CPP32.EXE`, `ILINK32.EXE`,
  `TLINK32.EXE`, `CW32*.LIB`, `C0W32.OBJ`, `C0X32.OBJ`, `IMPORT32.LIB` and `CW3230*.DLL` have the same git hashes as that repository's
  5.02 commit (e4e43fae, from WinWorld). Banner by release: BORLAND_QUIRKS T1. C++Builder 3 would be the compiler of the
  1998-banner pre-releases and tools (`dBshow.exe`, `VT.EXE`); running a downloaded compiler needs the owner's word.
- **The second compiler is installed (2026-11-22, owner: "download C++Builder 3 from the Internet Archive"; "You can run whatever
  compilers you keed as needed"):** C++Builder 3, bcc32 5.3, as `C:\CB3` in the same Wine prefix; `C:\BC5` is untouched. Image:
  archive.org `Borland_C_Builder_Pro_V3`, 576,333,824 B, sha1 `8582275eb290b93ace40bf0205f5eb2a0b6c3c50` (equal to the item's
  metadata), kept read-only in `data/toolchain/cbuilder3/`. Use it with `BC5_DIR='C:\CB3'` before any tool that calls
  `tools/bcc32`. Its `BCC32.CFG` is ours and points at the 5.02 headers (its own `stdlib.h` rejects our sources). It writes every
  function into its own virtual segment, which `scripts/vseg_funcs.py` reads. **What it showed:** retail and the 1996-banner
  builds are bcc32 5.2 builds, the five 1998-banner pre-releases and `dBshow.exe` are bcc32 5.3 builds (BORLAND_QUIRKS T1);
  quirk C10 is compiler state (C10); and `scripts/probes/source_check.py FILE` now tests a stuck function's source against the
  five 5.3 pre-releases, a second oracle beside retail. Limit: 5.3 rejects files that instantiate `Persistent::TaggedClass<T>`
  (`persist.h` line 227). Tables: `recon/notes/second_compiler_2026-11-22.txt`.
- **No file of the relink is a 5.3 build (census 2026-11-22, the owner's question; `scripts/probes/compiler_census.py`,
  `tables/compiler_census.csv`):** all 466 swapped `.cpp` files were compiled with 5.3 as well and compared with the objects the
  relink verified. 5.3 compiled 429 (it rejects 37, the `persist.h` template limit). Of their 3,879 functions that are exact in
  retail, 2,997 are the same under both compilers (nothing depends on the compiler there), 533 differ and only the 5.2 form
  stands in retail, 141 differ but the search matches both forms, 208 are not in the 5.3 object under the same name. 169 files
  (638,823 B of code) hold at least one function that only matches as 5.2 output, in every one of the 17 libraries; 260 files
  (254,068 B) hold none that tells the compilers apart. The reverse case, 5.3 output in retail where 5.2 output is not, exists
  once outside the relink: `ToolPlugin::tbarCallback`, which is simply the function without the phantom of quirk C10 (three
  other functions of that file only match as 5.2 output).
- **No earlier 5.0x release can be retail's compiler (2026-11-22, the repository read again on the owner's link):** our whole
  `C:\BC5` tree has the same 10,118 paths and sizes as the repository's 5.02 commit. The 5.02 `README.TXT` says "New 32-bit
  compiler (BCC32.EXE) provided with this release" and lists the incremental linker as new; the 5.0 tree has `TLINK32.EXE` only
  (and a separate optimizing `BCC32I.EXE`), no `ILINK32.EXE`. Retail's link is reproduced with ILINK32 and its banner is 5.02's.
  So 5.0, and by the notes' wording 5.01, are an older compiler and linker: testing the open cases with them would say nothing
  about retail. Only a patched 5.02 could still differ from ours; we know of none. The Borland documents in the tree (`DOC/`,
  `README.TXT`) hold no optimizer notes.
- **How Dynamix called the compiler (Tribes `BORLAND.MAK` line 319) against how we do:** `-H=$(PCH) -Hu` on every compile and
  every out-of-date `.cpp` of a library in ONE process; we start one process per file without `-H`. Tested on the two frame
  blockers 2026-11-22 (`scripts/probes/multi_compile.py`): several files in one process change nothing; the `-H` options without
  a header image change nothing; an image really in use changes one toolPlugin frame (quirk C10) and nothing in simVolumetric.

## Third-party readers (not compilers; each one on the owner's word)
- **cicdec 3.0.1** (Bioruebe, BSD 3-clause; Clickteam Install Creator unpacker, .NET), owner 2026-11-23 for A-008 ("A-008: you have my
  permission"). Source https://github.com/Bioruebe/cicdec/releases/download/3.0.1/cicdec.zip, sha256 5516946909...abe52
  (`551694690919e668625697be88fedac0b1cfefae321f2440ad48bc65920abe52`); cicdec.exe `2cb57d67a0a9...943a`, Bio.cs.dll `432f9b0e72ef...ca6544`,
  ICSharpCode.SharpZipLib.dll `c287e9b07a82...dee3`. Installed in `data/thirdparty/cicdec_3.0.1/`, run under Wine in its own prefix
  `data/thirdparty/wineprefix_cicdec` (never the C:\BC5 prefix) with **wine-mono 8.1.0** (https://dl.winehq.org/wine/wine-mono/8.1.0/
  wine-mono-8.1.0-x86.msi, sha256 `0ed3ec533aef79b2f312155931cf7b1080009ac0c5b4c2bcfeb678ac948e0810`). Run:
  `WINEPREFIX=$PWD/data/thirdparty/wineprefix_cicdec WINEDEBUG=-all wine data/thirdparty/cicdec_3.0.1/bin/cicdec.exe [-si] Z:\path\in.exe Z:\path\outdir`
  (output into a new empty folder under data/inbox_extract/; it is untrusted data). Nightfall v1.1 (602,661,379 B): 1,005 of 1,005, "All OK". Starsiege Complete (A-013, 2026-11-28, 548,891,399 B): 957 of 957, "All OK", about 4 min.
