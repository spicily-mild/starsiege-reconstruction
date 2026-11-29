#!/usr/bin/env python3
"""Write the shared header helper sets (10 helpers, 244 B) as partial files (retail 1.000).

Reads the chains of scripts/helper_sets.py (run it first with --csv work/helper_sets.csv), keeps the full sets (the two orders
`A B C D E D E R0 R1 R2` and `B C A D E D E R0 R1 R2`), skips a set that a non-unstarted tables/match_status.csv row starts inside
(already matched code, or the startup library: the g00 copy 0x401108 sits in the c0w32 row) and one whose address is already in
tools/swaps.txt, and writes recon/program/code/helperSet_<addr>.cpp: the set's text recon/include/helperSet.inl inside a namespace of
its own (workaround W-054), plus its tools/swaps.txt line (only with --apply).

usage (repo root): python3 -I scripts/helper_set_files.py [--apply] [--lone] [--only ADDR[,ADDR...]]   (--lone: the lone A copies)
Score (2026-11-28): the set of 0x5245c4 is SAME-SHAPE in all 10 functions by try_func.py; the gate for the files is
tools/check_state --full (PROGRESS_LOG 2026-11-28).
"""
import csv, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FULL = {'A B C D E D E R0 R1 R2': False, 'B C A D E D E R0 R1 R2': True}
LONE = 'A'   # --lone: helper A alone (24 B), the file heads of 2026-11-28 (switch HELPERSET_A)


def main(argv):
    apply = '--apply' in argv
    lone = '--lone' in argv
    only = set(argv[argv.index('--only') + 1].split(',')) if '--only' in argv else None
    chains = list(csv.DictReader(open(os.path.join(ROOT, 'work/helper_sets.csv'))))
    st = [(int(r['addr'], 16), r) for r in csv.DictReader(open(os.path.join(ROOT, 'tables/match_status.csv')))]
    swaps = open(os.path.join(ROOT, 'tools/swaps.txt')).read()
    out, skipped = [], []
    for c in chains:
        if (c['sequence'] != LONE) if lone else (c['sequence'] not in FULL):
            continue
        s, e = int(c['start'], 16), int(c['end'], 16)
        if only and c['start'] not in only:
            continue
        bad = [r for a, r in st if s <= a < e and r['status'] != 'unstarted']
        if bad or c['match_status'].startswith(('lib', 'matching')) or (' %x' % s) in swaps:
            skipped.append((c['start'], c['match_status'], [r['addr'] + ' ' + r['status'] for r in bad]))
            continue
        out.append((c['start'], hex(e), FULL.get(c['sequence'], 'lone'), c['tu']))
    for a, e, first, tu in out:
        stem = 'helperSet_%s' % a[2:]
        print(stem, a, e, 'lone A' if first == 'lone' else ('axis first' if first else ''), tu)
        if not apply:
            continue
        what = 'helper A alone (1 function, 24 B; it opens the file)' if first == 'lone' else 'the header helper set'
        lines = ['// Reconstruction (retail 1.000), Starsiege-only: %s at retail %s-%s, in a file of' % (what, a, e),
                 '// the unit %s. Written by scripts/helper_set_files.py (2026-11-28): the text is recon/include/helperSet.inl,' % tu.replace('class:', ''),
                 '// the same in each of the 114 copies; the namespace keeps the copies apart (workaround W-054). Names GUESSES 0.1. The file name',
                 '// is a placeholder: the 1999 file is not decided. No _DATA.',
                 '#include <timer.h>', '#include "taggedClassESDestroyEvent_p.h"', '']
        if first == 'lone':
            lines.append('#define HELPERSET_A')
        elif first:
            lines.append('#define HELPERSET_AXIS_FIRST')
        lines += ['namespace hs%s {' % a[2:], '#include "helperSet.inl"', '}', '']
        open(os.path.join(ROOT, 'recon/program/code/%s.cpp' % stem), 'w').write('\n'.join(lines))
        line = 'recon/program/code/%s.cpp %s' % (stem, a[2:])
        if line not in swaps:
            with open(os.path.join(ROOT, 'tools/swaps.txt'), 'a') as f:
                f.write(line + '\n')
    print('-- %d sets to write%s; %d skipped:' % (len(out), '' if apply else ' (dry run: --apply writes)', len(skipped)))
    for k in skipped:
        print('   ', *k)


if __name__ == '__main__':
    main(sys.argv[1:])
