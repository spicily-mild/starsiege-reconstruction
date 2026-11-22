#!/usr/bin/env python3
"""Context test for quirk C10 (phantom stack space before a `char x[] = "..."` local; BORLAND_QUIRKS C10, WORK_PACKAGES 4a).
Compiles a recon file once per variant, each variant with ONE top-level function definition before the last target removed (or,
with --edit FILE, the variants of a try_variants-style block file), and prints for every target function its compiled size, the
port_file verdict and the first prologue difference. Shows which preceding code switches the phantom space on or off.

usage: .venv/bin/python -I scripts/probes/c10_context.py recon/simobjects/code/toolPlugin.cpp tbarCallback FlistToolButtons [--lines A-B ...]
  --lines A-B   instead of whole functions, remove source lines A..B (1-based, inclusive) as one variant; may repeat
The file is edited in place and always restored (try/finally); refuses to run while tools/check_state runs. Uses SS_WORK=work/c10.
GATE (2026-11-22): the unchanged file must print the known state (toolPlugin: tbarCallback 270 B DIFF, FlistToolButtons DIFF),
and the variant with everything before tbarCallback removed must print retail's 240 B (BORLAND_QUIRKS C10: "alone compiles to 0xc")."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
a = sys.argv[1:]
extra = []
while '--lines' in a:
    i = a.index('--lines'); lo, hi = a[i + 1].split('-'); extra.append((int(lo), int(hi))); del a[i:i + 2]
path, targets = os.path.join(ROOT, a[0]), a[1:]
if os.path.exists(ROOT + '/work/.check_state.lock'): sys.exit('check_state is running: try again after it ends')
orig = open(path, encoding='latin1').read(); L = orig.split('\n')
# top-level function definitions: a line at column 0 that is not a comment/preprocessor/brace and whose statement reaches a line "{" ; ends at the next line "}"
funcs = []; i = 0
while i < len(L):
    l = L[i]
    if l and l[0] not in ' \t#/{}*' and '(' in l and not l.rstrip().endswith(';'):
        j = i
        while j < len(L) and L[j].strip() != '{' and not L[j].rstrip().endswith('{') and not L[j].rstrip().endswith(';'): j += 1
        if j < len(L) and not L[j].rstrip().endswith(';'):
            k = j
            while k < len(L) and L[k].rstrip() != '}': k += 1
            name = re.sub(r'\(.*', '', l).split()[-1] if re.sub(r'\(.*', '', l).split() else l[:30]
            funcs.append((i, k, name)); i = k
    i += 1
last = max(i for i, k, n in funcs if any(t in n for t in targets))
env = dict(os.environ, SS_WORK='work/c10'); os.makedirs(ROOT + '/work/c10', exist_ok=True)
def run(label, text):
    open(path, 'w', encoding='latin1').write(text)
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', path, '--all'], cwd=ROOT + '/work', env=env, capture_output=True, text=True, errors='replace')
    out = p.stdout + p.stderr; cells = []
    for t in targets:
        row = next((r for r in out.split('\n') if r.startswith('@') and t in r.split()[0]), None)
        if not row: cells.append('%s: -' % t); continue
        f = row.split(); m = re.search(r'candidate: (.*?)\s*\|', row)
        v = next((x for x in f if x in ('EXACT', 'CALLS', 'DIFF', 'UNPLACED')), '?')
        size = next((x for x in f[2:] if x.isdigit()), '?')
        cells.append('%s: %s B %s %s' % (t, size, v, (m.group(1) if m else '')[:26]))
    err = '' if any(r.startswith('@') for r in out.split('\n')) else '  COMPILE FAILED: ' + (re.findall(r'Error .*', out) or [''])[0][:70]
    print('%-34s %s%s' % (label[:34], ' | '.join(cells), err), flush=True)
try:
    run('unchanged', orig)
    for (i, k, n) in funcs:
        if i >= last: break
        run('-%s (%d-%d)' % (n, i + 1, k + 1), '\n'.join(L[:i] + L[k + 1:]))
    first = min(i for i, k, n in funcs if any(t in n for t in targets))
    before = [f for f in funcs if f[0] < first]
    if before: run('-all before %s' % funcs[[f[0] for f in funcs].index(first)][2], '\n'.join(L[:before[0][0]] + L[first:]))
    for lo, hi in extra: run('-lines %d-%d' % (lo, hi), '\n'.join(L[:lo - 1] + L[hi:]))
finally:
    open(path, 'w', encoding='latin1').write(orig)
