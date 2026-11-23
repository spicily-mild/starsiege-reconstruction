#!/usr/bin/env python3
"""One report after an integration relink (tools/check_state --m4 | --full): what failed and which swapped file to look at.
Replaces running swap_shift.py, anchor_shift.py and greps over the logs one by one.

usage: python3 -I scripts/relink_triage.py [--dir work/m4] [--map work/retail_relink/x.map] [-n 8]
Reads <dir>/failures, <dir>/prep.log, <dir>/all.log and the relink map. Prints, in the order to act on:
  1 compile failures and placement-check failures (fix these first: nothing after them is meaningful)
  2 the VERDICT line; an object the linker left out (HANDOFF_MATCHING.md §8 trap 17) with the swaps that border it
  3 code: the first swapped file that is not at its retail address (scripts/swap_shift.py)
  4 anchors: every STEP in the shift of the delinked blocks' anchors (publics anc_<retail address>), per section. A step of +N at an
    anchor means N bytes too many were laid out between the previous anchor and this one (-N: too few); the swapped files whose
    code/data lie in that span are named, since one of them came out the wrong size (its own bytes, or communals it lays out or loses).
  5 a suggested next command."""
import os, re, sys, subprocess, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
RRR = os.environ.get('SS_RELINK', M4R + '/relink' if M4R != 'work/m4' else 'work/retail_relink').rstrip('/')   # as tools/check_state
arg = sys.argv[1:]
def opt(name, default):
    return arg[arg.index(name) + 1] if name in arg else default
D = os.path.join(ROOT, opt('--dir', M4R)); MAP = os.path.join(ROOT, opt('--map', RRR + '/x.map')); N = int(opt('-n', '8'))
def read(p):
    return open(p, errors='replace').read() if os.path.exists(p) else ''
fail, prep, log, mp = read(D + '/failures'), read(D + '/prep.log'), read(D + '/all.log'), read(MAP)
hint = []

print('== 1 compile and placement')
cf = [l for l in fail.splitlines() if l.startswith('COMPILE FAILED')]
for l in cf[:N]: print('  ' + l)
if cf: hint.append('fix the compile failures first (log beside the object in %s)' % os.path.relpath(D, ROOT))
pl = re.search(r'^PREP: .*$', prep, re.M); print('  ' + (pl.group(0) if pl else 'no PREP line (placement check did not run)'))
sf = [l for l in prep.splitlines() if l.startswith('SWAP FAILED')]
for l in sf[:N]: print('  ' + l[:230])
if sf: hint.append('placement check: park or fix the %d swap(s) it names, then relink' % len(sf))

print('== 2 verdict')
vs = re.findall(r'^VERDICT: .*$', log, re.M)
for v in vs: print('  ' + v[:260])
if not vs: print('  no VERDICT in %s/all.log (relink did not run or crashed; last lines:)' % os.path.relpath(D, ROOT)); [print('    ' + l[:200]) for l in log.splitlines()[-4:]]
ok = any(', 0 of them outside .reloc' in v for v in vs)
# ILINK32's own messages (eighth session: both cost a bisection before they had a rule)
lm = re.findall(r'^ +Error: (.*)$', log, re.M)
for l in lm[:4]: print('  ilink32: ' + l[:200])
for g in sorted(set(re.findall(r'Error processing module .*?(\w+\.OBJ)', '\n'.join(lm)))):
    big = []
    try:
        sys.path.insert(0, ROOT + '/scripts'); import omf
        f = ROOT + '/' + RRR + '/' + g.lower()
        big = sorted({'%#x: %d B' % (t, len(b) + 1) for t, b, _ in omf.records(open(f, 'rb').read()) if len(b) + 1 >= 0x8000})
    except Exception as e: big = ['(could not read %s: %r)' % (g, e)]
    print('  %s: records of 32768 B or more: %s' % (g, ', '.join(big) or 'none'))
    hint.append('`Error processing module %s`: ILINK32 fails on a record of 32768 B or more (quirk L8). %s' % (g, 'Split that record type in scripts/delink.py as EXTDEF/PUBDEF are.' if big and 'could not' not in big[0] else 'No long record found: re-link by hand in work/retail_relink (`../../tools/ilink32 @x.rsp`) leaving objects out of x.rsp to see which one it depends on.'))
