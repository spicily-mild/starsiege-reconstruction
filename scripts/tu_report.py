"""Per-file match report for compiled Tribes TUs (the work queue for back-porting files to the 1999 version, plan §9 step 3-4).

usage: .venv/bin/python scripts/tu_report.py [OBJDIR=work/cov/cov]            ranked summary of every object in OBJDIR (work/cov/all when cov/cov is not there: the table of 2026-11-20 and of 2026-11-28 were made from it, 1 min 45 s)
       .venv/bin/python scripts/tu_report.py [OBJDIR] --file NAME            one file, function by function, with the first difference
       .venv/bin/python scripts/tu_report.py [OBJDIR] --file NAME --disp     ... plus a table of member offsets/immediates that differ (--disp-all: also equal ones)
Writes tables/tu_report.csv (one row per compiled function) on a FULL run only: with --file nothing is written, so funcdiff.py without
RETAIL_ADDR (which runs `--file`) is safe in a sweep (2026-12-06: a builder avoided it, reading this line as "always").

For each object, every public function of its _TEXT (extent = up to the next public; static functions without a public are counted in
the function before them) is placed in retail in three ways, best first:
  exact  - its bytes (fixups as wildcards) occur exactly once in the game code;
  name   - the retail names table (tables/function_names_retail.csv, demangled names) has a function whose mangled prefix matches;
  next/prev - contiguity: after (before) a matching function, the next (previous) one is at the same distance as in the object (settle;
           backwards only when it is at least 50% similar there);
  order  - Borland emits a file's functions in source order: between two placed neighbours, the unplaced functions take the retail
           functions (work/out1000/functions.csv) of the gap in order, when the counts agree.
Then each placed function is compared (retail extent: up to the next placed function of the file, so both sides hold the same static
functions) with calibrate.compare (fixups masked): EXACT, CALLS (equal apart from call targets inside the
file), or a similarity % with the size on both sides. Communals (inline functions, template members) are not covered yet.
Summary columns: functions, placed, exact, exact bytes / compiled bytes, mean similarity of the rest, retail code span.
Files are ranked by the bytes still to fix, smallest first (the closest files first)."""
import sys, os, re, csv, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

TEXT0, TEXT1 = 0x401108, 0x6a6684
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if args and not os.path.isdir(args[0]): sys.exit('tu_report.py: no such object folder: ' + args[0])   # was a silent fall back to the default (2026-11-28)
objdir = args[0] if args else ROOT + '/work/cov/cov'
if not args and not os.path.isdir(objdir): objdir = ROOT + '/work/cov/all'   # the sweep's objects of the unchanged Tribes files; cov/cov has not been on disk since 2026-11-20
one = sys.argv[sys.argv.index('--file') + 1] if '--file' in sys.argv else None

exe = c.load_exe(); d, secs = exe
reg = {b: (sz, rp) for b, sz, rp in secs}
text = d[reg[0x401000][1]:reg[0x401000][1] + reg[0x401000][0]]
sizes = c.retail_sizes()
starts = sorted(a for a in sizes if TEXT0 <= a < TEXT1)
byname = collections.defaultdict(list)
for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')):
    if r['best_name']:
        p = c.mangle_prefix(r['best_name'])
        if p: byname[p].append(int(r['addr'], 16))

def functions(obj):
    pubs, segs, fix, names = c.parse_omf(obj)
    out = []
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (off, nm) in enumerate(lst):
            end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
            cb = bytearray(segs[si][off:end]); mask = {x - off for x in fix[si] if off <= x < end}
            while cb and cb[-1] in (0xCC, 0x90, 0) and len(cb) - 1 not in mask: cb.pop()
            out.append(dict(sym=nm, off=off, cb=bytes(cb), mask=mask))
    return out

def place(fs):
    for f in fs:                                                       # exact, unique
        cb, m = f['cb'], f['mask']
        if len(cb) < 6: continue
        pat = b''.join(b'.' if i in m else re.escape(cb[i:i + 1]) for i in range(len(cb)))
        h = [0x401000 + x.start() for x in re.finditer(b'(?=' + pat + b')', text, re.S)]
        h = [a for a in h if TEXT0 <= a < TEXT1]
        if len(h) == 1: f['addr'], f['how'] = h[0], 'exact'
    for f in fs:                                                       # by name
        if 'addr' in f: continue
        cand = [a for p, al in byname.items() if f['sym'].startswith(p) for a in al]
        if len(cand) == 1: f['addr'], f['how'] = cand[0], 'name'
    # order: keep only placements that increase with the source order (drop outliers), then fill gaps with equal counts
    placed = [k for k, f in enumerate(fs) if 'addr' in f]
    keep = set(); last = -1
    for k in placed:
        if fs[k]['addr'] > last: keep.add(k); last = fs[k]['addr']
        else: del fs[k]['addr'], fs[k]['how']
    idx = sorted(keep)
    for a_, b_ in zip([-1] + idx, idx + [None]):
        lo = fs[a_]['addr'] + 1 if a_ >= 0 else None
        hi = fs[b_]['addr'] if b_ is not None else None
        gap = list(range(a_ + 1, b_ if b_ is not None else len(fs)))
        if not gap or lo is None or hi is None: continue
        rs = starts[bisect.bisect_left(starts, lo):bisect.bisect_left(starts, hi)]
        if len(rs) == len(gap):
            for k, a in zip(gap, rs): fs[k]['addr'], fs[k]['how'] = a, 'order'
    return fs

