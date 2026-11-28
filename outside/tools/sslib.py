"""sslib.py - shared code of the outside-run tools (check_run.py, try_variants.py).

What is here: a reader for the retail exe (your own copy; nothing of it is stored in this repository), a reader for Borland OMF
objects, the compile step with the project's flags and include order, the byte comparison (relocations as wildcards) and an aligned
disassembly diff. All of it is the project's own code, adapted from its internal tools for this package layout:
  PKG/include        the project's headers (searched before the Tribes headers)
  PKG/tribes         your clone of TribesRebirth at TRIBES_COMMIT (or --tribes DIR)
  PKG/build/         made by the tools: shim_inc/ (math.h shim), gen_inc/ (*.strings.h made from your Tribes clone), obj/
  PKG/runs/RUN/code/NAME.cpp   the file of a run (compiled from runs/RUN as `code\\NAME.cpp`, as Dynamix compiled it)
"""
import collections, difflib, glob, hashlib, json, os, re, struct, subprocess, sys

PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE_SHA256 = '42569d3408848481f994cf7684135d18a286a33554845d574e326711b8a8a298'   # Starsiege 1.000, the retail CD exe
BCC_SHA256 = '69c0ac63d34cdf9c73566d81e92189c68ca17923bd890197c8a80bdd7b6f197f'   # BCC32.EXE of the stock Borland C++ 5.02 release
TRIBES_COMMIT = '1105fd0890c19c13f816b91e51b9cf0658ffc63c'
TRIBES_URL = 'https://github.com/AltimorTASDK/TribesRebirth'
# The Tribes makefile flags (darkstar/makes/BORLAND.MAK) without -v; calibrated against retail 1.000 (see SETUP.md).
FLAGS = '-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32'
TEXT0, TEXT1 = 0x401108, 0x6a6684                                    # game code in retail 1.000 (the runtime library follows)

def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()

# ------------------------------------------------------------------------------------------------ the retail exe (your copy)
class Exe:
    def __init__(self, path):
        self.path = path; self.data = d = open(path, 'rb').read()
        self.sha = hashlib.sha256(d).hexdigest()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
        ib = struct.unpack_from('<I', d, pe + 52)[0]
        self.secs = []
        for i in range(n):
            o = pe + 24 + opt + 40 * i
            vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
            self.secs.append((ib + va, min(vs, rs), rp))

    def read(self, addr, size):
        for b, sz, rp in self.secs:
            if b <= addr < b + sz: return self.data[rp + addr - b: rp + addr - b + min(size, b + sz - addr)]
        return b''

def strip_pad(b):
    while b and b[-1] in (0xCC, 0x90, 0x00): b = b[:-1]
    return b

# ------------------------------------------------------------------------------------------------ OMF objects (Borland .obj)
def parse_omf(path):
    """-> (publics {name: (segidx, offset)}, segs {idx: bytearray}, fix {idx: set(masked byte offsets)}, segnames {idx: name})"""
    d = open(path, 'rb').read()
    pos, lnames, segnames, segs, fix, pubs, segn, last = 0, [''], {}, {}, collections.defaultdict(set), {}, 0, None
    while pos < len(d):
        t = d[pos]; ln = struct.unpack_from('<H', d, pos + 1)[0]
        body = d[pos + 3: pos + 3 + ln - 1]; pos += 3 + ln
        big = t & 1; tt = t & 0xFE
        if tt == 0x96:                                                # LNAMES
            i = 0
            while i < len(body):
                l = body[i]; lnames.append(body[i + 1:i + 1 + l].decode('latin1')); i += 1 + l
        elif tt == 0x98:                                              # SEGDEF
            attr = body[0]; i = 1
            if (attr >> 5) == 0: i += 3
            i += 4 if big else 2
            segn += 1; segnames[segn] = lnames[body[i]]; segs[segn] = bytearray()
        elif tt == 0x90:                                              # PUBDEF
            i = 1; si = body[i]; i += 1
            if si == 0: i += 2
            while i < len(body):
                l = body[i]; nm = body[i + 1:i + 1 + l].decode('latin1'); i += 1 + l
                off = struct.unpack_from('<I' if big else '<H', body, i)[0]; i += (4 if big else 2) + 1
                pubs[nm] = (si, off)
        elif tt == 0xA0:                                              # LEDATA
            si = body[0]; i = 1
            off = struct.unpack_from('<I' if big else '<H', body, i)[0]; i += 4 if big else 2
            data = body[i:]; s = segs.setdefault(si, bytearray())
            if len(s) < off + len(data): s.extend(b'\0' * (off + len(data) - len(s)))
            s[off:off + len(data)] = data; last = (si, off)
        elif tt == 0x9C and last:                                     # FIXUPP: the fixed bytes become wildcards
            i = 0
            while i < len(body):
                b0 = body[i]
                if not (b0 & 0x80):                                   # THREAD subrecord
                    i += 1; frame = (b0 >> 6) & 1; meth = (b0 >> 2) & 7
                    if (not frame) or meth < 3: i += 2 if body[i] & 0x80 else 1
                    continue
                loc = (b0 << 8) | body[i + 1]; i += 2
                dofs = loc & 0x3ff; ltype = (loc >> 10) & 0xf
                fd = body[i]; i += 1
                if not (fd & 0x80) and ((fd >> 4) & 7) < 3: i += 2 if body[i] & 0x80 else 1
                if not (fd & 0x08): i += 2 if body[i] & 0x80 else 1
                if not (fd & 0x04): i += 4 if big else 2
                w = {0: 1, 1: 2, 2: 2, 3: 4, 4: 2, 5: 2, 9: 4, 11: 6, 13: 4}.get(ltype, 4)
                for k in range(w): fix[last[0]].add(last[1] + dofs + k)
    return pubs, segs, fix, segnames

