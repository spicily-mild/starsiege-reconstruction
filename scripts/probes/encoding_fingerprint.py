"""Encoding fingerprint probe: do stuck or unstarted retail functions use instruction encodings that bcc32 5.02 never emitted?
First line is the tool-index line. usage: .venv/bin/python -I scripts/probes/encoding_fingerprint.py   (about 1 minute; capstone)
Written 2026-12-06 (192nd, outside-review doubt: some unmatchable functions may be prebuilt-library, hand-assembly or another compiler).

THE SET: every function of every work/m4/*.obj whose active tools/swaps.txt line names a .cpp (bytes proven to be bcc32 output).
  A function = the code-segment bytes from one public to the next (non-public locals fall into the preceding one). Form of an
  instruction = (mnemonic, prefix bytes, opcode bytes, ModRM mod, SIB scale/presence, disp size, imm size, operand shape
  [type,size; memory: base?, index?, scale]); register numbers, immediates and displacements are NOT part of it.
DATA IN TEXT: many match_status 'unstarted' rows are not code (strings, descriptor tables; found by this probe: the first run flagged 148 of
  them with `add [reg+idx],al` forms and ASCII-decoded junk). A question row counts only when data/ghidra_export_retail/index.tsv lists its address as a
  function; the others are counted in the last line, and their raw rate is printed as the row '(all question rows incl. data)'.
TABLES: decoding of a function stops at the first indirect `jmp [reg*4+X]` (switch jump table follows; bytes skipped are counted as
  "table bytes") and at the first undecodable byte (counted "undecodable"); trailing nop/int3/00 padding instructions are dropped
  (counted). Retail functions are bounded by tables/match_status.csv (addr, size) as everywhere in the project.
CONTROLS: negative = every 10th function (sorted by object, offset) held out, set built from the other 9/10 (false-alarm baseline;
  curve of new forms against functions read printed). Positive = the swapped .asm objects and the retail library rows (match_status
  status lib inside CW32MT.LIB 0x6a6684-0x6b301c): must show unseen forms at >= 3x the baseline rate.
QUESTION: tables/functional.csv, tables/blockers.csv (blocker_addr) and match_status unstarted (outside the library block), retail
  bytes, against the set of ALL cpp functions. RESULT rule fixed before the run: confirmed = (a form carried by 
  >= 3 of them, beyond twice the held-out control's own count scaled to the question size plus 2 (round 2; round 1 counted any such form and
  returned 'partly' at 0.84x baseline because rare x87 / scaled-index forms are shared by 3 functions in any 2,000), or a run of >= 3
  address-adjacent ones each with an unseen form, more often than 95% of 200 shuffles) AND rate >= 2x baseline; refuted = rate <= 1.5x
  baseline and no such cluster; else partly.
LEAVES OUT: data in text that decodes (counted only when it stops the decoder), hand-picked register identity, padding between
  functions beyond the census, objects with no public in the code segment, the 1.004/Tribes builds.
Gate (2026-12-06, round 2 = the last; controls first): negative control rate 0.00052 (26 of 49,983 held-out instructions, 19 of 996
  functions), positive .asm 0.08669 (167x), retail library rows 0.01975 (38x); question set 0.00044 (90 of 205,602 instructions in 2,257
  functions, 43 with an unseen form = 1.9%, the same as the held-out 1.9%). Reproduce: .venv/bin/python -I scripts/probes/encoding_fingerprint.py
  with SS_WORK pointing at a scratch folder (about 20 s). Round 1 (no Ghidra filter) flagged 'unstarted' data rows as code: confirmed-looking
  at 16x, all ASCII/table junk; round 2 filters and recursive descent. The set is NOT saturated (1,045 forms; the last 3,500 functions add 132).
"""
import sys, os, csv, re, struct, collections, random, glob
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
from capstone import x86
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
M4 = ROOT + '/work/m4'
LIB = (0x6a6684, 0x6b301c)
drops = collections.Counter()

