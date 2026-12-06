"""Compiled vs retail disassembly of one function, aligned, printing only the hunks that differ (with context).

usage: .venv/bin/python scripts/funcdiff.py OBJ SYMBOL-SUBSTRING [RETAIL_ADDR [RETAIL_SIZE]] [-C N] [-s|-S] [--slots] [--json]
       .venv/bin/python scripts/funcdiff.py --batch FILE [-s|-S]      (lines `OBJ SYMBOL 0xADDR [SIZE]` -> one --json object per line, input order)
  Without RETAIL_ADDR the function is placed the way tu_report.py does it (runs `tu_report.py <objdir> --file <obj name>`).
  Alignment is on normalised text: an address is a constant under a fixup (compiled side) or under a base relocation (retail side,
  the .reloc table); every other constant is a value and is compared. Branch targets replaced, so relocation and layout do not show as differences. Each line: offset, instruction (compiled | retail).
  A switch jump table (the dwords after `jmp [reg*4+table]`) is one line `jumptable N entries`, not disassembled as code.
  -C N     lines of context around each hunk (default 2)
  -s       structural: also ignore which stack slot a local is in (`[ebp - N]`, `[esp + N]`, the frame size), so only
           added, removed or changed instructions show. Use it when the first difference is `add esp, -N`.
  -S       as -s, and ignore which general register is used, ebp included (a renamed register hides nothing else that differs)
  --slots  no diff: the table of stack slots, compiled vs retail, taken from the instructions that are equal under -s.
           One row per compiled slot with the retail slot(s) it pairs with: read the order of the 1999 locals from it
           (Borland gives slots in declaration order; a slot that moves by 4 or 12 marks where a local was added or
           swapped). `!` marks a compiled slot that pairs with more than one retail slot.
  --json   no diff: one JSON object {symbol, addr, compiled_size, retail_size, compiled: [...], retail: [...]}; each row is
           [offset, mnemonic, operands, fixup, n0, n1, n2]: offset from the function start (compiled) or the retail address,
           fixup false/true/["disp"]/["imm"] (the retail side from its relocation entries since 2026-12-06), n0/n1/n2 the normalised text at the strict, -s and -S level.
           Other tools align and class these rows themselves (2026-12-06; gate: output without the flag unchanged, old vs new, on 20 calls: 5 objects x no flag, -s, -S, --slots).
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
  retail nop padding kept).
  2026-12-06 (funcdiff_reloc.py): the retail side no longer GUESSES addresses. The range guess (a hex constant of 6+ digits in
  0x400000..0xffff0000 became "A" on both sides) is gone: two different float bit patterns (0x3f800000, 0x40000000), colour words or masks
  read identical, so try_func.py printed SAME-SHAPE for a draft whose only difference was a constant. Now retail's fixups are its
  base relocation entries inside each instruction (retail_relocs: only the .reloc blocks of the pages the function touches are
  decoded, 73,434 entries would cost 24 ms of a 74 ms run), classed disp/imm/both exactly as the compiled side's OMF fixups are, and a
  constant is an address only under a fixup or relocation. Also fixed by it: `mov dword ptr [global], imm32` (compiled: disp fixup, the
  immediate stays; retail: both turned to A) was a false difference (9 of 2,000 EXACT rows read 94.7-99.8% before). The negative-immediate
  note of 2026-11-30 is moot (no range, no cutoff). --json rows: the fixup field now also carries the retail kind. One left-over:
  a self-relative fixup (rel32) inside an instruction that is not a branch or call (data or padding before code decodes out of
  step, the same on both sides; retail holds the resolved distance, no relocation) is paired by mnemonic in an equal-length replace
  block and counted equal (selfrel_pass; polyBSPClip intersect). --json shows that row as different (no selfrel pass).
  Gate (scripts/probes/funcdiff_reloc_gate.py, old = funcdiff.py, round 2; tables/tu_report.csv, objects work/m4/): 2,000 EXACT rows:
  1,991 unchanged, 9 fixed (false differences gone), 0 regressions (round 1: 1, the rel32 case above); 327 DIFF rows: 322 unchanged,
  5 up, 0 down (all 5: the `mov [global], imm32` false difference); three blind-spot cases (a float constant changed in
  gOGLFn SetFillMode, gsdevice startup, simMagnet ctor): old identical / SAME-SHAPE, new shows the row, 3 of 3; time on 200 calls: old 15.4 s, new 15.7 s (+1.7%; +17% in a run that overlapped another sweep).
  2026-12-06 (funcdiff.py; gate: scripts/probes/funcdiff_next_gate.py, old = funcdiff.py):
   1. `ret N` at the end (c2 NN 00): the padding strip took the 00 and left "(bad) db 0xc2 / db 0xNN" (tbarCallback 0x5a0f18 98.4% at -S, now
      100%). The retail table size is after strip_pad too (244 = 241 + 3 nops there; 241 is the real end: the old code kept the 00 only by
      accident, because the compiled side has a fixup at the same offset). _keep_ret keeps the 00 on both sides when the byte before c2 is a
      pop/leave. A function that ends in `ret N` now has one row fewer on both sides (it was two bad rows against one ret).
   2. "identical after normalisation" is printed only when every paired instruction also has the same BYTES (fixup bytes masked; a branch by
      its length and opcode, a jump table by its entry count; strict level only). Otherwise the line `same instructions, bytes differ (NOT
      identical): compiled N B, retail M B (+d B): 2 jump(s) near here, short in retail at +0x1e +0x2e` (or `short here, near in retail`,
      or `K instruction(s) with other bytes at ...`) and --json gets aligned_identical, byte_diffs, size_delta, notes. try_func.py
      prints the word SAME-INSTRUCTIONS (exit 4) for it. Readers of the verdict words that must learn it: see the report.
   3. SIGPIPE: `| head` ends quietly.  4. A pass that cannot run says so under the header: `selfrel pass: not run (reason)`,
      `fixup kind: N fixup(s) not classified disp/imm`; they are also in --json "notes".
   5. After a ret/jmp a run of zero bytes is padding; the odd last 00 is a `db 0x0` row, not the first byte of `00 66 ba` that ate a call
      (polyBSPClip intersect: now pairs in step, selfrel_pass is no longer needed for it).  6. --batch (calls run 4 at a time).
   Leaves out: the byte check does not compare branch TARGETS (still normalised to L), nor a rel32 call's value; at -s/-S no byte line is
   printed (slots and registers change the bytes by design); --json does not run selfrel_pass; the batch is parallel processes, not one
   process (no start-up saving). Gate figures and the command: the report recon/notes/reports/toolfix_funcdiff_2026-12-06.md.
  Reproduce: .venv/bin/python -I scripts/probes/funcdiff_reloc_gate.py ; --flips ; --blind OBJ:SYM:ADDR:SIZE ..."""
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
import signal
signal.signal(signal.SIGPIPE, signal.SIG_DFL)   # 2026-12-06: `| head` ends the tool quietly (no BrokenPipeError traceback)
if '--batch' in sys.argv:                           # 2026-12-06: --batch FILE [-s|-S]: lines `OBJ SYMBOL 0xADDR [SIZE]`, one --json object per line on stdout, in input order
    from concurrent.futures import ThreadPoolExecutor               # (the calls run 4 at a time; a bad line prints {"error": ..., "line": ...}; the last line on stderr counts them)
    import json as _j
    _f = sys.argv[sys.argv.index('--batch') + 1]; _fl = [a for a in sys.argv if a in ('-s', '-S')]
    _L = [l.split() for l in open(_f) if l.strip() and not l.startswith('#')]
    def _one(w):
        if len(w) < 3: return {'error': 'need OBJ SYMBOL 0xADDR [SIZE]', 'line': ' '.join(w)}
        p_ = subprocess.run([sys.executable] + (['-I'] if sys.flags.isolated else []) + [os.path.abspath(__file__)] + w[:4] + _fl + ['--json'], capture_output=True, text=True, errors='replace')
        try: return _j.loads(p_.stdout)
        except ValueError: return {'error': (p_.stdout + p_.stderr).strip()[:200] or 'no output (exit %d)' % p_.returncode, 'line': ' '.join(w)}
    _bad_n = 0
    with ThreadPoolExecutor(4) as _tp:
        for _r in _tp.map(_one, _L): print(_j.dumps(_r)); _bad_n += 'error' in _r
    print('batch: %d line(s), %d error(s)' % (len(_L), _bad_n), file=sys.stderr); sys.exit(0)
