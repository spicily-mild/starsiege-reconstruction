"""Compiled vs retail disassembly of one function, aligned, printing only the hunks that differ (with context).

usage: .venv/bin/python scripts/funcdiff.py OBJ SYMBOL-SUBSTRING [RETAIL_ADDR [RETAIL_SIZE]] [-C N] [-s|-S] [--slots]
  Without RETAIL_ADDR the function is placed the way tu_report.py does it (runs `tu_report.py <objdir> --file <obj name>`).
  Alignment is on normalised text: fixup bytes zeroed on the compiled side, absolute addresses (>= 0x400000) and branch targets
  replaced, so relocation and layout do not show as differences. Each line: offset, instruction (compiled | retail).
  A switch jump table (the dwords after `jmp [reg*4+table]`) is one line `jumptable N entries`, not disassembled as code.
  -C N     lines of context around each hunk (default 2)
  -s       structural: also ignore which stack slot a local is in (`[ebp - N]`, `[esp + N]`, the frame size), so only
           added, removed or changed instructions show. Use it when the first difference is `add esp, -N`.
  -S       as -s, and ignore which general register is used, ebp included (a renamed register hides nothing else that differs)
  --slots  no diff: the table of stack slots, compiled vs retail, taken from the instructions that are equal under -s.
           One row per compiled slot with the retail slot(s) it pairs with: read the order of the 1999 locals from it
           (Borland gives slots in declaration order; a slot that moves by 4 or 12 marks where a local was added or
           swapped). `!` marks a compiled slot that pairs with more than one retail slot.
  Always (2026-11-26): each fixup to a type descriptor `@$xt$` (dynamic_cast, typeid) is checked against the retail dword:
  `XT-MISMATCH` = a wrong cast target that normalisation would hide (it reads EXACT and fails the relink).
  Gate (2026-11-26, round 1, scripts/probes/xt_sweep.py): every swapped file, 224 functions, 800 descriptor references, 0 false
  alarms (2 references inside a hunk not checked); guiSlider applyValue cast to GWCanvas (the gslider run's first, relink-failing
  guess): XT-MISMATCH at the same 98.5% similarity, 1 of 1. port_file.py and accept_run.py do not run it yet.
  2026-11-30: a negative immediate (>= 0xffff0000: `mov dword ptr [X], 0xffffffff`) is compared as a value on both sides; it was
  normalised to an address on the retail side only. Gate (scripts/probes/funcdiff_norm_gate.py, old vs new on 109 DIFF functions of the
  swapped files, similarity >= 90): 108 identical, 1 changed (simGuiHudRadar HudMtrRadar ctor 75.6 -> 78.0, upward only).
  2026-12-03: padding is stripped only down to the last fixup byte; on the retail side a 00 under a compiled fixup byte is kept; when
  the compiled function ends in a fixup (or a table), retail is read up to 3 bytes past the given size (tu_report's retail size is
  after strip_pad); a trailing table of >= 8 fixup bytes is cut from both sides (it was stripped as zeros before). A function ending
  in an address (`jmp [table]`, high byte 00) was cut short on both sides: _GFXRenderSpanUV 98.9% -> 100%. Gate
  (scripts/probes/funcdiff_pad_gate.py, old vs new, sizes from work/unplaced_gate/before.csv): 2,000 EXACT rows unchanged,
  523 DIFF rows: 499 unchanged, 24 up, 0 down (round 3; rounds 1-2 lowered 19 and 26: retail sizes one byte short,
  retail nop padding kept)."""
import difflib, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
argv = sys.argv[1:]; ctx = 2
structural = 2 if '-S' in argv else 1 if '-s' in argv else 0; slots = '--slots' in argv
argv = [a for a in argv if a not in ('-s', '-S', '--slots')]
if slots: structural = max(structural, 1)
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
raw = bytes(segs[si][off:end])
cb = bytes(0 if i in mask else b for i, b in enumerate(raw))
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
n = len(cb)                                   # strip padding, never a fixup byte (a function ending in `jmp [table]`, 2026-12-03)
while n and cb[n - 1] in (0xCC, 0x90, 0x00) and n - 1 not in mask: n -= 1
cb = cb[:n]; t = n
while t and t - 1 in mask: t -= 1
tbl = n - t if n - t >= 8 else 0                  # a trailing table of addresses (>= 2 dwords, all fixups): compared as fixups, not code
if tbl: cb = cb[:t]
if tbl and rsize > tbl: rsize -= tbl                # the same table at retail's end (its code may be longer or shorter)
if (tbl or len(cb) - 1 in mask) and rsize < len(cb) <= rsize + 3: rsize = len(cb)  # tu_report's size is after strip_pad: an address's final 00 lost
ret = c.retail_bytes(exe, addr, rsize); n = len(ret)  # retail: padding off, but not a 00 where the compiled side has a fixup byte
while n and ret[n - 1] in (0xCC, 0x90, 0x00) and not (ret[n - 1] == 0 and n - 1 in mask and n - 1 < len(cb)): n -= 1
ret = ret[:n]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True

