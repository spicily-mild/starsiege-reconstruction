# OR-002: back-port `grdMipMake.cpp` (Tribes terrain) to its Starsiege 1.000 form

**Kind:** Tribes back-port. **Retail range:** 0x5e3df0-0x5e4034 (580 B, one function). **Goal:** `gridCreateMipMap` EXACT in
`tools/check_run.py OR-002`.

## Start from
Your Tribes clone: `tribes/darkstar/Terrain/Code/grdMipMake.cpp`. Copy it to `runs/OR-002/code/grdMipMake.cpp` (the folder must be
named `code`: the compiler is given `code\grdMipMake.cpp`, as Dynamix's makefile did). It compiles as it is.

## The retail function
| address | size | name (guess) | conf. | evidence |
|---|---|---|---|---|
| 0x5e3df0 | 580 | `gridCreateMipMap` | 80 | the only function in the gap of the terrain library between `grdhrlm` and `grdrender` (the makefile order); calls `MipBlt` |

## What differs
- The Tribes file compiles to 534 B, retail is 576 B (+padding); about 58% similar.
- **The signature.** Tribes: `DWORD gridCreateMipMap(int _mipLevel, Box2I& _area, Point2I& _matMapSize, GridBlock::Material* _matMap,
  TSMaterialList* _matList, int stride, BYTE *baseAddr, GFXBitmap* _defTex)`: with Borland's register convention the first three
  go in eax, edx, ecx and five are pushed. Retail has **one stack parameter fewer** (four), and reads a struct **through** the
  parameter at [ebp+0xc].
- **The caller** (retail 0x5e8c28, in `GridRender::buildTexture`, a guessed name; its file is a separate job) pushes four stack
  arguments: a member at +0x40 of the block, a member at +0xe8, a register value, and 0 (the last, `_defTex`; it is 0 as in the
  Tribes release branch). Stack arguments of a register-convention function are pushed left to right, so the last one is at
  [ebp+8]. A guess to test first: `int stride, BYTE *baseAddr` were one `GFXBitmap *` in 1999 (the function reads the stride and
  the bits through it). The two members of the block may be the material map and the material list in another order.
- A Dynamix debug build of the engine from June 1999 (later than retail 1.000) already has the Tribes signature (eight parameters)
  and these locals: `yd, yo, y, paletteIndex, size, xd, x, xo, mapI, src_inc, pSrcBM, dst_adj, src_adj, dst_width, dst_start,
  src_start, srcWidth` and a static `warned`. So the 1999 retail form is older than that build; the local names are evidence.
- The asserts (`AssertWarn`, `AssertFatal`) compile to nothing in this build (no DEBUG): their text is not in retail.

## What was tried here
Nothing beyond the trial compile and the comparison above.

## Stop rule
Two rounds of variants that do not move the first difference: stop and report what you tried (RETURN.md).

## Commands
    python tools/check_run.py OR-002 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE]
    python tools/check_run.py OR-002 --exe ... --diff gridCreateMipMap -s
    python tools/sources.py GridBlock Material
