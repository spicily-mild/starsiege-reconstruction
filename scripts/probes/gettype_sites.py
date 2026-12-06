#!/usr/bin/env python3
"""Probe (2026-12-06, 190th): retail sites of `mov rA, rB / add rA, 0x48 / mov rC, [rA]`: SimObject::getType() called on an UNNAMED pointer.

usage (repo root): .venv/bin/python -I scripts/probes/gettype_sites.py [0xOFF=0x48]
Why: Herc 0x49c5b0 and Tank 0x432cd8 went from 93.4% / 88.2% to exact when the draft's named `NavTarget *t` was dropped and the 1999 form
`nav->getTarget()->getType() & 0x200` was written twice: with a named pointer Borland forms the member's address with `lea`, with the
inline's result as `this` it copies the pointer and adds the offset. So the three-instruction pattern marks a function whose source reads
the type word through getType() on the result of another call or inline, without a local.
Prints one line per site (function start from work/out1000/functions.csv, site address, the status of the function in
tables/match_status.csv) and a summary by status. Linear disassembly per function (capstone); a function capstone cannot decode to its
end is counted in the last line. No gate: a probe (the two functions above are its two known positives, both found: see the output)."""
import csv, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, 'scripts')
import calibrate as c, capstone, collections
OFF = int(sys.argv[1], 0) if len(sys.argv) > 1 else 0x48
exe = c.load_exe(); sizes = c.retail_sizes()
st = {int(r['addr'], 16): r['status'] for r in csv.DictReader(open('tables/match_status.csv', encoding='utf-8', errors='replace'))}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
R = ('eax', 'ebx', 'ecx', 'edx', 'esi', 'edi')
hits, bad = [], 0
for a in sorted(sizes):
    b = c.retail_bytes(exe, a, sizes[a]); ins = [(i.address, i.mnemonic, i.op_str, i.size) for i in md.disasm(b, a)]
    if sum(x[3] for x in ins) < len(b) - 16: bad += 1
    for k in range(len(ins) - 2):
        (a0, m0, o0, _), (a1, m1, o1, _), (a2, m2, o2, _) = ins[k:k + 3]
        if m0 == 'mov' and m1 == 'add' and m2 == 'mov' and ', ' in o0:
            d, s = o0.split(', ')
            if d in R and s in R and d != s and o1 == '%s, %#x' % (d, OFF) and o2.endswith(', dword ptr [%s]' % d): hits.append((a, a0, st.get(a, '?')))
for a, s, t in hits: print('%#x  site %#x  %s' % (a, s, t))
fn = {a: t for a, s, t in hits}
print('%d sites in %d functions: %s | functions not decoded to their end: %d of %d' % (len(hits), len(fn), dict(collections.Counter(fn.values())), bad, len(sizes)))