_kind_fail = [0]                                # fixups whose displacement/immediate part capstone could not tell (they are read as both)
_notes = []                                     # lines about what a pass could not do (2026-12-06), printed under the header
argv = sys.argv[1:]; ctx = 2
structural = 2 if '-S' in argv else 1 if '-s' in argv else 0; slots = '--slots' in argv; jsonout = '--json' in argv
argv = [a for a in argv if a not in ('-s', '-S', '--slots', '--json')]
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
_RETPRE = (0x5d, 0xc9, 0x5b, 0x5e, 0x5f, 0x59, 0x5a, 0x58)    # the byte before a `ret N` that ends a function: pop ebp/ebx/esi/edi/ecx/edx/eax, leave
def _keep_ret(b, n, nxt=None):
    """A function ending in `ret N` (c2 NN 00): the padding strip took the final 00 (high byte of N) and left `c2 NN` (2026-12-06; tbarCallback
    0x5a0f18 read 98.4% at -S). n = the stripped length of b; the 00 is b[n] (nxt: the byte that follows b when b ends there, retail)."""
    if n >= 3 and b[n - 2] == 0xc2 and b[n - 3] in _RETPRE and (b[n] if n < len(b) else nxt) == 0: return n + 1
    return n
n = len(cb)                                   # strip padding, never a fixup byte (a function ending in `jmp [table]`, 2026-12-03)
while n and cb[n - 1] in (0xCC, 0x90, 0x00) and n - 1 not in mask: n -= 1
n = _keep_ret(cb, n); cb = cb[:n]; t = n
while t and t - 1 in mask: t -= 1
tbl = n - t if n - t >= 8 else 0                  # a trailing table of addresses (>= 2 dwords, all fixups): compared as fixups, not code
if tbl: cb = cb[:t]
if tbl and rsize > tbl: rsize -= tbl                # the same table at retail's end (its code may be longer or shorter)
if (tbl or len(cb) - 1 in mask) and rsize < len(cb) <= rsize + 3: rsize = len(cb)  # tu_report's size is after strip_pad: an address's final 00 lost
ret = c.retail_bytes(exe, addr, rsize); n = len(ret)  # retail: padding off, but not a 00 where the compiled side has a fixup byte
while n and ret[n - 1] in (0xCC, 0x90, 0x00) and not (ret[n - 1] == 0 and n - 1 in mask and n - 1 < len(cb)): n -= 1
_nx = c.retail_bytes(exe, addr + n, 1)                 # the byte after the stripped retail end (the 00 of `ret N` if the table size was cut after it)
n = _keep_ret(ret, n, _nx[0] if _nx else None)
ret = c.retail_bytes(exe, addr, n) if n > len(ret) else ret[:n]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True

