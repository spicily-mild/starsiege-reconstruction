#!/usr/bin/env python3
"""Recover functions, call graph and string/constant references from a
Borland-linked Win32 PE, using only the stdlib plus an objdump listing.

usage: python3 -I analyze_binary.py <exe> <objdump_intel_listing> <outdir>

Outputs (in outdir):
  functions.csv   start,end,size,n_insn,n_callers,n_callees,start_reason
  calls.csv       caller,callee
  strrefs.csv     func,insn_addr,str_addr,string
  datarefs.csv    func,insn_addr,target (non-string .data refs, e.g. float consts)
  vtables.csv     table_addr,index,func   (runs of .data pointers into .text)
All results are heuristic: linear-sweep disassembly can mis-decode data in .text.
"""
import sys, struct, re, csv, os, collections

exe, asm_path, outdir = sys.argv[1:4]
os.makedirs(outdir, exist_ok=True)
d = open(exe, 'rb').read()

# ---------- PE parsing ----------
pe = struct.unpack_from('<I', d, 0x3c)[0]
nsec = struct.unpack_from('<H', d, pe + 6)[0]
optsz = struct.unpack_from('<H', d, pe + 20)[0]
opt = pe + 24
base = struct.unpack_from('<I', d, opt + 28)[0]
ddir = opt + 96
reloc_rva, reloc_sz = struct.unpack_from('<II', d, ddir + 5 * 8)
secs = []
for i in range(nsec):
    o = opt + optsz + i * 40
    name = d[o:o + 8].rstrip(b'\0').decode()
    vsz, va, rsz, roff = struct.unpack_from('<IIII', d, o + 8)
    secs.append((name, base + va, max(vsz, rsz), roff, rsz))

def sec_of(va):
    for s in secs:
        if s[1] <= va < s[1] + s[2]:
            return s
    return None

def read(va, n):
    s = sec_of(va)
    if not s: return None
    off = va - s[1]
    if off + n > s[4]: return None
    return d[s[3] + off: s[3] + off + n]

def u32(va):
    b = read(va, 4)
    return struct.unpack('<I', b)[0] if b else None

text = next(s for s in secs if s[0] == '.text')
TLO, THI = text[1], text[1] + text[4]
def in_text(a): return TLO <= a < THI