def dis(b, base, fixups=(), rawb=None):
    """-> [(address, mnemonic, operands, has_fixup)]; rawb: the compiled bytes before masking (jump-table entries are fixups)"""
    out, o = [], 0
    while o < len(b):
        got = list(md.disasm(b[o:o + 16], base + o, 1))
        if not got: out.append((base + o, '(bad)', 'db %#x' % b[o], False)); o += 1; continue
        i = got[0]; o += i.size
        fx = [x - (i.address - base) for x in fixups if i.address - base <= x < i.address - base + i.size]
        if fx:                                # which part the fixup covers: the displacement ('disp'), the immediate ('imm'), or both
            kind = set()
            try:
                dend = i.imm_offset if i.imm_offset > i.disp_offset else i.disp_offset + 4   # a disp8 before an imm32 is 1 byte, not 4
                if i.disp_offset and any(i.disp_offset <= x < dend for x in fx): kind.add('disp')
                if i.imm_offset and any(i.imm_offset <= x < i.imm_offset + 4 for x in fx): kind.add('imm')
            except Exception: pass
            fx = kind or True
        out.append((i.address, i.mnemonic, i.op_str, fx or False))
        if i.mnemonic == 'jmp' and re.search(r'\[e..\*4', i.op_str):          # switch: the table follows the jmp
            n, tg = 0, []
            while o + 4 * n + 4 <= len(b):
                k = o + 4 * n
                if rawb is not None:                                          # compiled: every entry is a 4-byte fixup into _TEXT
                    if not all(x in fixups for x in range(k, k + 4)): break
                    tg.append(int.from_bytes(rawb[k:k + 4], 'little') - off)
                else:                                                         # retail: an address inside this function
                    v = int.from_bytes(b[k:k + 4], 'little')
                    if not base <= v < base + len(b): break
                    tg.append(v - base)
                n += 1
            if n:
                order = {v: r for r, v in enumerate(sorted(set(tg)))}          # which cases share a target, in code order
                pat = ''.join(chr(97 + order[v] % 26) for v in tg)
                out.append((base + o, 'jumptable', '%d entries %s' % (n, pat), False)); o += 4 * n
    return out

SLOT = re.compile(r'\[(ebp|esp)(?: ([-+]) (0x[0-9a-f]+|\d+))?\]')
def slot_list(ops):
    """stack slots named in an operand string: locals [ebp - N] and anything esp-relative (not [ebp + N]: arguments)"""
    return [(m.group(1), -int(m.group(3), 0) if m.group(2) == '-' else int(m.group(3) or '0', 0))
            for m in SLOT.finditer(ops) if not (m.group(1) == 'ebp' and m.group(2) != '-')]

def norm(m, ops, fx):
    if m == 'jumptable': return m + ' ' + ops          # ops: entry count and the pattern of shared targets (see dis)
    if m.startswith('j') or m == 'call': return m + ' L'
    if structural:
        ops = SLOT.sub(lambda x: x.group() if x.group(1) == 'ebp' and x.group(2) != '-' else '[SLOT]', ops)
        if m in ('add', 'sub') and ops.startswith('esp,'): ops = 'esp, FRAME'
    if structural > 1:
        ops = re.sub(r'\be(?:[abcd]x|[sd]i|bp)\b', 'R', ops); ops = re.sub(r'\b[abcd][lh]\b', 'r8', ops); ops = re.sub(r'\b(?:[abcd]x|[sd]i)\b', 'r16', ops)
    if fx:                                  # compiled side, instruction holds a fixup: its constant is an address (zeroed here)
        if isinstance(fx, set) and fx == {'disp'}:   # only the memory operand's displacement is an address: an immediate stays
            def _d(b_):                               # a zeroed displacement is not printed ("[ebx]"): add the placeholder
                t_ = re.sub(r'(?<!\*)\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', b_.group())   # not a scale (ecx*2)
                return t_ if 'A' in t_ else t_[:-1] + ' + A]'
            return m + ' ' + re.sub(r'\[[^\]]*\]', _d, ops)
        if isinstance(fx, set) and fx == {'imm'}:    # only the immediate is an address: a displacement in brackets stays
            parts = re.split(r'(\[[^\]]*\])', ops)
            return m + ' ' + ''.join(p_ if p_.startswith('[') else re.sub(r'\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', p_) for p_ in parts)
        return m + ' ' + re.sub(r'\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', ops)
    return m + ' ' + re.sub(r'0x[0-9a-f]{6,}', lambda x: 'A' if 0x400000 <= int(x.group(), 16) < 0xffff0000 else x.group(), ops)   # >= 0xffff0000 is a negative immediate (-1, -4096), compared as a value (2026-11-30)

