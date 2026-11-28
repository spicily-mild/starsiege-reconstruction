"""Cut recon/common/code/simVolumetric2.cpp into partial files that keep every line number (blank lines for the rest): AssertFatal uses __LINE__.
usage: python3 -I mkparts.py   (run from the repo root)"""
SRC = 'recon/common/code/simVolumetric2.cpp'
PARTS = {  # name: (retail range text, keep line ranges 1-based inclusive)
 'p0': ('0x65d5a0-0x65e204 octpts, drawSquare; data 0x712b34: octpts, vol_type_filter, the literal pool', [(72, 281), (776, 776)]),
 'p1': ('0x65e204-0x65e618 set_text_coords, buildTopView', [(302, 382)]),
 'p2': ('0x65f218-0x65f5d4 render', [(302, 302), (468, 552)]),
 'p3': ('0x65f7d8-0x65f7fc getAlphaBlend', [(626, 635)]),
 'p4': ('0x65f858-0x65fce0 get_display_box .. bits_to_string', [(641, 815)]),
 'p5': ('0x6603d8-0x6609a8 query/event handlers .. updateObject', [(919, 1228)]),
 'p6': ('0x660b58-0x660cd0 unpackUpdate', [(1274, 1333)]),
 'p7': ('0x660e50-0x660fd0 read', [(1371, 1420)]),
 'p8': ('0x660fd0-0x661025 the three static Point2F arrays (their initialiser)', [(84, 85), (302, 302)]),
}
lines = open(SRC).read().split('\n')
for n, (what, keep) in PARTS.items():
    out = []
    for i, l in enumerate(lines, 1):
        k = i <= 71 or any(a <= i <= b for a, b in keep)
        out.append(l if k else '')
        if i == 776 and k and n != 'p0': out[-1] = '// vol_type_filter (static IString, 0x712b74, unreferenced) is left out of the part: nothing references it, the relink would drop its data'
        if n == 'p0' and i in (84, 85): out[-1] = 'extern ' + l + '   // defined in p8 (its static initialiser 0x660fd0 ends the file)'
        if n == 'p8' and i == 302: out[-1] = 'Point2F textCoord[4];   // static in the whole file; not static here: p1, p2 use it (retail BSS 0x83fbec)'
        elif i == 302 and k: out[-1] = 'extern Point2F textCoord[4];   // retail 0x83fbec (BSS of the whole file; its static initialiser is at 0x660fd0, outside the parts)'
    out[0] = ('// Reconstruction (partial file %s of simVolumetric2.cpp, retail 1.000): %s. See simVolumetric2.cpp for the file bounds and the evidence.' % (n, what))
    open('recon/common/code/simVolumetric2_%s.cpp' % n, 'w').write('\n'.join(out))