def judge(f, nxt):
    """Retail extent: up to the next function of the file if that one is placed right after (so static functions without a public,
    which the compiled extent also contains, are on both sides); else retail's own function size, at least the compiled length."""
    if 'addr' not in f: f.update(verdict='UNPLACED', pct=0.0, rsize=0); return f
    if nxt is not None and 'addr' in nxt and 0 < nxt['addr'] - f['addr'] < 0x10000: n = nxt['addr'] - f['addr']
    elif nxt is not None: n = nxt['off'] - f['off']                     # next not placed: the compiled extent (provisional, see settle)
    else: n = (len(f['cb']) + 3) & ~3                                  # last function: retail's size may run into the next file
    ret = c.retail_bytes(exe, f['addr'], n)
    pct, ex, exc = c.compare(f['cb'], f['mask'], ret)
    f.update(pct=pct, rsize=len(c.strip_pad(ret)), verdict='EXACT' if ex else 'CALLS' if exc else 'DIFF')
    return f

def settle(fs):
    """Judge, then place by contiguity: a file's functions are laid out back to back, so when function k matches, function k+1 starts at
    the same distance in retail as in the object (placed_by 'next'); repeat until nothing changes (catches short functions that occur
    many times in the exe, and fixes extents)."""
    for _ in range(len(fs) + 1):
        for k, f in enumerate(fs): judge(f, fs[k + 1] if k + 1 < len(fs) else None)
        grew = False
        for k in range(len(fs) - 1):
            f, g = fs[k], fs[k + 1]
            a = f['addr'] + g['off'] - f['off'] if 'addr' in f else None
            if f['verdict'] in ('EXACT', 'CALLS') and ('addr' not in g or (g.get('how') in ('name', 'order') and g['addr'] != a)):
                g['addr'], g['how'] = a, 'next'; grew = True                   # contiguity beats a name or order placement
            if g['verdict'] in ('EXACT', 'CALLS') and 'addr' not in f:     # backwards: the function before a match, if it fits exactly
                a = g['addr'] - (g['off'] - f['off'])
                ret = c.retail_bytes(exe, a, g['off'] - f['off'])
                if c.compare(f['cb'], f['mask'], ret)[0] > 50: f['addr'], f['how'] = a, 'prev'; grew = True
        if not grew: break
    return fs