def form(i):
    pre = bytes(b for b in i.prefix if b)
    mo = i.modrm_offset if i.modrm_offset else None
    npre = len(pre)
    if mo: opc = bytes(i.bytes[npre:mo])
    else: opc = bytes(i.bytes[npre:i.size - i.disp_size - i.imm_size])
    mod = (i.modrm >> 6) if mo else -1
    sib = (1 + (i.sib >> 6)) if (mo and mod != 3 and (i.modrm & 7) == 4) else 0
    shape = []
    for o in i.operands:
        if o.type == x86.X86_OP_REG: shape.append(('r', o.size))
        elif o.type == x86.X86_OP_IMM: shape.append(('i', o.size))
        elif o.type == x86.X86_OP_MEM:
            m = o.mem; shape.append(('m', o.size, m.base != 0, m.index != 0, m.scale))
    return (i.mnemonic, pre.hex(), opc.hex(), mod, sib, i.disp_size, i.imm_size, tuple(shape))

def fstr(f): return '%s [%s|%s mod%d sib%d d%d i%d %s]' % (f[0], f[1], f[2], f[3], f[4], f[5], f[6], ''.join('%s%s' % (s[0], s[1]) + ('b' if len(s) > 2 and s[2] else '') + ('x%d' % s[4] if len(s) > 2 and s[3] else '') for s in f[7]))

def decode(b, base):
    """-> (list of (addr, form), counters)"""
    out = []; o = 0; st = collections.Counter()
    while o < len(b):
        got = None
        for i in md.disasm(b[o:o + 16], base + o, 1): got = i
        if not got: st['undecodable'] += 1; st['undecodable_bytes'] += len(b) - o; break
        out.append((got.address, form(got), got.mnemonic, got.op_str)); o += got.size
        if got.mnemonic == 'jmp' and '*4' in got.op_str and '[' in got.op_str:
            st['tables'] += 1; st['table_bytes'] += len(b) - o; break
    while out and (out[-1][2] in ('nop', 'int3') or (out[-1][2] == 'add' and out[-1][3] == 'byte ptr [eax], al')):
        out.pop(); st['pad_instr'] += 1
    return [(a, f) for a, f, _, _ in out], st

def decode_rd(ex, a, n):
    """Retail function by recursive descent from its entry inside [a, a+n): follows jmp/jcc targets and switch tables (dword entries read
    from the exe while they point inside the function); bytes never reached (trailing exception/typeinfo tables, strings) are dropped
    and counted. -> (list of (addr, form), counters)"""
    b = c.retail_bytes(ex, a, n); seen = {}; work = [a]; st = collections.Counter()
    while work:
        x = work.pop()
        while a <= x < a + n and x not in seen:
            got = None
            for i in md.disasm(b[x - a:x - a + 16], x, 1): got = i
            if not got: st['rd undecodable'] += 1; break
            seen[x] = got; m = got.mnemonic; nxt = x + got.size
            if m in ('ret', 'retf', 'int3', 'ud2', 'iretd', 'hlt'): break
            if m == 'jmp':
                if got.op_str.startswith('0x'): work.append(int(got.op_str, 16)); break
                mm = re.search(r'\*4 \+ (0x[0-9a-f]+)\]', got.op_str)
                if mm:
                    t = int(mm.group(1), 16); st['rd tables'] += 1
                    for k in range(4096):
                        w = c.retail_bytes(ex, t + 4 * k, 4)
                        if len(w) < 4: break
                        v = struct.unpack('<I', w)[0]
                        if not (a <= v < a + n): break
                        work.append(v)
                else: st['rd indirect jmp ends path'] += 1
                break
            if m.startswith('j') and got.op_str.startswith('0x'): work.append(int(got.op_str, 16))
            if m.startswith('loop') and got.op_str.startswith('0x'): work.append(int(got.op_str, 16))
            x = nxt
    out = [(ad, form(seen[ad])) for ad in sorted(seen)]
    st['rd bytes not reached'] += n - sum(i.size for i in seen.values())
    return out, st