def functions(obj):
    """Every public of the object's _TEXT in source (= offset) order; a function runs to the next public, so a static function without
    a public is counted in the function before it. -> [dict(sym, off, cb (bytes, trailing padding stripped), mask (fixup offsets), raw)]"""
    pubs, segs, fix, names = parse_omf(obj)
    out = []
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (off, nm) in enumerate(lst):
            end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
            cb = bytearray(segs[si][off:end]); mask = {x - off for x in fix[si] if off <= x < end}
            while cb and cb[-1] in (0xCC, 0x90, 0) and len(cb) - 1 not in mask: cb.pop()
            out.append(dict(sym=nm, off=off, cb=bytes(cb), mask=mask, raw=bytes(segs[si][off:end])))
    return out

# ------------------------------------------------------------------------------------------------ compiling
def tribes_inc_dirs(tribes):
    """Header folders of the Tribes tree, as the project's pipeline uses them: every darkstar/**/inc (any case) except Tools, 3DMax,
    obsolete and Unused, plus program/inc and darkstar/Dgfx/glide; sorted by path."""
    out = []
    for dp, dn, fn in os.walk(os.path.join(tribes, 'darkstar')):
        rel = os.path.relpath(dp, os.path.join(tribes, 'darkstar')).split(os.sep)
        if rel[0] in ('Tools', '3DMax') or 'obs' in rel or 'Unused' in rel:
            dn[:] = []; continue
        if os.path.basename(dp).lower() == 'inc': out.append(dp)
    out.append(os.path.join(tribes, 'program', 'inc'))
    out.append(os.path.join(tribes, 'darkstar', 'Dgfx', 'glide'))
    return sorted(out)

def gen_strings(tribes, out):
    """The Tribes `*.strings.h` headers (made by a Dynamix tool, not in the Tribes repository) from their `*.strings.cs` sources:
    `#define NAME (value)` per line. Written to OUT once per Tribes clone."""
    os.makedirs(out, exist_ok=True)
    pat = re.compile(r'^\s*([A-Za-z_]\w*)\s*=\s*(\d+)\s*[,;]')
    n = 0
    for src in sorted(glob.glob(os.path.join(tribes, '**', 'data', '*.strings.cs'), recursive=True)):
        name = os.path.basename(src)[:-3] + '.h'
        defs = []
        for line in open(src, encoding='latin-1'):
            m = pat.match(line.split('//', 1)[0])
            if m: defs.append('#define %s (%d)' % (m.group(1), int(m.group(2))))
        guard = '_%s_H_' % re.sub(r'\W', '_', name.upper()[:-2])
        open(os.path.join(out, name), 'w').write('// Generated by tools/sslib.py from %s\n\n#ifndef %s\n#define %s\n\n%s\n\n#endif\n'
                                                 % (os.path.relpath(src, PKG).replace(os.sep, '/'), guard, guard, '\n'.join(defs)))
        n += 1
    return n