def disp_table(fs):
    """--disp: for the DIFF functions, align the instructions of both sides (same mnemonic in sequence) and count the memory
    displacements / immediates that differ, candidate -> retail. A class member that moved shows up as a run of +N pairs from one offset on."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
    def ins(b, base):
        out, o = [], 0
        while o < len(b):
            got = list(md.disasm(b[o:], base + o))
            if not got: o += 1; continue
            out += got; o = got[-1].address + got[-1].size - base
        return out
    def vals(i):
        r = []
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_MEM and op.mem.base not in (0, capstone.x86.X86_REG_ESP, capstone.x86.X86_REG_EBP):
                r.append(('mem', op.mem.disp))
            elif op.type == capstone.x86.X86_OP_IMM and i.mnemonic in ('push', 'mov', 'add', 'sub', 'lea', 'cmp'): r.append(('imm', op.imm))
        return r
    cnt = collections.Counter(); where = collections.defaultdict(set)
    for f in fs:
        if f['verdict'] != 'DIFF': continue
        a = ins(f['cb'], 0); b = ins(c.strip_pad(c.retail_bytes(exe, f['addr'], f['rsize'])), f['addr'])
        for x, y in zip(a, b):
            if x.mnemonic != y.mnemonic: break
            for (k1, v1), (k2, v2) in zip(vals(x), vals(y)):
                if k1 == k2 and (v1 != v2 or '--disp-all' in sys.argv) and abs(v1 - v2) < 0x1000:
                    cnt[(k1, v1, v2)] += 1; where[(k1, v1, v2)].add(f['sym'][1:].split('$')[0])
    print('\n%-4s %8s %8s %6s %4s  %s' % ('kind', 'compiled', 'retail', 'delta', 'n', 'functions (until the first mnemonic mismatch)'))
    for (k, v1, v2), n in sorted(cnt.items(), key=lambda t: (t[0][0], t[0][1])):
        print('%-4s %#8x %#8x %+6d %4d  %s' % (k, v1, v2, v2 - v1, n, ' '.join(sorted(where[(k, v1, v2)]))[:120]))

rows = []; summ = []
for obj in sorted(os.path.join(objdir, x) for x in os.listdir(objdir) if x.endswith('.obj')):
    name = os.path.basename(obj)[:-4]
    if one and name != one: continue
    fs = settle(place(functions(obj)))
    if not fs: continue
    tot = sum(len(f['cb']) for f in fs); exb = sum(len(f['cb']) for f in fs if f['verdict'] in ('EXACT', 'CALLS'))
    rest = [f['pct'] for f in fs if f['verdict'] == 'DIFF']
    ad = [f['addr'] for f in fs if 'addr' in f]
    summ.append((tot - exb, name, len(fs), len(ad), sum(f['verdict'] in ('EXACT', 'CALLS') for f in fs), exb, tot,
                 sum(rest) / len(rest) if rest else 100.0, '%x-%x' % (min(ad), max(ad)) if ad else '-'))
    for f in fs:
        rows.append([name, f['sym'], '%#x' % f['addr'] if 'addr' in f else '', f.get('how', ''), len(f['cb']), f['rsize'], f['verdict'], '%.1f' % f['pct']])
    if one:
        from ssdiff import first_diff
        print('%-60s %-9s %-6s %5s %5s  %-8s %6s  %s' % ('function', 'retail', 'how', 'size', 'ret', 'verdict', 'sim%', 'first difference'))
        for f in fs:
            fd = first_diff(f['cb'], f['mask'], c.strip_pad(c.retail_bytes(exe, f['addr'], f['rsize']))) if f['verdict'] == 'DIFF' else ''
            print('%-60s %-9s %-6s %5d %5d  %-8s %6.1f  %s' % (f['sym'][:60], '%x' % f['addr'] if 'addr' in f else '-', f.get('how', ''),
                                                             len(f['cb']), f['rsize'], f['verdict'], f['pct'], fd[:110]))
        # A retail extent longer than the compiled function, followed in source order by UNPLACED functions: those functions are
        # probably inside it (functions.csv merges short ones into a neighbour or its constant pool). Not proof they are missing.
        short = lambda g: g['sym'][1:].split('$')[0] + '(' + g['sym'].split('$')[-1][3:][:14] + ')'
        lead = []
        for g in fs:
            if 'addr' in g: break
            lead.append(g)
        if lead and len(lead) < len(fs):
            first = fs[len(lead)]; n = sum(len(g['cb']) for g in lead)
            print('hint: %d UNPLACED before the first placed function %s at %x (%s; %d B compiled): look in retail just before %x;'
                  ' an empty function there is a few bytes (push ebp/mov ebp,esp/pop ebp/ret N), not absent'
                  % (len(lead), short(first), first['addr'], ', '.join('%s %d B' % (short(g), len(g['cb'])) for g in lead), n, first['addr']))
        for k, f in enumerate(fs):
            if 'addr' not in f: continue
            run, nxt = [], None
            for g in fs[k + 1:]:
                if 'addr' in g: nxt = g; break
                run.append(g)
            if not run: continue
            comp = len(f['cb']) + sum(len(g['cb']) for g in run)
            gap = nxt['addr'] - f['addr'] if nxt else None
            print('hint: %d UNPLACED after %s in source order (%s); compiled %d B together, retail %s to the next placed function:'
                  ' probably inside that range, not missing' % (len(run), short(f), ', '.join('%s %d B' % (short(g), len(g['cb'])) for g in run),
                  comp, '%d B' % gap if gap else '(none placed after)'))
        if '--disp' in sys.argv or '--disp-all' in sys.argv: disp_table(fs)
if not one:
    with open(ROOT + '/tables/tu_report.csv', 'w', newline='') as fh:
        w = csv.writer(fh, lineterminator='\n')
        w.writerow(['file', 'symbol', 'retail_addr', 'placed_by', 'size', 'retail_size', 'verdict', 'similarity'])
        w.writerows(rows)
    print('%-22s %5s %6s %5s %8s %8s %8s %6s  %s' % ('file (closest first)', 'funcs', 'placed', 'exact', 'exact B', 'total B', 'to fix', 'sim%', 'retail span'))
    for todo, name, n, npl, nex, exb, tot, sim, span in sorted(summ):
        print('%-22s %5d %6d %5d %8d %8d %8d %6.1f  %s' % (name[:22], n, npl, nex, exb, tot, todo, sim, span))
    T = sum(s[6] for s in summ); E = sum(s[5] for s in summ)
    print('all: %d files, %d functions, %d exact (%d of %d B = %.1f%%)' % (len(summ), sum(s[2] for s in summ), sum(s[4] for s in summ), E, T, 100 * E / max(T, 1)))
