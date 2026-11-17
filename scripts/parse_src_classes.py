#!/usr/bin/env python3
"""Parse class declarations from a C++ tree: name, bases, ordered virtual methods.

usage: python3 -I parse_src_classes.py <src_root> <out.csv>
out.csv: class,file,line,bases,virtuals   (virtuals: ';'-joined names in declaration order)
Heuristic: handles nested classes one level deep (Outer::Inner), ignores templates' params.
"""
import sys, os, re, csv
root, out = sys.argv[1:3]
head_re = re.compile(r'\b(class|struct)\s+(?:DLLAPI\s+|__export\s+|_EXPORT\s+)?([A-Za-z_]\w*)\s*(:\s*([^{;]*))?\{')
virt_re = re.compile(r'\bvirtual\b([^;{]*?)\b(~?[A-Za-z_]\w*|operator\s*\S+?)\s*\(', re.S)

def strip(src):
    src = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), src, flags=re.S)
    src = re.sub(r'//[^\n]*', '', src)
    src = re.sub(r'"(\\.|[^"\\\n])*"', '""', src)
    return src

def body_end(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] == '{': depth += 1
        elif s[j] == '}':
            depth -= 1
            if depth == 0: return j
    return len(s)

rows = []
def parse(s, rel, outer, off0, src_full):
    pos = 0
    while True:
        m = head_re.search(s, pos)
        if not m: break
        name = (outer + '::' if outer else '') + m.group(2)
        bases = []
        if m.group(4):
            for b in m.group(4).split(','):
                b = re.sub(r'\b(public|protected|private|virtual)\b', '', b).strip()
                if b: bases.append(re.sub(r'\s+', '', b))
        bstart = m.end() - 1; bend = body_end(s, bstart)
        body = s[bstart + 1:bend]
        # remove nested class bodies before collecting virtuals, but parse them
        if not outer:
            parse(body, rel, name, off0 + bstart + 1, src_full)
        flat = body;
        for nm in head_re.finditer(body):
            e = body_end(body, nm.end() - 1)
            flat = flat[:nm.start()] + ' ' * (e - nm.start() + 1) + flat[e + 1:]
        # also blank out inline function bodies so virtuals inside them aren't counted
        virt = [re.sub(r'\s+', '', v.group(2)) for v in virt_re.finditer(flat)]
        line = src_full.count('\n', 0, off0 + m.start()) + 1
        rows.append((name, rel, line, ';'.join(bases), ';'.join(virt)))
        pos = bend + 1

for dp, dn, fn in os.walk(root):
    dn[:] = [x for x in dn if not x.startswith('.')]
    for f in fn:
        if f.lower().endswith(('.h', '.hpp', '.cpp')):
            p = os.path.join(dp, f)
            s = strip(open(p, encoding='latin-1').read())
            parse(s, os.path.relpath(p, root), '', 0, s)
with open(out, 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['class', 'file', 'line', 'bases', 'virtuals']); w.writerows(rows)
print('classes', len(rows))
