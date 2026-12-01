"""Member offsets and size of a class as our toolchain lays it out (bcc32 5.2, the project flags), from its header.

usage: .venv/bin/python -I scripts/class_layout.py HEADER CLASS [--pre H1,H2,...] [--members a,b,c] [--range 0xLO-0xHI]
  HEADER     path of the header that defines CLASS (recon/include/... for a 1999 version, tribes/... for the Tribes one)
  CLASS      class name; TS::Camera and Outer::Inner work (the body is found by the last name: it must be unique in HEADER)
  --pre      headers to include first, as a source file would (default: simBase.h). Find them in the recon file that uses the class.
  --members  only these data members (default: every non-static data member declared at the class's own level, in order)
  --range    only print members whose offset is in this range (the full size is always printed)

How: copies HEADER with every `private:`/`protected:` made `public:` to work/layout/code/, writes a TU whose `_DATA` is an array of
`offsetof(CLASS, member)` values plus `sizeof(CLASS)`, compiles it with calibrate.compile_at and reads the array back. The copy is
included by path, so headers that include HEADER by name still get the real one: put HEADER's includers in --pre only if needed.

Use with `scripts/offset_pairs.py` (where our offsets and retail's part) and `scripts/class_history.py` (retail size per build):
the first member whose offset moves names the member the 1999 class lacks or has extra (thirteenth session: SimTed had no
mouseProcessAction and no drawNeighbors; LSMapper ended at flags, 1,180 B)."""
import os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

def class_body(text, cls):
    # a `// ...` comment between the name and `{` may hold a ';' (2026-11-28: `struct ScanXEntry   // 0x2c B (reader ...); names ...`
    # was "not found"): a line comment is skipped as a whole
    m = re.search(r'\b(class|struct)\s+(?:DLLAPI\s+)?%s\b(?:[^;{/]|/(?!/)|//[^\n]*)*\{' % re.escape(cls), text)
    if not m: sys.exit('class %s not found' % cls)
    i = m.end(); depth = 1; j = i
    while depth and j < len(text):
        depth += {'{': 1, '}': -1}.get(text[j], 0); j += 1
    return text[i:j - 1]

def members(body):
    """data members declared at depth 0 of the class body, in order (comma lists handled)"""
    body = re.sub(r'//[^\n]*', '', body); body = re.sub(r'/\*.*?\*/', '', body, flags=re.S)
    flat = []; depth = 0; cur = ''
    for ch in body:
        if ch == '{':
            depth += 1
            if depth == 1: cur = ''          # a nested type or an inline body: drop what precedes it at this level
            continue
        if ch == '}':
            depth -= 1
            if depth == 0: cur = ''
            continue
        if depth: continue
        if ch == ';': flat.append(cur.strip()); cur = ''
        else: cur += ch
    out = []
    for d in flat:
        d = re.sub(r'^\s*(public|private|protected)\s*:', '', d).strip()
        d = re.sub(r'\b(public|private|protected)\s*:', '', d).strip()
        if not d or '(' in d or re.match(r'(static|typedef|friend|enum|class|struct|union|using|virtual|#)\b', d): continue
        if '#define' in d: continue
        d = re.sub(r'<[^<>]*(<[^<>]*>[^<>]*)*>', '', d)                 # template arguments may hold commas
        parts = d.split(',')
        first = re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?::\s*\d+)?\s*$', parts[0])
        if first: out.append(first[-1])
        for p in parts[1:]:
            n = re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*$', p)
            if n: out.append(n[-1])
    return out

def main():
    a = sys.argv[1:]
    if len(a) < 2: sys.exit(__doc__)
    pre = ['simBase.h']; only = None; rng = None
    if '--pre' in a: k = a.index('--pre'); pre = [x for x in a[k + 1].split(',') if x]; del a[k:k + 2]
    if '--members' in a: k = a.index('--members'); only = a[k + 1].split(','); del a[k:k + 2]
    if '--range' in a: k = a.index('--range'); lo, hi = (int(x, 16) for x in a[k + 1].split('-')); rng = (lo, hi); del a[k:k + 2]
    header, cls = a[0], a[1]
    text = open(header, encoding='latin-1').read()
    mem = only or members(class_body(text, cls.split('::')[-1]))   # TS::Camera / Outer::Inner: the body is found by its own name
    work = ROOT + '/work/layout'; os.makedirs(work + '/code', exist_ok=True)
    pub = re.sub(r'\b(private|protected)\s*:', 'public:', text)
    # a `class` body opens private: make that public too (2026-11-30: BitStream's first members were "not accessible")
    pub = re.sub(r'(\bclass\s+(?:DLLAPI\s+)?\w+\b(?:[^;{/(]|/(?!/)|//[^\n]*)*\{)', r'\1 public:', pub)
    hname = 'L_' + os.path.basename(header)
    open(work + '/code/' + hname, 'w', encoding='latin-1').write(pub)
    src = '#include <stddef.h>\n' + ''.join('#include "%s"\n' % h for h in pre) + '#include "code\\\\%s"\n' % hname
    src += 'unsigned layout_offs[] = {\n' + ''.join('  offsetof(%s, %s),\n' % (cls, m) for m in mem) + '  sizeof(%s) };\n' % cls
    open(work + '/code/layout.cpp', 'w').write(src)
    obj = c.compile_at(work + '/code/layout.cpp', work + '/o', c.BASE)
    if not obj:
        log = open(work + '/o/layout.log').read()
        sys.exit('compile failed (members guessed: %s)\n%s' % (', '.join(mem), log[-1500:]))
    pubs, segs, fix, names = c.parse_omf(obj)
    si, off = pubs['_layout_offs']                                      # _DATA may start with header literals
    vals = struct.unpack_from('<%dI' % (len(mem) + 1), bytes(segs[si]), off)
    for m, v in zip(mem, vals):
        if rng is None or rng[0] <= v <= rng[1]: print('%#6x  %s' % (v, m))
    print('%#6x  sizeof(%s) = %d' % (vals[-1], cls, vals[-1]))

if __name__ == '__main__':
    main()
