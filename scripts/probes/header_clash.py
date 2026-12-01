"""header_clash.py: compile each pair of recon headers in one probe TU and print the "Multiple declaration" pairs.

usage (repo root): python3 -I scripts/probes/header_clash.py BASE_HEADER OTHER_HEADER [OTHER_HEADER ...]
  For each OTHER: a TU `#include "BASE"` + `#include "OTHER"` is compiled with the base flags (ssdiff.compile_source,
  recon/include first on the path); prints OK or the error lines (class, header:line of both copies).
  Probe files and objects go to work/ssdiff/clashprobe*/ (regenerated; nothing kept).

Gate (2026-11-30, one round, known truth = the hercplugin2/3 runs' reports): vehicle_p.h + Weapon.h, + turret_p.h fail
(the reports' claim, confirmed: 8 classes, + StaticShape via staticShape_p.h); vehicle_p.h + PlayerManager.h compiles
(the report said it clashes: wrong, the clash is elsewhere). 3 of 3 pairs agree with a hand compile.
"""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import ssdiff, calibrate as c

def main():
    if len(sys.argv) < 3:
        print(__doc__); sys.exit(2)
    base, others = sys.argv[1], sys.argv[2:]
    d = os.path.join(c.ROOT, 'work/ssdiff/clashprobe'); os.makedirs(d, exist_ok=True)
    for h in others:
        src = os.path.join(d, 'p_%s.cpp' % os.path.splitext(os.path.basename(h))[0])
        with open(src, 'w') as f:
            f.write('#include "%s"\n#include "%s"\n' % (base, h))
        obj, log = ssdiff.compile_source(src, c.BASE, 'clashprobe_out')
        errs = [l for l in log.splitlines() if 'Error' in l]
        print('=====', base, '+', h, ':', 'OK' if not errs else '%d error lines' % len(errs))
        for l in errs[:40]:
            print('  ' + l.replace('../../../recon/include\\', ''))
        if len(errs) > 40:
            print('  ... %d more' % (len(errs) - 40))

if __name__ == '__main__':
    main()