un = re.findall(r"Unresolved external '([^']+)' referenced from .*?\\(S\d+)\.OBJ", '\n'.join(lm))
if un:
    order = sorted((int(a, 16), n) for n, a in re.findall(r'^SWAP (\S+?)(?:\.obj)?: text \[0x([0-9a-f]+)', log, re.M))
    names = sorted({order[int(sn[1:])][1] if int(sn[1:]) < len(order) else sn for _, sn in un})
    hint.append('unresolved externals from swapped object(s) %s: a virtual defined in another file is reached only through this file\'s vtable, and the vtable is not kept. Give the file its own vtable address as the data address in tools/swaps.txt (traps.md, unreferenced _DATA)' % ', '.join(names))
swaps = [(int(m.group(2), 16), int(m.group(3), 16), m.group(1), int(m.group(4), 16) if m.group(4) else None, int(m.group(5), 16) if m.group(5) else None)
         for m in re.finditer(r'^SWAP (\S+?)(?:\.obj)?: text \[0x([0-9a-f]+), 0x([0-9a-f]+)\) data (?:\[0x([0-9a-f]+), 0x([0-9a-f]+)\)|\w+)', log, re.M)]
blocks = {m.group(1): (int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16))
          for m in re.finditer(r'^(\w+\.obj): text 0x([0-9a-f]+)-0x([0-9a-f]+) data 0x([0-9a-f]+)-0x([0-9a-f]+)', log, re.M)}
for v in vs:
    if 'DROPPED' in v:
        for g in re.findall(r'\b(\w+\.obj)\b', v):
            if g in blocks:
                t0, t1 = blocks[g][:2]; near = [s[2] for s in swaps if s[1] == t0 or s[0] == t1]
                print('  %s = delinked code %#x-%#x (%d B) that nothing references; swaps that border it: %s' % (g, t0, t1, t1 - t0, ', '.join(near) or '?'))
                hint.append('park (comment out in tools/swaps.txt, with the reason) the swap that isolated %s: %s' % (g, ' or '.join(near) or 'see all.log'))
for l in re.findall(r'^  \.\w+ +retail .*differing bytes.*$', log, re.M): print('  ' + l.strip()[:160])
if ok and not cf and not sf:
    print('PASS: identical outside .reloc; %d swapped files. Nothing to triage.' % len(swaps)); sys.exit(0)

# Bytes that differ INSIDE swapped files although nothing moved (eighth session: simGuiPersTags, 3 bytes = the class size in three type
# descriptors, i.e. a class layout that is not the 1999 one). Listed per file so the cause is read off without a hex compare.
def _pe(path):
    import struct
    d = open(path, 'rb').read(); pe_ = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe_ + 6)[0]
    o = pe_ + 24 + struct.unpack_from('<H', d, pe_ + 20)[0]; ib = struct.unpack_from('<I', d, pe_ + 24 + 28)[0]
    secs = [struct.unpack_from('<IIII', d, o + 40 * i + 8) for i in range(n)]
    def rd(a, k):
        for vs, va, rs, ro in secs:
            if ib + va <= a < ib + va + rs: return d[ro + a - ib - va: ro + a - ib - va + k]
        return b''
    return rd
import glob
exes = [f for f in glob.glob(ROOT + '/' + RRR + '/*.exe') + glob.glob(ROOT + '/' + RRR + '/*.EXE')]
if vs and not ok and exes and swaps:
    ra, rb = _pe(ROOT + '/data/builds/Starsiege_1000_retail.exe'), _pe(exes[0]); shown = 0
    for t0, t1, nm, d0, d1 in sorted(swaps):
        for lo_, hi_, what in ((t0, t1, 'code'), (d0, d1, 'data')):
            if lo_ is None or hi_ is None or hi_ <= lo_: continue
            a_, b_ = ra(lo_, hi_ - lo_), rb(lo_, hi_ - lo_)
            df = [lo_ + i for i in range(min(len(a_), len(b_))) if a_[i] != b_[i]]
            if df and shown < N:
                shown += 1
                print('  %s: %d byte(s) differ inside its %s, first at %s' % (nm, len(df), what, ', '.join('%#x (retail %s, relink %s)' % (x, ra(x, 4).hex(), rb(x, 4).hex()) for x in df[:3])))
                hint.append('%s is at its address but %d byte(s) inside its %s differ: a constant or a fixup target. A dword that is a class size (in a type descriptor `@$xt$`, before the class name) means a class layout is not the 1999 one: `grep ,CLASS, tables/rtti_classes_retail.csv`, `scripts/sizeof_probe.py`' % (nm, len(df), what))

print('== 3 code: swapped files that moved')
if os.path.exists(MAP):
    r = subprocess.run([sys.executable, '-I', ROOT + '/scripts/swap_shift.py', D + '/all.log', MAP, '-n', '4'], capture_output=True, text=True)
    ss = (r.stdout or r.stderr).strip().splitlines()