def bc5_dir(bcc, given=None):
    """Windows path of the Borland install as the compiler sees it (for the math.h shim)."""
    if given: return given.rstrip('\\/')
    if os.name == 'nt' or re.match(r'^[A-Za-z]:\\', bcc): return os.path.dirname(os.path.dirname(os.path.abspath(bcc)))
    m = re.search(r'/drive_([a-z])/(.*)$', os.path.abspath(bcc))
    if m and bcc.lower().endswith('.exe'):
        return '%s:\\%s' % (m.group(1).upper(), '\\'.join(m.group(2).split('/')[:-2]))
    return 'C:\\BC5'

def bcc_command(bcc):
    """-> (argv prefix, env). On Windows the compiler runs directly; elsewhere a BCC32.EXE runs under Wine (WINEPREFIX taken from the
    path when it lies in a prefix's drive_c) and anything else (a wrapper script) runs as it is."""
    env = dict(os.environ)
    if os.name == 'nt' or not bcc.lower().endswith('.exe'): return [bcc], env
    env.setdefault('WINEDEBUG', '-all')
    m = re.search(r'^(.*)/drive_[a-z]/', os.path.abspath(bcc))
    if m and 'WINEPREFIX' not in os.environ: env['WINEPREFIX'] = m.group(1)
    return ['wine', bcc], env

def prepare(tribes, bcc, bc5=None):
    """build/shim_inc/math.h and build/gen_inc (once). -> [include dirs] in the pipeline's order."""
    shim = os.path.join(PKG, 'build', 'shim_inc'); os.makedirs(shim, exist_ok=True)
    text = open(os.path.join(PKG, 'tools', 'shim_inc', 'math.h')).read().replace('C:\\BC5', bc5_dir(bcc, bc5))
    p = os.path.join(shim, 'math.h')
    if not os.path.exists(p) or open(p).read() != text: open(p, 'w').write(text)
    gen = os.path.join(PKG, 'build', 'gen_inc')
    if not glob.glob(os.path.join(gen, '*.strings.h')): gen_strings(tribes, gen)
    return [shim, os.path.join(PKG, 'include'), gen] + tribes_inc_dirs(tribes)

def rel(p, cwd):
    try: return os.path.relpath(p, cwd)
    except ValueError: return os.path.abspath(p)                       # another drive (Windows)

def compile_cpp(src, objdir, bcc, tribes, bc5=None, flags=FLAGS):
    """Compile SRC the way the project (and Dynamix) did: from the folder above the source's folder, with the path `code\\NAME.cpp`
    (__FILE__ strings are stored in the object). -> (obj path or None, compiler log)."""
    src = os.path.abspath(src); os.makedirs(objdir, exist_ok=True)
    obj = os.path.join(objdir, os.path.basename(src).rsplit('.', 1)[0] + '.obj')
    if os.path.exists(obj): os.remove(obj)
    cwd = os.path.dirname(os.path.dirname(src)); sub = os.path.basename(os.path.dirname(src))
    arg = ('code' if sub.lower() == 'code' else sub) + '\\' + os.path.basename(src)
    inc = ';'.join(rel(p, cwd) for p in prepare(tribes, bcc, bc5))
    pre, env = bcc_command(bcc)
    cmd = pre + flags.split() + ['-I' + inc, '-c', '-n' + rel(objdir, cwd).replace('/', '\\'), arg]
    p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=600, env=env)
    log = (p.stdout + p.stderr).replace('\r', '')
    open(obj[:-4] + '.log', 'w').write(log)
    return (obj if os.path.exists(obj) else None), log