def dis(b, base, fixups=(), rawb=None):
    """-> [(address, mnemonic, operands, has_fixup)]; rawb: the compiled bytes before masking (jump-table entries are fixups)"""
    out, o, padz = [], 0, False
    while o < len(b):
        padz = bool(out) and (out[-1][1] in ('ret', 'jmp') or padz and b[o] == 0 and out[-1][1] == 'add' and out[-1][2] == 'byte ptr [eax], al')
        if b[o] == 0 and padz and (b[o + 1:o + 2] or b'\x01') != b'\x00':   # 2026-12-06: after a ret/jmp a zero run is padding; an
            out.append((base + o, 'db', '0x0', False)); o += 1; continue                                      # odd one left over is not the first byte of `00 66 ba` (polyBSPClip intersect: it ate the next function's start and a call)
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
            except Exception: _kind_fail[0] += 1           # counted, printed under the header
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

def norm(m, ops, fx, lvl=None):
    structural = globals()['structural'] if lvl is None else lvl    # --json asks for all three levels (2026-12-06)
    if m == 'jumptable': return m + ' ' + ops          # ops: entry count and the pattern of shared targets (see dis)
    if m.startswith('j') or m.startswith('loop') or m == 'call': return m + ' L'      # loop*: data decoded as code can give one (2026-12-06)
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
    return m + ' ' + ops                    # no fixup, no relocation: a value, whatever its size (2026-12-06; the range guess is gone)

