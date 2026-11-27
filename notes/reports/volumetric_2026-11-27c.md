# volumetric class run, 2026-11-27c (back-port of Tribes simVolumetric.cpp)

## Bounds and evidence
File (reconstruction): 0x65d5a0..0x661025. First function drawSquare 0x65d5a0 (other agent / outside my limits), last code the static
array initialiser 0x660fd0-0x661025 (three `__vector_new` calls: 0x83faec 8x16 B, 0x83fb6c 8x16 B, 0x83fbec 4x8 B = `textCoord[4]`
of Point2F; the first two are drawSquare statics, so that initialiser cannot be written without drawSquare's file). 0x66102c.. is
baseShadowRenderImage data. Work files: recon/common/code/simVolumetric2.cpp (whole file, from the existing Tribes-text copy
simVolumetric.cpp, which was never edited), private header recon/include/simVolumetric_p.h (an unchanged copy of the Tribes
simVolumetric.h; nothing differs yet), parts simVolumetric2_p1..p7.cpp written by recon/program/tools_volumetric/mkparts.py (the
parts keep every line number of the whole file: blank lines for the rest, because AssertFatal uses __LINE__).
Names are the Tribes names; the two Starsiege-only `onSim*Query` and `enterContainer` names come from the existing copy (guesses, 0.5).

## Functions (retail address, verdict)
set_text_coords 65e204 EXACT, buildTopView 65e394 EXACT (p1; `textCoord` is `extern Point2F textCoord[4]` there, retail 0x83fbec,
a `static` would emit the static initialiser into the part).
drawCube 65e618 functional (-S identical; frame lacks retail's dead 0x74 block). render 65f218 EXACT (p2).
BoxRenderDmlImage ctor/dtor 65f5d4/65f690, SimVolumetric ctor/dtor 65f6e4/65f7fc: EXACT in the whole file, not in a part (C30: vtable).
getAlphaBlend 65f7d8 EXACT (p3). get_display_box 65f858 .. bits_to_string 65fc54 EXACT, 11 functions (p4; no data: the unreferenced static vol_type_filter at 0x712b74 is blanked in the part, else the relink drops its 36 B and shifts data: gate failed once for that).
inspectWrite 65fce0 functional. inspectRead 6600a0 DIFF only by the frame block (funcdiff -S: the trailing float constants 1.0/0.0 sit at
a different place because of the frame size? no: code identical; only the end differs) -> counted DIFF.
6603d8..6609a8 (onSimCollisionImageQuery .. updateObject, 11 functions incl. the twins 660584 processEvent and 66091c leaveContainer) EXACT (p5).
packUpdate 6609a8 functional. unpackUpdate 660b58 EXACT (p6). write 660cd0 functional. read 660e50 EXACT (p7).
0x660fd0 static initialiser: NOT written (needs drawSquare's two statics).

## The 0x74 frame block (five functions)
Re-measured: drawCube, inspectWrite, packUpdate and write are identical to retail under funcdiff -S; inspectRead too except the tail.
The dead block sits between the first named local and the inlined `flagsGet()` temp. Round 1 this run: a `char dead[0x70]` local in
the inline flagsGet(): Borland drops an unused array (frame +4 only). Not moved; stop rule. A 1999 inline with a 0x74-byte object it
really constructs would add code, so the content stays unknown.

## Compiler notes
A `static` array of a class with a ctor in a partial file emits the static initialiser at the end of the part; use `extern` for the
file's BSS statics when the initialiser lives in another part (retail 0x660fd0).

## Lab proposals
none

## Files written
recon/include/simVolumetric_p.h, recon/common/code/simVolumetric2.cpp, simVolumetric2_p1..p7.cpp, recon/program/tools_volumetric/mkparts.py.
Twin lines to drop from tools/swaps.txt: `recon/twins/int/code/SimVolumetric_66091c.cpp 66091c` and
`recon/twins/int/code/SimVolumetric_g_660584.cpp 660584` (both functions are inside p5).

```records
class_run:
  file: simVolumetric.cpp (Tribes back-port; parts simVolumetric2_p1..p7)
  retail_range: 0x65d5a0-0x661025
  runs: volumetric 2026-11-27c
  written: 40
  exact_swapped: 30 (7 parts, 5435 B)
  exact_waiting: 5 (ctors/dtors 0x65f5d4, 0x65f690, 0x65f6e4, 0x65f7fc: C30 vtable)
  functional: 4 (frame-block functions, dead 0x74 block)
  diff: 1 (inspectRead tail)
  left: static array initialiser 0x660fd0-0x661025 (needs drawSquare file's statics)
  report: recon/notes/reports/volumetric_2026-11-27c.md
log:
  session: volumetric 2026-11-27c
  text: simVolumetric2 p1..p7 (+11 funcs in p4, 11 in p5) exact; extern textCoord in parts; 0x660fd0 static init needs drawSquare statics
```

Gate: tools/check_state --full with work/volumetric/swaps.txt: ALL CHECKS PASSED (821 swaps, 2nd run). Parts bytes 5444.
