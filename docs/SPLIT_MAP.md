# Split map (plan §2), stages A and B — 2026-11-16

`tables/split_map.csv` (tu, section, start, end, kind, confidence, note) and `tables/link_order.txt` map the retail
1.000 `.text` (0x401000-0x6b3800, 2,828,288 bytes) to object files. Regenerate:

    python3 -I scripts/scan_lib.py data/builds/Starsiege_1000_retail.exe work/rtl_scan.csv \
        ~/.wine-bc5/drive_c/BC5/LIB/{C0W32.OBJ,CW32MT.LIB,CW32.LIB,CW32MTI.LIB}     # -> tables/rtl_scan_retail.csv copy
    sh scripts/run_retail_passes.sh                                                  # work/out1000 (naming passes on retail)
    python3 -I scripts/split_text.py work/out1000 work/rtl_scan.csv     # stage A: libs + anchored files; gaps = unknown
    python3 -I scripts/split_gaps.py work/out1000                        # stage B: cuts the gaps into class-based ranges

## Libraries (plan 1.4 / 2.2) — identified
`scan_lib.py` takes each OMF module of the BC5.02 `.LIB`s, masks its relocation holes and searches the retail `.text`.
- Startup: **`C0W32.OBJ`** at 0x401000-0x401108 (found).
- Runtime: **`CW32MT.LIB`** (static, multithreaded — what `BORLAND.MAK` links): 925 modules, 186 found (166 unique hits,
  51 KB) in one block **0x6a6684-0x6b301c**. The single-threaded `CW32.LIB` finds 134, so retail uses the MT library.
  Modules inside the block that were not matched (short, non-unique or data-only) are still RTL.
- **Win32 import thunks** (`jmp [mem]`, 310 of them) at 0x6b301c-0x6b3764 = `IMPORT32.LIB` objects.
- 0x6b3764-0x6b3800 (156 B) is unlabelled tail.
Still to do for the RTL: confirm the exact library build (BC5.02 is consistent: 186 byte-exact module matches), and the
RTL's data in `.data`/`.rdata`.

## Engine/game TUs by source-file order
Anchors = retail-native name matches (`verify_matches`, conf >= 50) and string/ordered-fit proposals that name a single
source file (headers excluded). The linker keeps an object's code contiguous, so anchors are reduced to the longest
subsequence that keeps files in one order; 13 anchors were dropped as noise (same file name in two directories, e.g.
`Tools/FontEdit/Code/Unused/gwbase.cpp`, `Dgfx/obs/code/gRSfc.cpp`). Result: 155 anchored files in 301 ranges.

## Result (exit test is not yet met)
| kind | bytes | share |
|---|---|---|
| unknown (gaps) | 2,155,920 | 76.2% |
| engine (`darkstar/`) | 591,756 | 20.9% |
| lib | 53,736 | 1.9% |
| game (`program/`) | 26,876 | 1.0% |
Coverage is 100% with no overlap (asserted). The exit test also needs every range labelled; 76% is not.

Largest gaps (75% of the unknown bytes): 0x401e4c-0x4aedd0 (708 KB, between `main.cpp` and `FearPlugin.cpp`:
the Starsiege-only game code: Herc, Vehicle, AI, ...), 0x4e18b0-0x52b71c (303 KB), 0x52c41c-0x54b440 (127 KB),
0x4c4624-0x4e16a0 (119 KB), 0x4afbb0-0x4bf9a8 (65 KB), 0x616b94-0x626734, 0x5fa3ac-0x6065d0 (engine gaps ~50-64 KB).
10,154 functions sit in unknown ranges; 34% of them carry a class (carried name or retail vtable).

## Stage B: gaps cut into class-based ranges (`scripts/split_gaps.py`)
Evidence available inside a gap is only what the binary gives: a function's class (carried 1.004 name, or its own slot
in a retail-RTTI vtable) and the call graph. Method: runs of one class; at a class change the cut goes where the fewest
*local* calls (callee with <= 15 callers, window 8) cross; neighbouring runs are merged back when >= 3 local calls cross
the cut (window 16) **or** the two class names share a prefix of >= 5 characters. Functions before the first / after the
last classified function of a gap stay unknown.

**Validated on the anchored part** (`python3 -I scripts/split_gaps.py work/out1000 --eval`: the 155 known files are
treated as unknown and scored against their real file ranges; only `anchored` rows are used as truth):
| check | result |
|---|---|
| segments that stay inside one source file (pure) | 177 of 188 (94%) |
| true file switches that fall on a segment boundary | 133 of 154 (86%) |
| files split over more than one segment | 20 of 155 (13%), mean 1.35 segments per file |
Merge-rule selection (class-run boundaries with anchored functions on both sides: 155 inside one file, 53 true file
switches; the rule was picked on these, so the figures are optimistic):
| rule | over-split boundaries recovered | true switches wrongly merged |
|---|---|---|
| `cut16 >= 3` | 57 / 155 | 2 / 53 |
| class-name prefix >= 5 | 57 / 155 | 3 / 53 |
| **`cut16 >= 3` or prefix >= 5 (used)** | **101 / 155** | **4 / 53** |
| + shared globals >= 0.2 | 112 / 155 | 8 / 53 |
| + related classes and a call | 113 / 155 | 7 / 53 |
| inheritance relation alone | 44 / 155 | 12 / 53 |
| same first build alone | (merges most true switches: not usable) | |
| string-pool gap 0..256 alone | 36 / 132 (earlier class definition) | 14 / 56 |
Before merging the segmentation was 97% pure and caught 92% of file switches, but split 24% of the files (1.85
segments per file); merging trades a little purity for far fewer split files. Single signals alone are weak (AUC on 14
exact boundaries: class change 0.82, call cut 0.65-0.76, string-pool jump 0.50-0.75, shared globals 0.68-0.75).