def obj_funcs(path):
    pubs, segs, fix, names = c.parse_omf(path)
    code = [k for k, v in names.items() if v in ('_TEXT', 'CODE', '.text') and segs.get(k)]
    res = []
    for k in code:
        offs = sorted(set(off for n, (si, off) in pubs.items() if si == k))
        if not offs: drops['obj segment without public'] += 1; continue
        if offs[0] != 0: offs.insert(0, 0)
        offs.append(len(segs[k]))
        for a, z in zip(offs, offs[1:]):
            if z > a: res.append((os.path.basename(path), a, bytes(segs[k][a:z])))
    return res

def swaps():
    cpp, asm = [], []
    for ln in open(ROOT + '/tools/swaps.txt'):
        ln = ln.split('#')[0].split()
        if len(ln) < 2: continue
        stem = os.path.basename(ln[0]).rsplit('.', 1)[0]
        p = M4 + '/' + stem + '.obj'
        if not os.path.exists(p): drops['swap line without work/m4 obj'] += 1; continue
        if ln[0].endswith('.cpp'): cpp.append(p)
        elif ln[0].endswith('.asm'): asm.append(p)
        else: drops['swap source neither .cpp nor .asm'] += 1
    return sorted(set(cpp)), sorted(set(asm))

def stats(funcs, S):
    n = u = fu = 0
    for fs in funcs:
        k = sum(1 for f in fs if f not in S); n += len(fs); u += k; fu += k > 0
    return len(funcs), n, u, fu

