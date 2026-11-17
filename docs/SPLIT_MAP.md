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
*local* calls (callee with <= 15 callers, window 8) cross; neighbours are merged back when >= 3 local calls cross the cut
(window 16). Functions before the first / after the last classified function of a gap stay unknown.

**Validated on the anchored part** (the 155 known files, pretending they are unknown):
| check | result |
|---|---|
| segments that stay inside one source file (pure) | 267 of 275 (97%) |
| true file switches that fall on a segment boundary | 142 of 154 (92%) |
| files split over more than one segment (over-segmentation) | 37 of 155 (24%), mean 1.85 segments per file |
| merge rule `cut16 >= 3`: over-split boundaries recovered / true file switches wrongly merged | 40 of 132 / 2 of 56 |
Single signals alone are weak (AUC on 14 exact boundaries: class change 0.82, call cut 0.65-0.76, string-pool jump
0.50-0.75, shared globals 0.68-0.75), which is why the segmentation uses class + call cut together.

**Result** (`tables/split_map.csv`, still 100% coverage, no overlap): unknown 9.6% (was 76.2%), by evidence tier:
anchored files 21.9%, `class-run` 51.4%, `class-merged` 15.3%, libraries 1.9%. By kind: engine 51.3%, game 37.2%
(class listed in `starsiege_only_classes.csv`), unknown 9.6%, lib 1.9%.

**What this is not:** the `class:X` rows are class groupings, not recovered file boundaries or file names. A real TU can
hold several classes (about 1.85 segments per file in the test) or functions with no class at all, and the cut position
inside an unclassified stretch is an estimate. Expect roughly twice as many ranges (1,740) as real translation units.
Only `anchored` and `lib` rows are evidence-backed file ranges. Use `confidence` to tell them apart.

## Next
1. Merge over-split segments into TUs with more evidence (string-pool order, shared globals, class timeline
   `class_first_build.csv`, `ordered-fit` candidate counts for engine files) and measure each rule on the anchored files.
2. Name TUs (labels only): engine ranges from the Tribes file that defines the class; game ranges from the class.
3. Data sections (plan 2.5): `.data` / `.rdata` by TU using the `.reloc` table; vtables follow their TU.
4. The 9.6% still unknown (functions with no class evidence), `?tail` (156 B) and unmatched RTL modules.