**Result** (`tables/split_map.csv`, 1,675 ranges, still 100% coverage, no overlap): unknown 9.6% (was 76.2%), by
evidence tier: anchored files 21.9%, `class-run` 38.8%, `class-merged` 27.9%, libraries 1.9%. By kind: engine 45.6%,
game 42.9% (class listed in `starsiege_only_classes.csv`), unknown 9.6%, lib 1.9%.

**What this is not:** the `class:X` rows are class groupings, not recovered file boundaries or file names. A real TU can
hold several classes or functions with no class at all, and the cut position inside an unclassified stretch is an
estimate. Only `anchored` and `lib` rows are evidence-backed file ranges. Use `confidence` to tell them apart.
(A first version took the namespace as the class, e.g. `SimGui` for `SimGui::Foo::bar`; fixed.)

## Data sections, stage A (`scripts/split_data.py` -> `tables/split_map_data.csv`)
Layout model (checked on objects compiled here): inside a module's `_DATA` the initialised variables come first and the
string-literal pool after them; the linker places modules' `_DATA` in link order. So a string referenced by exactly one
code range belongs to that range's object (65 strings are referenced from several ranges and ignored: the linker merged
duplicates). Each object's *core* runs from its first owned global/string to the end of its last owned string; between two
cores is an uncertain *zone*. Only the initialised part of `.data` (0x6b4000-0x71d400, raw size 0x69400) is split; the rest
of the section's virtual size is BSS (uninitialised, not in the file).
- **Evidence for the model:** among the anchored files, once the 12 strings shared between them are removed, their string
  ranges are almost perfectly monotone (2 of 105 consecutive files go backwards; 123 of 5,565 file pairs, 2%, overlap; with the
  shared strings left in, 1,917 of 6,105 pairs overlapped). For the 8
  compiled files the retail core size is within 30% of the compiled object's own `_DATA` in 7 cases (`consoleInternal`
  407 vs 408 bytes, `WinTools` 603 vs 608, `eval` 107 vs 112, `tagDictionary` 204 vs 220; `resManager` 48 vs 104).
- **Result:** 416 cores cover 61.2% of the initialised `.data`, zones 36.3%, unowned 2.5%. Of the 126 anchored files that
  own strings, 111 give a clean core (12 out of order, 3 interleaved); of the 542 class-based ranges only 305 do (205
  interleave with the previous pool), which fits those ranges being over-split or mixed.
- **Negative result (code merging):** string-pool adjacency does not tell two neighbouring class runs of one file from
  two files: neighbouring files also have no foreign strings between them. Best variant (gap <= 128 bytes and no foreign
  string between): recovers 38 of 155 over-split boundaries but wrongly merges 10 of 53 true switches, worse than the
  call cut. It is used for the data split only.
- **Not done:** BSS split, `.rdata`/`.tls`, vtables as owned data (their TU is known from the class), the RTL's data
  (scan the `_DATA` segments of the CW32MT modules like the code), uncertain zones.

## Exact assembly modules (`scripts/calibrate_asm.py`, `scripts/apply_asm_ranges.py`)
Assembling the Tribes `.asm` files with TASM 5.2 (`TOOLCHAIN.md`) finds 26 segments byte-identical to retail: 22 code ranges (34,665 B =
1.25% of `.text`) and 4 data ranges (17,887 B). `apply_asm_ranges.py` carves them into `split_map.csv` / `split_map_data.csv` as rows
named after the `.asm` file with confidence **`exact`**, the strongest tier (file ranges verified by bytes, not inferred), and marks
the retail functions inside as `matching` in `match_status.csv`. Run order: `split_text.py`, `split_gaps.py`, `split_data.py`,
`calibrate_asm.py`, `apply_asm_ranges.py`. Caveat: analyze_binary's function list is coarse around assembly (one "function" of 13,993 B
spans several modules), so the function-level matching bytes (13,992 B) under-count; `ssdiff status` prints the exact-module bytes too.

## Next
1. Still over-split in places (about 54 of 155 in-file boundaries not merged): try string-pool order within a merged
   segment, `ordered-fit` candidate counts for engine files; shared globals and inheritance each cost 3-4 more wrong merges.
2. Name TUs (labels only): engine ranges from the Tribes file that defines the class; game ranges from the class.
3. Finish the data sections (see above), then delink (plan §3): each range back to an object with its relocations.
4. The 9.6% still unknown (functions with no class evidence), `?tail` (156 B) and unmatched RTL modules.
