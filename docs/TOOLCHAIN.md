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
