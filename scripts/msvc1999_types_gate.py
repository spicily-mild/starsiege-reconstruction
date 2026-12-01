#!/usr/bin/env python3
"""msvc1999_types_gate.py - gate of the June 1999 PDB types in Ghidra (scripts/msvc1999_ghidra_types.py + tools/ghidra_typed).

usage (repo root):  .venv/bin/python -I scripts/msvc1999_types_gate.py a [--tribes] [--csv OUT]   (a) PDB member offsets vs our headers
                    python3 -I scripts/msvc1999_types_gate.py b [TYPED_DIR] [UNTYPED_DIR]       (b) member names vs raw offsets in the export
(a) every imported RTTI class (role verified in ghidra/msvc1999_types.tsv) defined in a header of recon/include that a swapped file
    (tools/swaps.txt) includes, directly or through other headers: its own data members laid out by OUR toolchain
    (scripts/class_layout.py, bcc32) against the PDB's offsets, matched by member name. disagree = the June 1999 MSVC layout differs
    from the one byte-identical retail code uses (a 1999 difference or an MSVC/Borland layout difference: either is a finding).
    --tribes: also classes whose header is found only in the Tribes include dirs (calibrate.glob_inc; reported apart).
(b) the functions whose `this` was typed (F rows): per function, raw `+ 0x` offsets and `->` member accesses in the typed export
    against the untyped one (data/ghidra_export_retail).
Measured 2026-11-30 (docs/HARNESS.md "msvc1999 types in Ghidra"): (a) recon 25 classes: 10 agree, 2 disagree (TS::ShapeInstance real;
ShapeObjectInstance: a reference member, offsetof 0: artifact), 7 no own member, 6 compile failed; Tribes 113: 77 agree, 0 disagree.
(b) 1,247 functions: raw offsets 5,496 -> 1,801, member accesses 1 -> 7,395. Known limit: reference members read as offset 0.
"""
import csv, os, re, subprocess, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')

def types():
    T = {}; cur = None
    for l in open(ROOT + '/ghidra/msvc1999_types.tsv', encoding='utf-8'):
        p = l.rstrip('\n').split('\t')
        if p[0] == 'T': cur = p[2]; T[cur] = dict(kind=p[1], size=int(p[3]), role=p[4], pdb=p[5], mem=[])
        elif p[0] == 'M': T[cur]['mem'].append((int(p[1]), p[2], p[3]))
    return T

def includes_of_swapped():
    """header basenames (lower) reached from the swapped sources through #include (recon/include and Tribes inc dirs)."""
    import calibrate as c
    dirs = c.glob_inc(); seen = set(); todo = []
    for l in open(ROOT + '/tools/swaps.txt'):
        if l.strip() and not l.startswith('#'): todo.append(os.path.join(ROOT, l.split()[0]))
    where = {}
    for d in reversed(dirs):
        if os.path.isdir(d):
            for f in os.listdir(d): where[f.lower()] = os.path.join(d, f)
    files = set()
    while todo:
        f = todo.pop()
        if f in files or not os.path.exists(f): continue
        files.add(f)
        for m in re.finditer(r'#\s*include\s*[<"]([^>"]+)[>"]', open(f, encoding='latin-1').read()):
            h = os.path.basename(m.group(1).replace('\\', '/')).lower(); seen.add(h)
            if h in where: todo.append(where[h])
    return seen, dirs