A, B = dis(cb, 0, mask, raw), dis(ret, addr)
na, nb = [norm(*t[1:4]) for t in A], [norm(*t[1:4]) for t in B]
sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
print('%s  compiled %d B (%d insns) | retail %x, %d B (%d insns)  similarity %.1f%%' % (nm, len(cb), len(A), addr, len(ret), len(B), 100 * sm.ratio()))

def xt_check():
    """Type-descriptor targets (WORK_PACKAGES 4a multiplier, 2026-11-23 item; written 2026-11-26): the normalisation above hides
    which class a dynamic_cast or typeid pushes, so a wrong cast target reads EXACT and fails only the relink. For every fixup of
    this function to an `@$xt$` descriptor, the class's RTTI tpid must be the dword retail holds at the paired instruction."""
    try:
        import obj_externs, xt_pins
    except Exception as e: return ['xt check: not run (%s)' % e]
    if sum(1 for v in names.values() if v == '_TEXT') != 1: return ['xt check: not run (more than one _TEXT segment)']
    sites = [(o - off, n, add) for sg, o, rel, kind, n, add in obj_externs.fixups(obj)
             if sg == '_TEXT' and off <= o < end and n.startswith('@$xt$')]
    if not sites: return []
    pair = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            for k in range(i2 - i1): pair[i1 + k] = j1 + k
    starts = [t[0] for t in A]
    out, bad = [], 0
    for s_, n, add in sites:
        i = max(k for k, a0 in enumerate(starts) if a0 <= s_)
        cls = xt_pins.demangle(n); want = xt_pins.tp.get(cls) if cls else None
        if i not in pair: out.append('xt   %-40s at +%#x: instruction not paired with retail (in a hunk)' % (cls or n, s_)); continue
        rofs = B[pair[i]][0] - addr + (s_ - A[i][0])
        got = int.from_bytes(ret[rofs:rofs + 4], 'little') - add
        if want is None:
            out.append('xt   %-40s at +%#x: UNMAPPED name, retail pushes %#x' % (n, s_, got)); continue
        if got != want:
            bad += 1
            rc = [k for k, v in xt_pins.tp.items() if v == got]
            out.append('XT-MISMATCH %s at +%#x: compiled %s (tpid %#x), retail %#x = %s' % (n, s_, cls, want, got, rc[0] if rc else '?'))
    out.append('xt check: %d type-descriptor reference(s), %d differ' % (len(sites), bad))
    return out
_xt = xt_check()
for l_ in _xt: print(l_)
if slots:
    import collections
    pair = collections.OrderedDict()
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'equal': continue
        for k in range(i2 - i1):
            for sa, sb in zip(slot_list(A[i1 + k][2]), slot_list(B[j1 + k][2])):
                pair.setdefault(sa, collections.Counter())[sb] += 1
                pair[sa].setdefault('at', A[i1 + k][0])
    sh = lambda s: '%s%+#x' % s
    print('compiled slot    retail slot(s) x uses                       delta  first use (compiled offset)')
    for sa in sorted(pair, key=lambda s: (s[0], -s[1])):
        rs = [(sb, n) for sb, n in pair[sa].most_common() if sb != 'at']
        print('%s %-13s  %-42s %6s  %#x' % ('!' if len(rs) > 1 else ' ', sh(sa), ', '.join('%s x%d' % (sh(sb), n) for sb, n in rs)[:42],
                                             '%+d' % (rs[0][0][1] - sa[1]) if rs[0][0][0] == sa[0] else '', pair[sa]['at']))
    sys.exit(0)
groups = list(sm.get_grouped_opcodes(ctx))
if not groups: print('identical after normalisation'); sys.exit(0)
def fmt(t):
    if not t: return ' ' * 45
    return '%5x  %-38s' % (t[0], (t[1] + ' ' + t[2])[:38])
for g in groups:
    print('@@')
    for tag, i1, i2, j1, j2 in g:
        mark = ' ' if tag == 'equal' else '!' if tag == 'replace' else '-' if tag == 'delete' else '+'
        for k in range(max(i2 - i1, j2 - j1)):
            a = A[i1 + k] if i1 + k < i2 else None; b = B[j1 + k] if j1 + k < j2 else None
            print('%s %s | %s' % (mark, fmt(a), fmt(b).rstrip()))
