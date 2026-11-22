#!/usr/bin/env python3
r"""Probe: is a stuck function's SOURCE right? Compile the recon file with the second compiler (bcc32 5.3, C++Builder 3) and look
for each function in the pre-release builds that compiler made.

usage (repo root): .venv/bin/python -I scripts/probes/source_check.py RECON_FILE [--fn SUBSTR ...] [--all]
Why: retail 1.000 and the 1996-banner builds were compiled with bcc32 5.2, the Sep 18, Oct 7, Nov 12, Dec 10 1998 and Jan 8 1999
builds with bcc32 5.3 (scripts/probes/compiler_compare.py, docs/TOOLCHAIN.md). A function whose 5.2 output differs from retail
only in registers, spills or frame (quirks C10, C25) but whose 5.3 output is found whole in a 5.3 build has the developers'
source as far as a compiler can show: stop trying spellings, the difference is compiler state. Not found there means the source
differs or the function changed after that build (the last 5.3 build is six weeks before retail).
Prints per function: size under 5.2, `retail` if that form is in retail 1.000, then the 5.3 builds that hold the 5.3 form.
Default: only the file's own functions (publics of _TEXT) whose 5.2 form is NOT in retail (the stuck ones); --all shows every
function, --fn filters by name. The last line is the baseline: how many of the file's functions that are exact in retail have
their 5.3 form in each 5.3 build. A low baseline means the file changed after that build, so `none` says little there.
GATE (2026-11-22): recon/core/code/volstrm.cpp (in the relink) must show its functions as `retail`, and of the functions the
two compilers compile differently the 5.3 form in the 5.3 builds (compiler_compare.py --detail: findMatch, compareItemIDs).
Objects go to work/sc/BC5 and work/sc/CB3; never work/m4.
"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, tool_compare as tc
from vseg_funcs import funcs, found
a = sys.argv[1:]
fns = []
while '--fn' in a:
    i = a.index('--fn'); fns.append(a[i + 1]); del a[i:i + 2]
show_all = '--all' in a
a = [x for x in a if x != '--all']
if len(a) != 1: sys.exit(__doc__)
src = os.path.abspath(a[0])
B = ROOT + '/data/builds/'
retail = tc.first_section(B + 'Starsiege_1000_retail.exe')[0]
b53 = [(n[10:14], tc.first_section(B + n)[0]) for n in ('Starsiege_0183_19980918.exe', 'Starsiege_0198_19981007.exe', 'Starsiege_0230_19981112.exe',
                                                       'Starsiege_0249_19981210.exe', 'Starsiege_0263_19990108.exe')]
objs = {}
for comp, d in (('BC5', 'C:\\BC5'), ('CB3', 'C:\\CB3')):
    os.environ['BC5_DIR'] = d
    objs[comp] = c.compile_at(src, '%s/work/sc/%s' % (ROOT, comp), c.BASE)
    if not objs[comp]:
        sys.exit('%s does not compile %s: see work/sc/%s/%s.log' % (comp, os.path.basename(src), comp, os.path.basename(src).rsplit('.', 1)[0]))
f2, f3 = funcs(objs['BC5']), funcs(objs['CB3'])
own = {n for n, b, m in tc.functions(objs['BC5'])}          # the file's own functions; inline and template instances are left out
rows = stuck = ok = 0
base = [n for n in f2 if n in own and len(f2[n][0]) - len(f2[n][1]) >= 16 and found(f2[n], retail)]
print('%-58s %6s %-7s %s' % ('function (%s)' % os.path.basename(src), '5.2 B', 'retail', '5.3 form found in build (0183 Sep 98 ... 0263 Jan 99)'))
for n in f2:
    if len(f2[n][0]) - len(f2[n][1]) < 16 or (fns and not any(x in n for x in fns)): continue
    if n not in own and not show_all and not fns: continue
    in_retail = found(f2[n], retail)
    if in_retail and not show_all and not fns: continue
    hits = [tag for tag, blob in b53 if n in f3 and found(f3[n], blob)]
    rows += 1
    if not in_retail:
        stuck += 1; ok += bool(hits)
    print('%-58s %6d %-7s %s' % (n[:58], len(f2[n][0]), 'retail' if in_retail else '-', ' '.join(hits) if hits else ('(not in the 5.3 object)' if n not in f3 else 'none')))
print('%d functions shown; %d whose 5.2 form is not in retail, %d of them have their 5.3 form in a 5.3 build' % (rows, stuck, ok))
print('baseline, the file\'s %d functions that ARE exact in retail: 5.3 form found in %s' % (len(base),
      ', '.join('%s %d' % (tag, sum(1 for n in base if n in f3 and found(f3[n], blob))) for tag, blob in b53)))
