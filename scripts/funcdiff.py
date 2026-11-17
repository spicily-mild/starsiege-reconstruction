"""Compiled vs retail disassembly of one function, aligned, printing only the hunks that differ (with context).

usage: .venv/bin/python scripts/funcdiff.py OBJ SYMBOL-SUBSTRING [RETAIL_ADDR [RETAIL_SIZE]] [-C N]
  Without RETAIL_ADDR the function is placed the way tu_report.py does it (runs `tu_report.py <objdir> --file <obj name>`).
  Alignment is on normalised text: fixup bytes zeroed on the compiled side, absolute addresses (>= 0x400000) and branch targets
  replaced, so relocation and layout do not show as differences. Each line: offset, instruction (compiled | retail).
  -C N: lines of context around each hunk (default 2)."""
import difflib, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
argv = sys.argv[1:]; ctx = 2
if '-C' in argv: k = argv.index('-C'); ctx = int(argv[k + 1]); del argv[k:k + 2]
if len(argv) < 2: sys.exit(__doc__)
obj, sym = argv[0], argv[1]
pubs, segs, fix, names = c.parse_omf(obj)
cand = []
for si, sn in names.items():
    if sn != '_TEXT': continue
    lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
    for k, (off, nm) in enumerate(lst):
        if sym in nm: cand.append((nm, si, off, lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])))
cand = [x for x in cand if x[0] == sym] or cand                     # an exact name wins over substrings
if len(cand) != 1: sys.exit('symbol %r: %s' % (sym, [x[0] for x in cand][:20] or 'not found'))
nm, si, off, end = cand[0]
mask = {x - off for x in fix[si] if off <= x < end}
cb = bytes(0 if i in mask else b for i, b in enumerate(segs[si][off:end]))
if len(argv) > 2:
    addr = int(argv[2], 16); rsize = int(argv[3], 0) if len(argv) > 3 else None
else:
    on = os.path.basename(obj)[:-4]
    out = subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/tu_report.py', os.path.dirname(os.path.abspath(obj)), '--file', on],
                         capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    row = [l.split() for l in out[1:] if l.split()[:1] == [nm[:60]]]
    if not row or row[0][1] == '-': sys.exit('%s: not placed by tu_report; pass RETAIL_ADDR' % nm)
    addr, rsize = int(row[0][1], 16), int(row[0][4])
exe = c.load_exe()
if rsize is None: rsize = (c.retail_sizes() or {}).get(addr, len(cb))
ret = c.strip_pad(c.retail_bytes(exe, addr, rsize)); cb = c.strip_pad(cb)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

def dis(b, base, fixups=()):
    out, o = [], 0
    while o < len(b):
        got = list(md.disasm(b[o:], base + o))
        if not got: out.append((base + o, '(bad)', 'db %#x' % b[o], False)); o += 1; continue
        out += [(i.address, i.mnemonic, i.op_str, any(i.address - base <= x < i.address - base + i.size for x in fixups)) for i in got]
        o = got[-1].address + got[-1].size - base
    return out

def norm(m, ops, fx):
    if m.startswith('j') or m == 'call': return m + ' L'
    if fx:                                  # compiled side, instruction holds a fixup: its constant is an address (zeroed here)
        return m + ' ' + re.sub(r'\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', ops)
    return m + ' ' + re.sub(r'0x[0-9a-f]{6,}', lambda x: 'A' if int(x.group(), 16) >= 0x400000 else x.group(), ops)

A, B = dis(cb, 0, mask), dis(ret, addr)
na, nb = [norm(m, o, f) for _, m, o, f in A], [norm(m, o, f) for _, m, o, f in B]
sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
print('%s  compiled %d B (%d insns) | retail %x, %d B (%d insns)  similarity %.1f%%' % (nm, len(cb), len(A), addr, len(ret), len(B), 100 * sm.ratio()))
groups = list(sm.get_grouped_opcodes(ctx))
if not groups: print('identical after normalisation'); sys.exit(0)
fmt = lambda t: '%5x  %-38s' % (t[0], (t[1] + ' ' + t[2])[:38]) if t else ' ' * 45
for g in groups:
    print('@@')
    for tag, i1, i2, j1, j2 in g:
        mark = ' ' if tag == 'equal' else '!' if tag == 'replace' else '-' if tag == 'delete' else '+'
        for k in range(max(i2 - i1, j2 - j1)):
            a = A[i1 + k] if i1 + k < i2 else None; b = B[j1 + k] if j1 + k < j2 else None
            print('%s %s | %s' % (mark, fmt(a), fmt(b).rstrip()))