def main():
    cpp, asm = swaps()
    fn = {}
    for p in cpp:
        for name, off, b in obj_funcs(p):
            d, st = decode(b, 0); drops.update(st)
            if d: fn[(name, off)] = [f for _, f in d]
            else: drops['empty function'] += 1
    keys = sorted(fn); print('cpp objects %d, functions %d, instructions %d' % (len(cpp), len(keys), sum(len(v) for v in fn.values())))
    S = set(f for k in keys for f in fn[k])
    print('forms in the set: %d' % len(S))
    # curve
    seen = set(); read = 0; chk = [50, 100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600]
    order = keys[:]; random.Random(1).shuffle(order); curve = []
    for j, k in enumerate(order, 1):
        for f in fn[k]: seen.add(f)
        if j in chk or j == len(order): curve.append((j, len(seen)))
    print('curve (functions read -> forms, random order): ' + ', '.join('%d->%d' % t for t in curve))
    # negative control
    hold = keys[::10]; hs = set(hold); S9 = set(f for k in keys if k not in hs for f in fn[k])
    nb, ib, ub, fb = stats([fn[k] for k in hold], S9)
    base_rate = ub / ib
    hf = collections.Counter(); 
    for k in hold:
        for f in set(fn[k]) - S9: hf[f] += 1
    # positive control
    asmf = []
    for p in asm:
        for name, off, b in obj_funcs(p):
            d, st = decode(b, 0); drops.update(('asm ' + k, v) for k, v in [])  # keep asm drops apart
            if d: asmf.append([f for _, f in d])
    ex = c.load_exe(); rows = list(csv.DictReader(open(ROOT + '/tables/match_status.csv')))
    sz = c.retail_sizes() or {}
    def rdec(a, n):
        d, st = decode_rd(ex, a, n); drops.update(st); return d
    libf = []
    for r in rows:
        if r['status'] == 'lib' and r['addr'].startswith('0x'):
            a = int(r['addr'], 16)
            if LIB[0] <= a < LIB[1] and int(r['size'] or 0) > 0:
                d = rdec(a, int(r['size']))
                if d: libf.append(d)
    # decoder check: retail matching rows (every 10th), recursive descent vs the compiled bytes' linear decode of the same function must agree
    mt = [r for r in rows if r['status'] == 'matching' and r['addr'].startswith('0x') and int(r['size'] or 0) > 0][::10]; agree = tot = 0
    for r in mt:
        a = int(r['addr'], 16); d, _ = decode_rd(ex, a, int(r['size'])); e, _ = decode(c.retail_bytes(ex, a, int(r['size'])), a)
        tot += 1; agree += [f for _, f in d] == [f for _, f in e][:len(d)] and len(d) >= len(e) - 2 and len(d) <= len(e) + 2
    print('decoder check: retail matching rows (1 in 10), recursive descent vs linear agree on %d of %d' % (agree, tot))
    # question set
    q = {}
    def add(a, grp):
        if LIB[0] <= a < LIB[1]: drops['question in library block'] += 1; return
        q.setdefault(a, set()).add(grp)
    for r in csv.DictReader(open(ROOT + '/tables/functional.csv')): add(int(r['addr'], 16), 'functional')
    for r in csv.DictReader(open(ROOT + '/tables/blockers.csv')):
        ads = re.findall(r'0x[0-9a-fA-F]+', r['blocker_addr'])
        for x in ads: add(int(x, 16), 'blocker')
        if not ads: drops['blockers row without hex blocker_addr'] += 1
    for r in rows:
        if r['status'] == 'unstarted' and r['addr'].startswith('0x'): add(int(r['addr'], 16), 'unstarted')
    gh = set(int(l.split('\t')[0], 16) for l in open(ROOT + '/data/ghidra_export_retail/index.tsv').read().splitlines()[1:] if l.startswith('0x'))
    qd = {}; qraw = {}
    for a in sorted(q):
        n = int(sz.get(a, 0) or 0)
        if not n: drops['question function without size'] += 1; continue
        d = rdec(a, n)
        if not d: drops['question function empty after decode'] += 1; continue
        qraw[a] = d
        if a in gh: qd[a] = d
        else: drops['question row not a Ghidra function (data in text: strings, tables)'] += 1
    qf = [[f for _, f in qd[a]] for a in sorted(qd)]
    nq, iq, uq, fq = stats(qf, S)
    nr, ir, ur, fr = stats([[f for _, f in qraw[a]] for a in sorted(qraw)], S)
    na, ia, ua, fa = stats(asmf, S); nl, il, ul, fl = stats([[f for _, f in d] for d in libf], S)
    print('\n%-34s %6s %8s %7s %9s %8s' % ('group', 'funcs', 'instr', 'unseen', 'rate', 'f_unseen'))
    for nm, t in (('NEG heldout 1/10 (set from 9/10)', (nb, ib, ub, fb)), ('POS .asm objects (swapped)', (na, ia, ua, fa)), ('POS retail CW32MT.LIB rows', (nl, il, ul, fl)), ('(all question rows incl. data, not used)', (nr, ir, ur, fr)), ('QUESTION functional+blocker+unstarted', (nq, iq, uq, fq))):
        print('%-34s %6d %8d %7d %9.5f %8d' % (nm, t[0], t[1], t[2], t[2] / t[1] if t[1] else 0, t[3]))
    rq = uq / iq if iq else 0; ra = ua / ia if ia else 0; rl = ul / il if il else 0
    # forms in the question set
    carr = collections.defaultdict(list)
    for a in sorted(qd):
        for f in set(f for _, f in qd[a]) - S: carr[f].append(a)
    print('\nunseen forms in the question set (functions carrying; held-out carriers of the same form; group counts):')
    for f, al in sorted(carr.items(), key=lambda t: -len(t[1])):
        g = collections.Counter(x for a in al for x in q[a])
        print('  %3d fn  held-out %d  %s  %s' % (len(al), hf.get(f, 0), fstr(f), dict(g)))
    print('\ntop 30 functions by unseen instructions (addr, group, size instr, unseen, forms):')
    rk = []
    for a in qd:
        u = [(ad, f) for ad, f in qd[a] if f not in S]
        if u: rk.append((len(u), a, u))
    rk.sort(reverse=True)
    for k, a, u in rk[:30]:
        print('  0x%x %-10s %5d instr %2d unseen: %s' % (a, '/'.join(sorted(q[a])), len(qd[a]), k, '; '.join(sorted(set(fstr(f) for _, f in u)))[:150]))
    # padding census
    print('\npadding census: bytes between a function end and the next function start (retail)')
    starts = sorted(int(r['addr'], 16) for r in rows if r['addr'].startswith('0x'))
    sizes = {int(r['addr'], 16): (int(r['size'] or 0), r['status']) for r in rows if r['addr'].startswith('0x')}
    cen = collections.defaultdict(collections.Counter)
    for a, nx in zip(starts, starts[1:]):
        s, stt = sizes[a]
        if s and nx > a + s and nx - a - s <= 15:
            g = ('lib' if LIB[0] <= a < LIB[1] else 'question' if a in q else stt)
            cen[g][c.retail_bytes(ex, a + s, nx - a - s).hex()[:2]] += 1
        elif s and nx - a - s > 15: drops['padding gap over 15 bytes'] += 1
    if not cen: print('  (no gaps of 1..15 bytes: the match_status sizes already include the padding, so a padding-form fingerprint is not testable from them)')
    for g, ct in cen.items(): print('  %-10s %s' % (g, dict(ct.most_common(5))))
    # adjacency
    qa = sorted(qd); flags = [any(f not in S for _, f in qd[a]) for a in qa]
    adj = [i for i in range(len(qa) - 1) if qa[i + 1] - qa[i] - sizes.get(qa[i], (0,))[0] <= 16]
    isadj = set(adj)
    def runs(fl):
        n = 0; i = 0
        while i < len(fl):
            if fl[i]:
                j = i
                while j < len(fl) - 1 and fl[j + 1] and j in isadj: j += 1
                if j - i + 1 >= 3: n += 1
                i = j + 1
            else: i += 1
        return n
    r0 = runs(flags); rng = random.Random(7); more = 0
    for _ in range(200):
        fl = flags[:]; rng.shuffle(fl); more += runs(fl) >= r0
    print('\nadjacent runs of >= 3 question functions each with an unseen form: %d (shuffles with >= that many: %d of 200)' % (r0, more))
    shared = [f for f, al in carr.items() if len(al) >= 3]
    n3b = sum(1 for v in hf.values() if v >= 3); exp3 = n3b * len(qd) / max(1, len(hold))
    print('forms carried by >= 3 question functions: %d; the same count in the held-out control: %d (scaled to the question size: %.1f)' % (len(shared), n3b, exp3))
    i = 0
    while i < len(qa):
        if flags[i]:
            j = i
            while j < len(qa) - 1 and flags[j + 1] and j in isadj: j += 1
            if j - i + 1 >= 3: print('  adjacent run: %s' % ' '.join('0x%x' % x for x in qa[i:j + 1]))
            i = j + 1
        else: i += 1
    print('\nlast-line counts of what was dropped: ' + (', '.join('%s=%d' % kv for kv in sorted(drops.items())) or 'nothing'))
    # controls
    negok = base_rate < 0.01
    posok = (ra >= 3 * base_rate and rl >= 3 * base_rate) if base_rate > 0 else (ra > 0 and rl > 0)
    print('CONTROL negative (baseline rate %.5f < 0.01; curve: last step adds %d forms, so the set is %s): %s' % (base_rate, curve[-1][1] - curve[-2][1], 'not saturated' if curve[-1][1] - curve[-2][1] > 0.02 * curve[-1][1] else 'saturated', 'OK' if negok else 'FAIL'))
    print('CONTROL positive (asm %.5f, lib %.5f, each >= 3x baseline %.5f): %s' % (ra, rl, base_rate, 'OK' if posok else 'FAIL'))
    cluster = bool(shared) or (r0 >= 3 and more <= 10)
    adjc = r0 > 0 and more <= 10
    ratio = rq / base_rate if base_rate else float('inf')
    clus = len(shared) > 2 * exp3 + 2 or adjc          # round 2 (2026-12-06): shared forms count only beyond the held-out control's own count
    if clus and ratio >= 2: v = 'confirmed'
    elif ratio <= 1.5 and not clus: v = 'refuted'
    else: v = 'partly'
    if not (negok and posok): v = 'undecided'
    print('RESULT: %s (question rate %.5f = %.2fx baseline %.5f; %d of %d functions with an unseen form; %d forms shared by >=3; %d adjacent runs, %d of 200 shuffles as many; controls %s)' % (v, rq, ratio, base_rate, fq, nq, len(shared), r0, more, 'ok' if negok and posok else 'FAILED'))
main()