# ------------------------------------------------------------------------------------------------ comparing
def compare(cb, mask, ret):
    """-> (similarity %, exact, exact_calls). Fixup bytes are wildcards. exact_calls: equal except the rel32 targets of E8/E9
    calls/jumps that the compiler resolved inside the file (their distance depends on layout, not on code generation)."""
    ret = strip_pad(ret); cb = bytes(cb)
    while cb and cb[-1] in (0xCC, 0x90, 0x00) and (len(cb) - 1) not in mask: cb = cb[:-1]
    n = max(len(cb), len(ret))
    if n == 0: return 0.0, False, False
    m = min(len(cb), len(ret))
    diff = [i for i in range(m) if i not in mask and cb[i] != ret[i]]
    ex = len(cb) == len(ret) and not diff
    cov = set()
    for i in range(m - 4):
        if cb[i] in (0xE8, 0xE9) and cb[i] == ret[i]: cov.update(range(i + 1, i + 5))
    exc = len(cb) == len(ret) and all(d in cov for d in diff)
    return 100.0 * (m - len(diff)) / n, ex, exc

_MD = []
def md():
    if not _MD:
        try: import capstone
        except ImportError: sys.exit('capstone is missing: pip install capstone (SETUP.md)')
        m = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); m.detail = True; _MD.append(m)
    return _MD[0]

def disasm(b, base=0):
    """-> [(offset, text)]; an undecodable byte is skipped (capstone stops at it)"""
    out, o = [], 0
    while o < len(b):
        got = list(md().disasm(b[o:o + 16], base + o, 1))
        if not got: out.append((o, 'db %#x' % b[o])); o += 1; continue
        out.append((o, got[0].mnemonic + ' ' + got[0].op_str)); o += got[0].size
    return out

def first_diff(cb, mask, ret):
    m = min(len(cb), len(ret))
    cov = set()
    for i in range(m - 4):
        if cb[i] in (0xE8, 0xE9) and cb[i] == ret[i]: cov.update(range(i + 1, i + 5))
    d = next((i for i in range(m) if i not in mask and i not in cov and cb[i] != ret[i]), None)
    if d is None: return 'length: compiled %d B, retail %d B' % (len(cb), len(ret)) if len(cb) != len(ret) else ''
    z = bytes(0 if i in mask else x for i, x in enumerate(cb))
    def at(ins):
        k = max((j for j, (o, _) in enumerate(ins) if o <= d), default=None)
        return ins[k][1] if k is not None else '?'
    return '+%#x  compiled: %s   |   retail: %s' % (d, at(disasm(z)), at(disasm(ret)))

# ------------------------------------------------------------------------------------------------ placing and judging
def mangle_prefix(name):
    """Borland's mangled-name prefix of a C++ name: A::B::f -> @A@B@f$, a constructor $bctr, a destructor $bdtr; None for operators
    and templates."""
    parts = (name or '').split('::')
    if not name or any(not p or '<' in p or p.startswith('operator') or ' ' in p for p in parts): return None
    last = parts[-1]
    if last.startswith('~'): last = '$bdtr'
    elif len(parts) > 1 and last == parts[-2]: last = '$bctr'
    return '@' + '@'.join(parts[:-1] + [last]) + '$'