def retail_relocs(lo, hi):
    """HIGHLOW base relocations in [lo, hi): the addresses in retail code. Only the blocks of the pages touched are decoded (delink.PE
    decodes all 73,434 entries: 24 ms of a 74 ms run); the .reloc location and the image base are read the way delink.PE does."""
    import struct
    d = exe[0]; pe = struct.unpack_from('<I', d, 0x3c)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
    rva, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 5 * 8)
    rp = next(r_ + ib + rva - b_ for b_, sz_, r_ in exe[1] if b_ <= ib + rva < b_ + sz_)    # file offset of the directory
    out, pos, p0, p1 = set(), rp, (lo - ib) & ~0xfff, (hi - ib + 0xfff) & ~0xfff
    while pos < rp + rsz:
        pg, bs = struct.unpack_from('<II', d, pos)
        if bs < 8: break
        if p0 <= pg < p1:
            for k in range((bs - 8) // 2):
                e = struct.unpack_from('<H', d, pos + 8 + 2 * k)[0]
                if e >> 12 == 3 and lo <= ib + pg + (e & 0xfff) < hi: out.add(ib + pg + (e & 0xfff) - lo)
        pos += bs
    return out
rmask = retail_relocs(addr, addr + len(ret))   # retail fixups = base relocation entries (2026-12-06): an address is where a relocation says so
A, B = dis(cb, 0, mask, raw), dis(ret, addr, rmask)
na, nb = [norm(*t[1:4]) for t in A], [norm(*t[1:4]) for t in B]
sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
_selfrel_patched = 0; _selfrel_rows = set()
def selfrel_pass():
    """A self-relative fixup (a rel32 operand) inside an instruction that is not a branch or call: the linear decode is out of step
    there (data or padding before code), the same on both sides, and retail holds the resolved distance, which is no relocation.
    The compiled row is paired with the retail row of the same mnemonic in an equal-length replace block and counted equal."""
    global sm, _selfrel_patched
    try:
        import obj_externs
        if sum(1 for v in names.values() if v == '_TEXT') != 1: _notes.append('selfrel pass: not run (more than one _TEXT segment)'); return
        rel = {o - off for sg, o, r_, kind, n_, add in obj_externs.fixups(obj) if sg == '_TEXT' and off <= o < end and r_}
    except Exception as e: _notes.append('selfrel pass: not run (%s: %s)' % (type(e).__name__, e)); return
    ends = [t[0] for t in A[1:]] + [len(cb)]
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'replace' or i2 - i1 != j2 - j1: continue
        for k in range(i2 - i1):
            i, j = i1 + k, j1 + k
            if A[i][3] and not B[j][3] and A[i][1] == B[j][1] and any(A[i][0] <= x < ends[i] for x in rel) and na[i] != nb[j]:
                nb[j] = na[i]; _selfrel_patched += 1; _selfrel_rows.add(i)
    if _selfrel_patched: sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
if not jsonout: selfrel_pass()               # --json pairs rows by the plain alignment only (no obj_externs import)

def byte_check():
    """Honest 'identical' (2026-12-06): every paired instruction must have the same bytes with fixup bytes (compiled OMF fixups, retail
    .reloc) masked; a branch or call is compared by its length and opcode bytes only (its target is normalised away above), a jump table by
    its entry count. -> (list of causes, summary line or None). Causes: ('jump', compiled offset, compiled len, retail len), ('bytes', off, a, b)."""
    ea = [t[0] for t in A[1:]] + [len(cb)]; eb = [t[0] for t in B[1:]] + [addr + len(ret)]
    _rm = {x + k for x in rmask for k in range(4)}      # a relocation entry covers 4 bytes
    rb = bytes(0 if i in _rm else x for i, x in enumerate(ret)); bad = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'equal': continue
        for k in range(i2 - i1):
            i, j = i1 + k, j1 + k; la, lb = ea[i] - A[i][0], eb[j] - B[j][0]; m = A[i][1]
            if m == 'jumptable' or i in _selfrel_rows: continue
            xa, xb = cb[A[i][0]:ea[i]], rb[B[j][0] - addr:eb[j] - addr]
            br = m.startswith('j') or m in ('call', 'loop', 'loope', 'loopne')
            if br and la != lb: bad.append(('jump', A[i][0], la, lb))
            elif br and xa[:1] != xb[:1] and not (A[i][3] and la == lb): bad.append(('bytes', A[i][0], xa.hex(), xb.hex()))
            elif not br and xa != xb: bad.append(('bytes', A[i][0], xa.hex(), xb.hex()))
    return bad
_bad = byte_check() if structural == 0 else []     # -s/-S: slots and registers change the bytes by design, nothing to say
_dl = len(cb) - len(ret) if structural == 0 else 0
if jsonout:                                 # 2026-12-06: the rows for other tools (draft_classes.py, quirk_triggers.py), no alignment
    import json
    def _rows(L): return [[t[0], t[1], t[2], sorted(t[3]) if isinstance(t[3], set) else bool(t[3])] + [norm(t[1], t[2], t[3], k) for k in (0, 1, 2)] for t in L]
    print(json.dumps({'symbol': nm, 'addr': addr, 'compiled_size': len(cb), 'retail_size': len(ret), 'compiled': _rows(A), 'retail': _rows(B),
                      'aligned_identical': sm.ratio() == 1.0, 'byte_diffs': _bad, 'size_delta': _dl, 'notes': _notes + (['fixup kind: %d not classified' % _kind_fail[0]] if _kind_fail[0] else [])})); sys.exit(0)
if _kind_fail[0]: _notes.append('fixup kind: %d fixup(s) not classified disp/imm (read as both)' % _kind_fail[0])
print('%s  compiled %d B (%d insns) | retail %x, %d B (%d insns)  similarity %.1f%%' % (nm, len(cb), len(A), addr, len(ret), len(B), 100 * sm.ratio()))

for l_ in _notes: print(l_)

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
def _bytes_line():
    """the honest line (2026-12-06): every instruction pairs but the bytes are not equal (jump encodings, a longer constant, a cut table)"""
    jl = [x for x in _bad if x[0] == 'jump']; ot = [x for x in _bad if x[0] == 'bytes']; parts = []
    for d, w in ((1, 'near here, short in retail'), (-1, 'short here, near in retail')):
        q = [x for x in jl if (x[2] > x[3]) == (d > 0)]
        if q: parts.append('%d jump(s) %s at %s' % (len(q), w, ' '.join('+%#x' % x[1] for x in q[:8]) + (' ...' if len(q) > 8 else '')))
    if ot: parts.append('%d instruction(s) with other bytes at %s' % (len(ot), ' '.join('+%#x' % x[1] for x in ot[:8]) + (' ...' if len(ot) > 8 else '')))
    return 'same instructions, bytes differ (NOT identical): compiled %d B, retail %d B (%+d B)%s' % (len(cb), len(ret), _dl, ': ' + '; '.join(parts) if parts else ': no instruction differs (a table or tail cut differently?)')
if not groups:
    print(_bytes_line() if _bad or _dl else 'identical after normalisation'); sys.exit(0)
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
