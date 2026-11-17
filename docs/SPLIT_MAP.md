# Split map (plan §2), stage A — 2026-11-16

`tables/split_map.csv` (tu, section, start, end, kind, confidence, note) and `tables/link_order.txt` map the retail
1.000 `.text` (0x401000-0x6b3800, 2,828,288 bytes) to object files. Regenerate:

    python3 -I scripts/scan_lib.py data/builds/Starsiege_1000_retail.exe work/rtl_scan.csv \
        ~/.wine-bc5/drive_c/BC5/LIB/{C0W32.OBJ,CW32MT.LIB,CW32.LIB,CW32MTI.LIB}     # -> tables/rtl_scan_retail.csv copy
    sh scripts/run_retail_passes.sh                                                  # work/out1000 (naming passes on retail)
    python3 -I scripts/split_text.py work/out1000 work/rtl_scan.csv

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

## Next (stage B)
1. **Starsiege-only TUs** (plan 2.4): cut the gaps at class groupings (a class's ctor, vtable methods and helpers sit
   together), string clusters, and `class_first_build.csv`; label with guessed names (labels only).
2. **Engine gaps** (50-65 KB each): files without any anchor; use `ordered-fit` candidate counts to place boundaries.
3. **Data sections** (plan 2.5): `.data` / `.rdata` by TU using the `.reloc` table; vtables follow their TU.
4. Unlabelled `?tail` (156 B) and the unmatched RTL modules inside the RTL block.
