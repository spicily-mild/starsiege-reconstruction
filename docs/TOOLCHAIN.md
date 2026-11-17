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
  `__fastcall`). A header-level difference, not a flag difference.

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
- Not done: retail vtable-slot naming passes (`name_virtual_overrides.py`), strings/`verify_matches.py` on retail,
  and RTTI-based class sizes in retail vs 1.004 (to detect changed classes).
