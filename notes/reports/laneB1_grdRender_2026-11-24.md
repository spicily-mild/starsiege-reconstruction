# Lane B1 report: grdRender (matcher agent, 2026-11-24; lead re-checked with port_file.py: 41/41 EXACT/CALLS, WHOLE _TEXT 5e4034 _DATA 6fd96c)
Swap line proposed: recon/terrain/code/grdRender.cpp 5e4034 6fd96c   (relink after lane A is done)
Changes against Tribes (retail 1.000 evidence, rows for differences_1999.csv):
- GridBlock has no cover bitmap: getCoverBitmap/buildCoverBitmap use removed from scanBlock; finishSquareAsTempOGL absent (its call already commented out in drawSquareOGL).
- render: no `g_downloadCount = 0` write.
- drawSquareOGL: no `drawPass == true` early return in the missing-handle branch.
- buildTexture calls an older gridCreateMipMap (0x5e3df0, 580 B, grdMipMake file): extern (mipLevel, Box2I&, Point2I&, materialMap, materialList, bitmap, defTex), returns nothing used. Parameter names _defTex, _bitmap: guesses.
Names from the June 1999 MSVC build: buildTexture locals block, pos, mapArea, detail, mapSize, mipLevel, bitmapShift.
Unlisted in the range (covered by WHOLE): 0x5e8c38 TextureCoor table init (data 0x6fde8c); 0x5e8ce4/0x5e8eb0/0x5e8fc8 BitGrid.h out-of-line inlines (BitSquare set, testPwr2Sqr, do_set_box8); 0x5e90c8.. template helper triples.
To do for the lead: check grdMipMake's owner agrees with the 0x5e3df0 extern; run name_conflicts.py after the relink.
