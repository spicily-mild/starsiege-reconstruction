# grdRender.cpp back-port brief (lead, 2026-11-24)
Retail range: .text 0x5e4070-0x5e9380, 49 functions, 21,264 B (blockmap: grdRender_blockmap_2026-11-24.txt). Only 4 are named/anchored
(ctor 0x5e4070, dtor 0x5e43b8, setScreenSize 0x5e4448 -- blockmap says MORE STARTS? 0x5e4460 --, setVisibleDistance 0x5e447c); the other 45
sit in a "?gap" of split_map.csv, so earlier counts (1,044 B) undercounted the file 20x. 0x5e3df0-0x5e4070 (4 small gap functions, 640 B)
precedes it: check whether they are grdRender's or grdHRLM's (grdHRLM.cpp swapped at 0x5e2498). Next file: mipBlit.asm at 0x5e9380 (swapped).
End block 0x5e90c8-0x5e937f: three 48/28/156 triples (template/inline helper output, likely not written).
Recon copy: recon/terrain/code/grdRender.cpp (Tribes copy, untracked). Compile: 3 errors, all GridBlock::getCoverBitmap/buildCoverBitmap
(lines 1065-1066 scanBlock, 1465 finishSquareAsTempOGL): recon/include/grdBlock.h (retail layout) has no cover bitmap. The June 1999 MSVC
build HAS them (getCoverBitmap defined in grdRender.obj, buildCoverBitmap in grdBlock.obj): so they came between Feb and Jun 1999, or the
retail header lacks them by mistake -- decide from retail scanBlock/finishSquareAsTempOGL.
Evidence first: scripts/probes/msvc1999_check.py locals data/tribes_initial_80988cf/darkstar/Terrain/obj/TERRAIN/dMobj/grdRender.obj WORD
(parameters/locals of every GridRender function, June 1999); GridRender has getHaze and isPossiblyLit in June that Tribes lacks.
Callee hints by address: 0x5e4534 (2432 B: GFXShadeHazeChanged, buildTables, setFarDist, setRasterData = render/setContext), 0x5e4eb4
(externCheckCache, getBlock), 0x5e5288 (2976 B), 0x5e7810 (1744 B: RegisterTextureTer/CBTer, HandleSetLightMapTer = drawSquareOGL/
finishSquareAsTempOGL), 0x5e85e4 (drawTriangle = drawPolys), 0x5e8644 (m_asm_cross3/dot3 = faceVisibility), 0x5e8790/0x5e8a08 (fillLightMap,
findHighResNode = buildLightMap*).
