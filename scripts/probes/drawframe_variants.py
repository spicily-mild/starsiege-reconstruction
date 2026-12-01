"""Round of spellings for drawFrame 0x4bf000 (guiEnterTextEdit.cpp, 2026-12-01): retail spills the colour to a stack temp for the
last TWO drawPoint2d calls (frame 0x18), the draft for the last one only (frame 0x14). Writes each variant to work/variants/code/ and runs
strict try_func.py. usage: python3 -I scripts/probes/drawframe_variants.py"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = ROOT + '/recon/program/code/guiEnterTextEdit.cpp'
OUT = ROOT + '/work/variants/code'; os.makedirs(OUT, exist_ok=True)
base = open(SRC).read()
V2 = {
 'decl_sep':  [('   Point2I a, b;\n\n   a.set(rect->upperL.x + 2', '   Point2I a;\n   Point2I b;\n\n   a.set(rect->upperL.x + 2')],
 'decl_ba':   [('   Point2I a, b;\n\n   a.set(rect->upperL.x + 2', '   Point2I b, a;\n\n   a.set(rect->upperL.x + 2')],
 'lr_newpt':  [('   a = rect->lowerR;\n', '   Point2I c = rect->lowerR;\n   a = c;\n')],
 'lr_ptr':    [('   a = rect->lowerR;\n', '   const Point2I *lr = &rect->lowerR;\n   a = *lr;\n')],
 'lr_minus':  [('   a = rect->lowerR;\n   a.x--;\n   a.y--;', '   a = rect->lowerR;\n   a -= Point2I(1, 1);')],
 'last_pre':  [('   a.x++;\n   a.y--;\n   sfc->drawPoint2d(&a, color);\n}', '   a.y--;\n   a.x++;\n   sfc->drawPoint2d(&a, color);\n}')],
}
V3 = {
 'lr_ref':    [('   a = rect->lowerR;\n', '   const Point2I &lr = rect->lowerR;\n   a = lr;\n')],
 'lr_ptrxy':  [('   a = rect->lowerR;\n', '   const Point2I *lr = &rect->lowerR;\n   a.x = lr->x;\n   a.y = lr->y;\n')],
 'lr_ptrset': [('   a = rect->lowerR;\n', '   const Point2I *lr = &rect->lowerR;\n   a.set(lr->x, lr->y);\n')],
 'lr_block':  [('   a = rect->lowerR;\n   a.x--;\n   a.y--;', '   {\n   Point2I lr = rect->lowerR;\n   a = lr;\n   }\n   a.x--;\n   a.y--;')],
}
V = {
 'ul_set':   [('   a = rect->upperL;\n   a.x++;\n   a.y++;', '   a.set(rect->upperL.x, rect->upperL.y);\n   a.x++;\n   a.y++;')],
 'lr_set':   [('   a = rect->lowerR;\n   a.x--;\n   a.y--;', '   a.set(rect->lowerR.x, rect->lowerR.y);\n   a.x--;\n   a.y--;')],
 'both_set': [('   a = rect->upperL;\n   a.x++;\n   a.y++;', '   a.set(rect->upperL.x, rect->upperL.y);\n   a.x++;\n   a.y++;'),
              ('   a = rect->lowerR;\n   a.x--;\n   a.y--;', '   a.set(rect->lowerR.x, rect->lowerR.y);\n   a.x--;\n   a.y--;')],
 'ctor_ab':  [('   Point2I a, b;\n\n   a.set(rect->upperL.x + 2, rect->upperL.y);\n   b.set(rect->lowerR.x - 2, rect->upperL.y);',
               '   Point2I a(rect->upperL.x + 2, rect->upperL.y);\n   Point2I b(rect->lowerR.x - 2, rect->upperL.y);')],
 'pre_ops':  [('   a.x++;\n   a.y++;\n   sfc->drawPoint2d(&a, color);\n   a.x++;', '   ++a.x;\n   ++a.y;\n   sfc->drawPoint2d(&a, color);\n   ++a.x;')],
 'ul_plus':  [('   a = rect->upperL;\n   a.x++;\n   a.y++;', '   a = rect->upperL;\n   a += Point2I(1, 1);')],
}
fn = base[base.index('void drawFrame('):]; fn = fn[:fn.index('\n}\n') + 3]
for name, reps in (V3 if '--round3' in sys.argv else V2 if '--round2' in sys.argv else V).items():
    f = fn
    for o, n in reps:
        if o not in f: print('%-10s PATTERN MISSING' % name); break
        f = f.replace(o, n)
    else:
        p = OUT + '/gete_%s.cpp' % name
        open(p, 'w').write(base.replace(fn, f))
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/try_func.py', p, 'drawFrame', '0x4bf000', '520'],
                           capture_output=True, text=True)
        print('%-10s %s' % (name, (r.stdout.splitlines() or ['?'])[0]))