def place_and_judge(fs, entries, exe, lo, hi):
    """Give each compiled function a retail address, then a verdict. Placement, best first: (1) the symbol named in functions.json;
    (1b) the guessed name of an entry that has no symbol (one compiled function with that mangled prefix); (2) its bytes occur exactly once inside the run's range; (3) contiguity: right after (before) an exact function, at the same
    distance as in the object; (4) source order: between two placed functions (or the range ends) the unplaced ones take the
    functions.json entries of the gap in address order when the counts agree. Retail extent of a function: up to the next placed
    function of the file; else its functions.json size; else the compiled length."""
    bysym = {e['symbol']: e for e in entries if e.get('symbol')}
    byaddr = {int(e['addr'], 16): e for e in entries}
    used = set()
    for f in fs:
        e = bysym.get(f['sym'])
        if e: f['addr'], f['how'] = int(e['addr'], 16), 'symbol'; used.add(f['addr'])
    for e in entries:                                                 # (1b) the guessed name of an entry without a symbol
        pre = mangle_prefix(e.get('name', '')) if not e.get('symbol') and e.get('kind', 'function') == 'function' else None
        a = int(e['addr'], 16)
        if not pre or a in used: continue
        c = [f for f in fs if 'addr' not in f and f['sym'].startswith(pre)]
        if len(c) == 1: c[0]['addr'], c[0]['how'] = a, 'name'; used.add(a)
    span = exe.read(lo, hi - lo)
    for f in fs:
        if 'addr' in f or len(f['cb']) < 6: continue
        pat = b''.join(b'.' if i in f['mask'] else re.escape(f['cb'][i:i + 1]) for i in range(len(f['cb'])))
        h = [lo + x.start() for x in re.finditer(b'(?=' + pat + b')', span, re.S)]
        h = [a for a in h if a not in used]
        if len(h) == 1: f['addr'], f['how'] = h[0], 'bytes'; used.add(h[0])

    def judge(k):
        f = fs[k]; nxt = fs[k + 1] if k + 1 < len(fs) else None
        if 'addr' not in f: f.update(verdict='UNPLACED', pct=0.0, rsize=0, n=0); return
        if nxt is not None and 'addr' in nxt and 0 < nxt['addr'] - f['addr'] < 0x10000: n = nxt['addr'] - f['addr']
        elif f['addr'] in byaddr and byaddr[f['addr']].get('size'): n = int(byaddr[f['addr']]['size'])
        elif nxt is not None: n = nxt['off'] - f['off']
        else: n = (len(f['cb']) + 3) & ~3
        pct, ex, exc = compare(f['cb'], f['mask'], exe.read(f['addr'], n))
        f.update(pct=pct, n=n, rsize=len(strip_pad(exe.read(f['addr'], n))), verdict='EXACT' if ex else 'CALLS' if exc else 'DIFF')

    for _ in range(len(fs) + 2):
        for k in range(len(fs)): judge(k)
        grew = False
        for k in range(len(fs) - 1):
            f, g = fs[k], fs[k + 1]
            if f.get('verdict') in ('EXACT', 'CALLS') and 'addr' not in g:
                a = f['addr'] + g['off'] - f['off']
                if lo <= a < hi: g['addr'], g['how'] = a, 'next'; used.add(a); grew = True
            if g.get('verdict') in ('EXACT', 'CALLS') and 'addr' not in f:
                a = g['addr'] - (g['off'] - f['off'])
                if lo <= a < hi and compare(f['cb'], f['mask'], exe.read(a, g['off'] - f['off']))[0] > 50:
                    f['addr'], f['how'] = a, 'prev'; used.add(a); grew = True
        if not grew:                                                  # (4) source order inside the gaps
            idx = [k for k, f in enumerate(fs) if 'addr' in f]
            for a_, b_ in zip([-1] + idx, idx + [len(fs)]):
                gap = list(range(a_ + 1, b_))
                if not gap: continue
                glo = fs[a_]['addr'] + 1 if a_ >= 0 else lo
                ghi = fs[b_]['addr'] if b_ < len(fs) else hi
                free = sorted(a for a, e in byaddr.items() if glo <= a < ghi and a not in used and e.get('kind', 'function') == 'function')
                if len(free) == len(gap):
                    for k, a in zip(gap, free): fs[k]['addr'], fs[k]['how'] = a, 'order'; used.add(a); grew = True
        if not grew: break
    return fs

# ------------------------------------------------------------------------------------------------ the aligned diff (--diff)
SLOT = re.compile(r'\[(ebp|esp)(?: ([-+]) (0x[0-9a-f]+|\d+))?\]')

def dis_full(b, base, fixups=(), rawb=None, off=0):
    """-> [(address, mnemonic, operands, has_fixup)]; a switch jump table after `jmp [reg*4+table]` is one `jumptable` line."""
    out, o = [], 0
    while o < len(b):
        got = list(md().disasm(b[o:o + 16], base + o, 1))
        if not got: out.append((base + o, '(bad)', 'db %#x' % b[o], False)); o += 1; continue
        i = got[0]; o += i.size
        fx = [x - (i.address - base) for x in fixups if i.address - base <= x < i.address - base + i.size]
        if fx:
            kind = set()
            try:
                dend = i.imm_offset if i.imm_offset > i.disp_offset else i.disp_offset + 4
                if i.disp_offset and any(i.disp_offset <= x < dend for x in fx): kind.add('disp')
                if i.imm_offset and any(i.imm_offset <= x < i.imm_offset + 4 for x in fx): kind.add('imm')
            except Exception: pass
            fx = kind or True
        out.append((i.address, i.mnemonic, i.op_str, fx or False))
        if i.mnemonic == 'jmp' and re.search(r'\[e..\*4', i.op_str):
            n, tg = 0, []
            while o + 4 * n + 4 <= len(b):
                k = o + 4 * n
                if rawb is not None:
                    if not all(x in fixups for x in range(k, k + 4)): break
                    tg.append(int.from_bytes(rawb[k:k + 4], 'little') - off)
                else:
                    v = int.from_bytes(b[k:k + 4], 'little')
                    if not base <= v < base + len(b): break
                    tg.append(v - base)
                n += 1
            if n:
                order = {v: r for r, v in enumerate(sorted(set(tg)))}
                out.append((base + o, 'jumptable', '%d entries %s' % (n, ''.join(chr(97 + order[v] % 26) for v in tg)), False)); o += 4 * n
    return out