else: ss = ['no map (%s): the link produced nothing, see section 2' % os.path.relpath(MAP, ROOT)]
for l in ss[:6]: print('  ' + l[:200])
last = re.match(r'last swap at its retail address: (\S+)', ss[0]) if ss else None

print('== 4 anchors: steps in the shift (new shift, change, retail address, swapped files in the span before it)')
# section starts from the map's own header (2026-11-23: a fixed .bss base 0x71d21c, 376 B below the real 0x71d394, made every
# BSS anchor of every failing relink look shifted by -376 at 0x71d394)
base = {m.group(1): int(m.group(2), 16) for m in re.finditer(r'^ (000[123]):([0-9A-F]{8}) [0-9A-F]+H ', mp, re.M)}
base = {k: base.get(k, v) for k, v in {'0001': 0x401000, '0002': 0x6b4000, '0003': 0x71d394}.items()}; sec = {'0001': 'text', '0002': 'data', '0003': 'bss'}
anc = {}
for m in re.finditer(r'^\s*(000[123]):([0-9A-F]{8})\s+anc_([0-9a-f]+)\s*$', mp, re.M):
    off = int(m.group(2), 16); a = off if off >= 0x400000 else base[m.group(1)] + off
    anc.setdefault(int(m.group(3), 16), (sec[m.group(1)], a))
steps = {}
for s in ('text', 'data', 'bss'):
    prev = 0; pa = None; rows = sorted((r_, a) for r_, (s_, a) in anc.items() if s_ == s)
    for r_, a in rows:
        sh = a - r_
        if sh != prev:
            span = (pa or 0, r_)
            own = [w[2] for w in swaps if (s == 'text' and w[0] < span[1] and w[1] > span[0]) or (s == 'data' and w[3] is not None and w[3] < span[1] and w[4] > span[0])]
            steps.setdefault(s, []).append((r_, sh, sh - prev, span, own)); prev = sh
        pa = r_
    n = len(rows); bad = sum(1 for r_, a in rows if a != r_)
    print('  %-4s %d anchors, %d misplaced, %d steps' % (s, n, bad, len(steps.get(s, []))))
    for r_, sh, d, span, own in steps.get(s, [])[:N]:
        print('    shift %+6d (step %+5d) at %#x; span %#x-%#x: %s' % (sh, d, r_, span[0], span[1], ', '.join(own[:6]) or 'no swapped file (delinked bytes only)'))
if not anc: print('  no anc_ publics in the map (%s)' % os.path.relpath(MAP, ROOT))

if vs and 'same set False' in vs[-1]:                       # 2026-11-19: relocations lost from delinked code (reloc_diff.py)
    print('== 4b relocation entries that differ')
    mm = re.findall(r'^absolute references with no symbol: .*$', log, re.M)
    if mm: print('  ' + mm[-1][:160])
    r = subprocess.run([sys.executable, '-I', ROOT + '/scripts/reloc_diff.py'], capture_output=True, text=True)
    [print('  ' + l) for l in r.stdout.splitlines()[:14]]
    print('  (traps.md: a swapped object must make every BSS address the delinked code refers to a public; xref.py TARGET)')
print('== 5 next')
first = min(((st[0][0], s) for s, st in steps.items()), default=None)
if steps.get('text'):
    r_, sh, d, span, own = steps['text'][0]
    who = (last.group(1) if last else None) or (own[-1] if own else None)
    if who and d > 0: hint.append('code grew by %d B before %#x: `.venv/bin/python -I scripts/find_pins.py %s` (communals it lays out that retail has elsewhere, trap 18)' % (d, r_, who))
    elif who: hint.append('code is %d B short before %#x: `.venv/bin/python -I scripts/port_file.py %s` (a function cut off or UNPLACED, traps 15/17)' % (-d, r_, who))
if steps.get('data'):
    r_, sh, d, span, own = steps['data'][0]
    if own: hint.append('data is %+d B off before %#x; candidates %s: compare the object\'s _DATA and communal data with retail (`scripts/obj_externs.py`, `scripts/find_whole.py work/m4`), or bisect by commenting those lines in tools/swaps.txt' % (d, r_, ', '.join(own[:4])))
    else: hint.append('data is %+d B off before %#x with no swapped file in the span: a communal data item (vtable, type descriptor) moved; `grep -n "%x" %s` and the neighbouring publics name it' % (d, r_, r_ & 0xffffff, os.path.relpath(MAP, ROOT)))
for h in hint or ['no rule matched: bisect by commenting single new lines of tools/swaps.txt (tools/check_state --m4 each time)']: print('  - ' + h)