# relocations -> absolute pointer sites
relocs = []
s = sec_of(base + reloc_rva); p = s[3] + (base + reloc_rva - s[1]); end = p + reloc_sz
while p < end:
    page, size = struct.unpack_from('<II', d, p)
    if size == 0: break
    for k in range((size - 8) // 2):
        e = struct.unpack_from('<H', d, p + 8 + 2 * k)[0]
        if e >> 12 == 3:
            relocs.append(base + page + (e & 0xfff))
    p += size
reloc_set = set(relocs)

def cstring(va):
    s = sec_of(va)
    if not s or s[0] in ('.text', '.reloc', '.idata'): return None
    b = read(va, 1)
    out = bytearray()
    while b and b != b'\0' and len(out) < 400:
        c = b[0]
        if 1 <= c < 127: out.append(c)   # control bytes allowed (IRC CTCP \x01, colour codes)
        else: return None
        va += 1; b = read(va, 1)
    if b != b'\0' or len(out) < 3: return None
    t = out.decode()
    if sum(ch.isalpha() for ch in t) < 2: return None
    return t

# ---------- disassembly ----------
line_re = re.compile(r'^\s*([0-9a-f]+):\s+(.*)$')
insns = []  # (addr, text)
for ln in open(asm_path, errors='replace'):
    m = line_re.match(ln)
    if m:
        insns.append((int(m.group(1), 16), m.group(2).strip()))
addrs = [a for a, _ in insns]
idx_of = {a: i for i, a in enumerate(addrs)}

call_re = re.compile(r'^call\s+0x([0-9a-f]+)$')
jmp_re = re.compile(r'^jmp\s+0x([0-9a-f]+)$')
imm_re = re.compile(r'0x([0-9a-f]{6,8})\b')

starts = {}  # addr -> reason
call_edges = []
for a, t in insns:
    m = call_re.match(t)
    if m:
        tgt = int(m.group(1), 16)
        if in_text(tgt) and tgt in idx_of:
            starts.setdefault(tgt, 'call')
            call_edges.append((a, tgt))

# pointers from non-.text sections into .text (vtables, callbacks, ctor tables)
ptr_sites = []
for r in relocs:
    v = u32(r)
    if v is None: continue
    if not in_text(r) and in_text(v) and v in idx_of:
        ptr_sites.append((r, v))
        starts.setdefault(v, 'dataptr')

# prologue after a terminator / padding
for i in range(1, len(insns) - 1):
    a, t = insns[i]
    if t == 'push   ebp' and insns[i + 1][1] == 'mov    ebp,esp':
        prev = insns[i - 1][1]
        if prev.startswith(('ret', 'jmp', 'int3', 'nop', 'xchg', 'lea    esi,[esi', 'mov    eax,eax')) or prev == '(bad)':
            starts.setdefault(a, 'prologue')

starts.setdefault(TLO, 'entry')
names = {}
if len(sys.argv) > 4:  # authoritative boundaries from the IDA function list
    discovered = dict(starts)
    starts = {}
    for r in csv.DictReader(open(sys.argv[4])):
        a = int(r['start'], 16); names[a] = r['name']
        starts[a] = 'list+' + discovered[a] if a in discovered else 'list'
    extra = sorted(set(discovered) - set(starts))
    with open(os.path.join(outdir, 'extra_starts.csv'), 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['addr', 'reason'])
        for a in extra: w.writerow([f'{a:#x}', discovered[a]])
    print('discovered starts not in list:', len(extra))
S = sorted(starts)
func_of_cache = {}
import bisect
def func_of(a):
    i = bisect.bisect_right(S, a) - 1
    return S[i] if i >= 0 else None

# ---------- per-function facts ----------
callers = collections.defaultdict(set); callees = collections.defaultdict(set)
for site, tgt in call_edges:
    f = func_of(site)
    callees[f].add(tgt); callers[tgt].add(f)

strrefs, datarefs = [], []
ninsn = collections.Counter()
for a, t in insns:
    f = func_of(a); ninsn[f] += 1
    if t.startswith(('call', 'j')): continue
    for m in imm_re.finditer(t):
        v = int(m.group(1), 16)
        sc = sec_of(v)
        if not sc or sc[0] == '.text': continue
        # require the immediate to be relocated (true absolute address), within insn bytes
        nxt = addrs[idx_of[a] + 1] if idx_of[a] + 1 < len(addrs) else a + 16
        if not any(x in reloc_set for x in range(a, nxt)): continue
        st = cstring(v)
        if st is not None: strrefs.append((f, a, v, st))
        else: datarefs.append((f, a, v))

with open(os.path.join(outdir, 'functions.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['start', 'end', 'size', 'n_insn', 'n_callers', 'n_callees', 'start_reason', 'name'])
    for i, a in enumerate(S):
        e = S[i + 1] if i + 1 < len(S) else THI
        w.writerow([f'{a:#x}', f'{e:#x}', e - a, ninsn[a], len(callers[a]), len(callees[a]), starts[a], names.get(a, '')])
with open(os.path.join(outdir, 'calls.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['caller', 'callee'])
    for f in sorted(callees):
        for c in sorted(callees[f]): w.writerow([f'{f:#x}', f'{c:#x}'])
with open(os.path.join(outdir, 'strrefs.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['func', 'insn', 'str_addr', 'string'])
    for r in strrefs: w.writerow([f'{r[0]:#x}', f'{r[1]:#x}', f'{r[2]:#x}', r[3]])
with open(os.path.join(outdir, 'datarefs.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['func', 'insn', 'target'])
    for r in datarefs: w.writerow([f'{r[0]:#x}', f'{r[1]:#x}', f'{r[2]:#x}'])

# vtables: runs of >=3 consecutive 4-byte data pointers into .text
ps = dict(ptr_sites)
seen = set(); vt = []
for r in sorted(ps):
    if r in seen or (r - 4) in ps: continue
    run = []; x = r
    while x in ps: run.append(ps[x]); seen.add(x); x += 4
    if len(run) >= 3: vt.append((r, run))
with open(os.path.join(outdir, 'vtables.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['table', 'index', 'func'])
    for r, run in vt:
        for i, f in enumerate(run): w.writerow([f'{r:#x}', i, f'{f:#x}'])

print('sections', [(s[0], hex(s[1]), hex(s[2])) for s in secs])
print('relocs', len(relocs), 'insns', len(insns))
print('functions', len(S), collections.Counter(starts.values()))
print('call edges', len(call_edges), 'strrefs', len(strrefs), 'datarefs', len(datarefs), 'tables', len(vt))