def norm(m, ops, fx, structural):
    if m == 'jumptable': return m + ' ' + ops
    if m.startswith('j') or m == 'call': return m + ' L'
    if structural:
        ops = SLOT.sub(lambda x: x.group() if x.group(1) == 'ebp' and x.group(2) != '-' else '[SLOT]', ops)
        if m in ('add', 'sub') and ops.startswith('esp,'): ops = 'esp, FRAME'
    if structural > 1:
        ops = re.sub(r'\be(?:[abcd]x|[sd]i|bp)\b', 'R', ops); ops = re.sub(r'\b[abcd][lh]\b', 'r8', ops)
        ops = re.sub(r'\b(?:[abcd]x|[sd]i)\b', 'r16', ops)
    if fx:
        if isinstance(fx, set) and fx == {'disp'}:
            def _d(b_):
                t_ = re.sub(r'(?<!\*)\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', b_.group())
                return t_ if 'A' in t_ else t_[:-1] + ' + A]'
            return m + ' ' + re.sub(r'\[[^\]]*\]', _d, ops)
        if isinstance(fx, set) and fx == {'imm'}:
            parts = re.split(r'(\[[^\]]*\])', ops)
            return m + ' ' + ''.join(p_ if p_.startswith('[') else re.sub(r'\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', p_) for p_ in parts)
        return m + ' ' + re.sub(r'\b(0x[0-9a-f]+|\d+)\b(?!\s*\*)', 'A', ops)
    return m + ' ' + re.sub(r'0x[0-9a-f]{6,}', lambda x: 'A' if int(x.group(), 16) >= 0x400000 else x.group(), ops)

def aligned_diff(f, exe, structural=0, ctx=2, slots=False):
    """Compiled | retail disassembly of one function, aligned on normalised text (addresses and branch targets replaced; -s also stack
    slots and the frame size; -S also register names); prints only the hunks that differ. slots=True: the stack-slot table instead."""
    cb = strip_pad(bytes(0 if i in f['mask'] else x for i, x in enumerate(f['raw'])))
    ret = strip_pad(exe.read(f['addr'], f['n']))
    A, B = dis_full(cb, 0, f['mask'], f['raw'], f['off']), dis_full(ret, f['addr'])
    na = [norm(t[1], t[2], t[3], structural) for t in A]; nb = [norm(t[1], t[2], t[3], structural) for t in B]
    sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
    print('%s  compiled %d B (%d insns) | retail %x, %d B (%d insns)  similarity %.1f%%' % (f['sym'], len(cb), len(A), f['addr'], len(ret), len(B), 100 * sm.ratio()))
    if slots:
        def slot_list(ops):
            return [(m.group(1), -int(m.group(3), 0) if m.group(2) == '-' else int(m.group(3) or '0', 0))
                    for m in SLOT.finditer(ops) if not (m.group(1) == 'ebp' and m.group(2) != '-')]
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
        return
    groups = list(sm.get_grouped_opcodes(ctx))
    if not groups: print('identical after normalisation'); return
    fmt = lambda t: ' ' * 45 if not t else '%5x  %-38s' % (t[0], (t[1] + ' ' + t[2])[:38])
    for g in groups:
        print('@@')
        for tag, i1, i2, j1, j2 in g:
            mark = ' ' if tag == 'equal' else '!' if tag == 'replace' else '-' if tag == 'delete' else '+'
            for k in range(max(i2 - i1, j2 - j1)):
                a = A[i1 + k] if i1 + k < i2 else None; b = B[j1 + k] if j1 + k < j2 else None
                print('%s %s | %s' % (mark, fmt(a), fmt(b).rstrip()))
