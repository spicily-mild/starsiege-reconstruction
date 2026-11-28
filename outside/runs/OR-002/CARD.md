# OR-002: back-port `grdMipMake.cpp` (Tribes terrain) to its Starsiege 1.000 form

**Kind:** Tribes back-port. **Retail range:** 0x5e3df0-0x5e4034 (580 B, one function). **Goal:** `gridCreateMipMap` EXACT in
`tools/check_run.py OR-002`.

## Start from
Your Tribes clone: `tribes/darkstar/Terrain/Code/grdMipMake.cpp`. Copy it to `runs/OR-002/code/grdMipMake.cpp` (the folder must be
named `code`: the compiler is given `code\grdMipMake.cpp`, as Dynamix's makefile did). It compiles as it is.

## The retail function
| address | size | name (guess) | conf. | evidence |
|---|---|---|---|---|
| 0x5e3df0 | 580 | `gridCreateMipMap` | 80 | the only function in the gap of the terrain library between `grdhrlm` and `grdrender` (the makefile order); called by the exact `GridRender::buildTexture`; calls `MipBlt` |

## What is known (the signature is settled; the body is the run)
- **The 1.000 signature, from an exact caller.** Our `GridRender::buildTexture` (in `grdRender.cpp`, already byte-exact in the
  project's relink, including the call at 0x5e8c28) declares and calls the retail form:

      extern void gridCreateMipMap(int _mipLevel, Box2I& _area, Point2I& _matMapSize, GridBlock::Material* _matMap,
                                   TSMaterialList* _matList, GFXBitmap* _bitmap, GFXBitmap* _defTex);
      gridCreateMipMap(mipLevel, mapArea, mapSize, block->materialMap, block->materialList, bitmap, 0);

  With Borland's register convention the first three go in eax, edx, ecx and four are pushed (left to right, so `_defTex` is at
  [ebp+8] and `_bitmap` at [ebp+0xc]); retail ends with `ret 0x10` (four stack arguments). The parameter list and its order are
  KNOWN. Open: the return type (the caller uses no result; `void` there is the caller's guess) and the whole body.
- **The older form writes into the bitmap itself:** inside the function, `bitmap->paletteIndex` (+0x34), the stride (+0x18) and the
  bits pointer (+0x28) of the `GFXBitmap` are read or set, where the Tribes form takes `int stride, BYTE *baseAddr` and returns the
  palette index. The name `_bitmap` (and the last parameter's name) are guesses.
- **Tribes holds a caller of the same older form:** `tribes/program/code/terr.cpp` (line 631 at our commit) passes a bitmap pointer
  and 0 as the last two arguments. Read it next to `grdMipMake.cpp`.
- The Tribes file compiles to 534 B, retail is 576 B (+padding). The only callee by name is `MipBlt`.
- A Dynamix debug build of the engine from June 1999 (later than retail 1.000) has the Tribes signature (eight parameters) and
  these locals: `yd, yo, y, paletteIndex, size, xd, x, xo, mapI, src_inc, pSrcBM, dst_adj, src_adj, dst_width, dst_start,
  src_start, srcWidth` and a static `warned`: the retail form is older, but the local names are evidence of the same body.
- The asserts (`AssertWarn`, `AssertFatal`) compile to nothing in this build (no DEBUG): their text is not in retail.

## What was tried here
Nothing beyond the trial compile and the comparison above.

## Stop rule
Two rounds of variants that do not move the first difference: stop and report what you tried (RETURN.md).

## Commands
    python tools/check_run.py OR-002 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE]
    python tools/check_run.py OR-002 --exe ... --diff gridCreateMipMap -s
    python tools/sources.py gridCreateMipMap
    python tools/sources.py paletteIndex GFXBitmap