def part_a(a):
    T = types(); seen, dirs = includes_of_swapped()
    rec = [d for d in dirs if d.endswith('recon/include')]; tri = [d for d in dirs if '/tribes/' in d]
    hdr_text = {}
    def find(nm, dl):
        short = nm.split('::')[-1]
        for d in dl:
            for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
                if not f.lower().endswith('.h') or f.lower() not in seen: continue
                p = os.path.join(d, f)
                if p not in hdr_text: hdr_text[p] = open(p, encoding='latin-1').read()
                if re.search(r'\b(class|struct)\s+(?:DLLAPI\s+)?%s\b(?:[^;{/(]|/(?!/)|//[^\n]*)*\{' % re.escape(short), hdr_text[p]): return p
        return None
    rows = []; tally = collections.Counter()
    for nm, t in T.items():
        if t['role'] != 'verified' or '<' in nm or t['kind'] != 'struct': continue
        h = find(nm, rec); src = 'recon'
        if not h and '--tribes' in a: h = find(nm, tri); src = 'tribes'
        if not h: continue
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/class_layout.py', h, nm], capture_output=True, text=True, cwd=ROOT)
        ours = {m.group(2): int(m.group(1), 16) for m in re.finditer(r'^\s*(0x[0-9a-f]+)\s+(\w+)\s*$', r.stdout, re.M)}
        sz = re.search(r'sizeof\(.*\) = (\d+)', r.stdout)
        if not sz:
            rows.append([nm, src, os.path.relpath(h, ROOT), t['pdb'], t['size'], '', 'compile failed', '', '', '']); tally[src, 'compile failed'] += 1; continue
        pdb = {n: o for o, n, s in t['mem'] if not n.startswith(('base_', '_vptr'))}
        pdb_bits = {x: o for o, n, s in t['mem'] if '|' in n for x in n.split('|')}; pdb.update(pdb_bits)
        agree = [n for n in ours if n in pdb and pdb[n] == ours[n]]
        dis = ['%s pdb %#x ours %#x' % (n, pdb[n], ours[n]) for n in ours if n in pdb and pdb[n] != ours[n]]
        only_ours = [n for n in ours if n not in pdb]; only_pdb = [n for n in pdb if n not in ours]
        verdict = 'disagree' if dis else 'agree' if agree else 'no common member'
        tally[src, verdict] += 1; tally[src, 'members agree'] += len(agree); tally[src, 'members disagree'] += len(dis)
        rows.append([nm, src, os.path.relpath(h, ROOT), t['pdb'], t['size'], sz.group(1), verdict, len(agree), '; '.join(dis), ' '.join(only_ours) + ' | ' + ' '.join(only_pdb)])
    for r in rows:
        print('%-36s %-6s %-5s ours %-5s %-16s agree %-3s %s%s' % (r[0][:36], r[1], r[4], r[5], r[6], r[7], r[8][:120], ('   only ours|pdb: ' + r[9][:100]) if r[9].strip(' |') else ''))
    print('classes: ' + ', '.join('%s %s %d' % (k[0], k[1], v) for k, v in sorted(tally.items())))
    if '--csv' in a:
        w = csv.writer(open(a[a.index('--csv') + 1], 'w', newline=''), lineterminator='\n')
        w.writerow(['class', 'header_from', 'header', 'pdb', 'size_retail', 'size_ours', 'verdict', 'members_agree', 'disagree', 'only_ours|only_pdb'])
        w.writerows(rows)

def funcs(d):
    out = {}
    for f in sorted(os.listdir(d)):
        if not f.startswith('ss_') or not f.endswith('.c'): continue
        for chunk in open(os.path.join(d, f), encoding='utf-8', errors='replace').read().split('\n// ==== ')[1:]:
            m = re.search(r' @ (0x[0-9A-F]+)', chunk.split('\n', 1)[0])
            if m: out[int(m.group(1), 16)] = chunk
    return out

def part_b(a):
    typed = a[1] if len(a) > 1 else ROOT + '/data/ghidra_export_retail_typed'
    plain = a[2] if len(a) > 2 else ROOT + '/data/ghidra_export_retail'
    F = [int(l.split('\t')[1], 16) for l in open(ROOT + '/ghidra/msvc1999_types.tsv') if l.startswith('F\t')]
    A, B = funcs(plain), funcs(typed); c = collections.Counter()
    raw = re.compile(r'\+ 0x[0-9a-f]+\)'); acc = re.compile(r'->[A-Za-z_]\w*')
    for f in F:
        if f not in A or f not in B: c['not in both exports'] += 1; continue
        c['compared'] += 1
        ra, rb = len(raw.findall(A[f])), len(raw.findall(B[f])); ma, mb = len(acc.findall(A[f])), len(acc.findall(B[f]))
        c['raw +0x before'] += ra; c['raw +0x after'] += rb; c['-> before'] += ma; c['-> after'] += mb
        if mb > ma: c['functions with more member names'] += 1
        if rb < ra: c['functions with fewer raw offsets'] += 1
        if ra and not rb: c['functions whose raw offsets all went'] += 1
        if ra or rb: c['functions with raw offsets before or after'] += 1
        if rb > ra: c['functions with MORE raw offsets'] += 1
    allA = sum(len(raw.findall(x)) for x in A.values()); allB = sum(len(raw.findall(x)) for x in B.values())
    print('typed-this functions: ' + ', '.join('%s %d' % kv for kv in c.items()))
    print('whole export: raw `+ 0x..)` offsets %d untyped -> %d typed; functions %d / %d' % (allA, allB, len(A), len(B)))

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] not in ('a', 'b'): sys.exit(__doc__)
    part_a(a) if a[0] == 'a' else part_b(a)
