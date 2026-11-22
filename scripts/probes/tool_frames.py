#!/usr/bin/env python3
"""Probe: frame size of every function of a compiled recon object beside the same file's functions in a Dynamix tool binary.

usage (repo root): .venv/bin/python -I scripts/probes/tool_frames.py OBJ EXE START_VA [--log TOOL_COMPARE_LOG] [--skip N] [--diff]
  OBJ       an object made by `tool_compare.py --compile SRC --flags '...' --out DIR` (built with -k: every function starts with
            push ebp / mov ebp,esp)
  EXE       the tool binary (read with objdump, never run)
  START_VA  where the file's first function starts in EXE (one function tool_compare.py found whole gives it: its address minus
            the 4-aligned sizes of the functions before it)
Functions are paired in order: OBJ's publics in _TEXT order, EXE's `push ebp; mov ebp,esp` starts at 4-aligned addresses from
START_VA. A row is trusted only while the sizes agree (column `=size`); after the first row where they do not, pairing may be off.
--skip N leaves out OBJ's first N functions (those the tool compiled without a standard frame, so they are not a start here:
dBshow.exe has getMainWindow at 0x498624 as `push ecx`); --diff prints only the rows that differ and a count.
Prints: name, our size, our frame (the `add esp` of the prologue; `push ecx` counts as 4), the tool's address, size, frame, and
`whole` when --log names a tool_compare.py log that found the function whole.
GATE (2026-11-22): toolPlugin.obj (flags '-pc -DDEBUG -x -k -r-') against dBshow.exe from 0x498658 with --skip 1 must pair init at 0x498658
and the destructor at 0x498bf8, the two addresses tool_compare.py found by bytes. Made for quirk C10 (BORLAND_QUIRKS).
"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
a = sys.argv[1:]
log = None
if '--log' in a:
    i = a.index('--log'); log = a[i + 1]; del a[i:i + 2]
skip = 0
if '--skip' in a:
    i = a.index('--skip'); skip = int(a[i + 1]); del a[i:i + 2]
only_diff = '--diff' in a
a = [x for x in a if x != '--diff']
if len(a) != 3:
    sys.exit(__doc__)
obj, exe, start = a[0], a[1], int(a[2], 16)
whole = set()
if log:
    for l in open(log):
        m = re.match(r'\s*\S+\s+(@\S+)\s+\d+ B (once|several)', l)
        if m: whole.add(m.group(1))

def frame(lines):
    for l in lines[:5]:
        m = re.search(r'add\s+esp,\s*(-?0x[0-9a-f]+)', l)
        if m:
            v = int(m.group(1), 16)
            return '0x%x' % (-v if v < 0 else (1 << 32) - v)
        if re.search(r'push\s+ecx\b', l): return '0x4'
    return '-'

out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, '--head', '6'],
                     capture_output=True, text=True).stdout
ours = []
for l in out.split('\n'):
    m = re.match(r'\s*[0-9a-f]+\s+(\d+) B\s+(@\S+)\s+(.*)$', l)
    if m:
        ours.append([m.group(2), int(m.group(1)), [x.strip() for x in m.group(3).split('|')]])
ours = ours[skip:]
span = sum((s + 3) & ~3 for _, s, _ in ours) + 0x400
d = subprocess.run(['objdump', '-d', '-M', 'intel', '--start-address=0x%x' % start, '--stop-address=0x%x' % (start + span), exe],
                   capture_output=True, text=True).stdout
ins = [(int(m.group(1), 16), m.group(2)) for m in re.finditer(r'^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} )+\s*(.*)$', d, re.M)]
starts = [i for i in range(len(ins) - 1) if ins[i][0] % 4 == 0 and ins[i][1].startswith('push   ebp')
          and ins[i + 1][1].startswith('mov    ebp,esp')]
print('%-52s %6s %7s | %8s %6s %7s  %s' % ('function (our object, in order)', 'size', 'frame', 'tool at', 'size', 'frame', ''))
ok = True; agree = 0
for k, (name, size, lines) in enumerate(ours):
    if k >= len(starts):
        print('%-52s %6d %7s | (no more starts)' % (name[:52], size, frame(lines))); continue
    i = starts[k]
    nxt = ins[starts[k + 1]][0] if k + 1 < len(starts) else ins[-1][0]
    tsize = nxt - ins[i][0]
    same = ((size + 3) & ~3) == tsize
    tf = frame([x[1] for x in ins[i + 2:i + 6]])
    of = frame(lines[2:])
    if ok and not same and tsize > 2 * size:
        ok = False      # the tool has a start this probe does not see: pairing is off from here
    if same and of == tf:
        agree += 1
        if only_diff: continue
    print('%-52s %6d %7s | %8x %6d %7s  %s%s%s' % (name[:52], size, of, ins[i][0], tsize, tf, '=size' if same else 'SIZE DIFFERS',
          ' whole' if name in whole else '', '' if of == tf else '  FRAME DIFFERS' if ok else '  (pairing unsure from here)'))
    if not ok: break
print('%d of %d paired functions agree in size and frame' % (agree, k + 1))
