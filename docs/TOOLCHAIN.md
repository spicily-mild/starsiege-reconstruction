# Toolchain calibration

## Result (2026-11-16, `scripts/calibrate.py`)
Compiler: **Borland C++ 5.02** (bcc32 5.2, TLINK32 2.0.68) under Wine, via `tools/bcc32`.
Flags: the Tribes makefile set (`darkstar/makes/BORLAND.MAK` CPPFLAGS, without `-v`):

    -5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32

Method: 172 Tribes functions (12 TUs that compile; 1.004 addresses from `verified_matches.csv`,
paired to retail 1.000 through `crossbuild_1004_1000.csv`, same-size pairs only), compiled per flag
set, diffed against retail with OMF fixup locations masked. EXACT = same length and all unmasked bytes.

| flag set | exact / 172 | mean % |
|---|---|---|
| base (above) | 94 | 74.6 |
| `-a1` | 88 | 74.6 |
| `-O-i` | 72 | 68.7 |
| `-x` (exceptions on) | 63 | 58.1 |
| base + `-v` | 43 | 56.7 |
| `-4` / `-6` | 37 | 54.5 |
| `-O1` | 35 | 57.6 |
| `-Od` | 21 | 39.3 |
| `-k` | 15 | 23.7 |
| no `-pr` | 0 | 11.6 |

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
