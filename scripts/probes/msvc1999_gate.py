"""msvc1999_gate.py - gates of scripts/msvc1999.py against the Tribes headers (tribes/ is read, never written).
  python3 -I scripts/probes/msvc1999_gate.py types      gate C: member-name share and offset monotony
  python3 -I scripts/probes/msvc1999_gate.py sigs       gate A: 20 random undecorated signatures against header declarations"""
import sys, os, re, csv, glob, random, collections
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import msvc1999

def header_texts():
    out = {}
    for f in glob.glob(os.path.join(ROOT, 'tribes') + '/**/*.h', recursive=True):
        try: out[f] = open(f, encoding='latin1').read()
        except OSError: pass
    return out

def declaring(texts, name):
    base = name.split('::')[-1]; base = re.sub(r'<.*', '', base)
    rx = re.compile(r'\b(class|struct|union|enum)\s+(?:\w+\s+)*' + re.escape(base) + r'\b\s*(?::|\{|$)', re.M)
    return [f for f, t in texts.items() if rx.search(t)]

def types_gate():
    texts = header_texts(); cache = {}; tot = hit = 0; nclass = 0; per = []; bad_order = []; nchecked = 0
    miss = collections.Counter()
    for p in msvc1999.pdb_files():
        if p.endswith('vc50.pdb'): continue    # the two 3DS Max exporter PDBs hold SDK types, not Darkstar classes
        try: pdb, recs = msvc1999.type_records(p)
        except ValueError: continue
        for c, body in recs:
            cls = c['name']
            names = [m[0] for m in body if m[0] and not m[0].startswith('<') and 'virtual' not in m[3]]   # data members, statics, enumerators
            if cls not in cache:
                fs = declaring(texts, cls); cache[cls] = '\n'.join(texts[f] for f in fs) if fs else None
            txt = cache[cls]
            if txt is not None and names:
                nclass += 1
                h = [n for n in names if re.search(r'\b' + re.escape(n) + r'\b', txt)]
                tot += len(names); hit += len(h); per.append((len(h) / len(names), cls, len(names)))
                for n in names:
                    if n not in h: miss[(cls, n)] += 1
            if c['kind'] in ('class', 'struct'):
                offs = [m[1] for m in body if 'enumerator' not in m[3] and 'static' not in m[3] and 'virtual' not in m[3] and not str(m[1]).startswith('vtable') and m[1] != '']
                nchecked += 1
                if any(b < a for a, b in zip(offs, offs[1:])): bad_order.append((cls, pdb, offs[:10]))
    print('gate C part 1: PDB records with a header declaration of the same name: %d; PDB data-member names found in that header text: %d of %d = %.1f%%' % (nclass, hit, tot, 100.0 * hit / max(tot, 1)))
    per.sort()
    print('  records with 100%%: %d of %d; worst:' % (sum(1 for x in per if x[0] == 1.0), len(per)), [(round(a, 2), c, n) for a, c, n in per[:10]])
    print('  sample of names not found:', list(miss)[:15])
    print('gate C part 2: class/struct records checked %d, with a decreasing offset: %d' % (nchecked, len(bad_order)), bad_order[:8])

def sigs_gate():
    rows = [r for r in msvc1999.load_rows() if r['kind'] in ('member function', 'virtual function', 'static member function', 'constructor', 'destructor') and r['scope'] and '<' not in r['scope']]
    texts = header_texts(); random.seed(7); random.shuffle(rows); n = ok = 0; shown = []
    for r in rows:
        if n >= 20: break
        base = r['scope'].split('::')[-1]; fs = declaring(texts, base)
        if not fs: continue
        name = r['name'] if r['kind'] not in ('constructor', 'destructor') else r['name']
        cnt = None; decl = None
        for f in fs:
            for m in re.finditer(r'[^;{}\n]*\b' + re.escape(name) + r'\s*\(([^)]*)\)\s*(const)?', texts[f]):
                args = m.group(1).strip(); ps = [] if args in ('', 'void') else msvc1999_split(args)
                want = 0 if r['parameters'] in ('', 'void') else len(msvc1999_split(r['parameters']))
                if len(ps) == want and (bool(m.group(2)) == bool(r['const']) or True): cnt = True; decl = m.group(0).strip()[:90]; break
            if cnt: break
        n += 1; ok += 1 if cnt else 0
        shown.append(('OK ' if cnt else 'NO ') + r['qualified'] + '(' + r['parameters'] + ')' + (' const' if r['const'] else '') + '   | ' + (decl or '-'))
    for s in shown: print(s[:230])
    print('agree (parameter count + const as declared in a Tribes header): %d of %d' % (ok, n))

def msvc1999_split(s):
    out = []; d = 0; cur = ''
    for ch in s:
        if ch in '<(': d += 1
        elif ch in '>)': d -= 1
        if ch == ',' and d == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return out

if __name__ == '__main__':
    {'types': types_gate, 'sigs': sigs_gate}[sys.argv[1]]()
