"""sizeof() of classes as compiled now (calibrated flags; recon/include before the Tribes headers) next to the retail RTTI size.
usage: .venv/bin/python scripts/sizeof_probe.py HEADER[,HEADER...] CLASS [CLASS...]     e.g. simGuiTextWrap.h SimGui::Control SimGui::TextWrap
       .venv/bin/python scripts/sizeof_probe.py HEADER[,...] --members CLASS     offset of every data member of CLASS (from its header)
The probe is built in work/probe/ (git-ignored); retail/1.004 sizes come from tables/class_diff_retail_1004.csv."""
import sys, os, csv, struct
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
if len(sys.argv) < 3 or sys.argv[2:] == ['--members']: sys.exit(__doc__)
hdrs, classes = sys.argv[1].split(','), sys.argv[2:]
mem = None
if classes[0] == '--members':                                       # data members, read from the declaration in the headers
    import re, glob
    cls = classes[1]; short = cls.split('::')[-1]; body = None
    for h in hdrs:
        for p in [ROOT + '/recon/include/' + h] + glob.glob(ROOT + '/tribes/darkstar/*/[Ii]nc/' + h):
            if not os.path.exists(p): continue
            t = re.sub(r'//[^\n]*', '', open(p, errors='replace').read())
            m = re.search(r'class\s+(DLLAPI\s+)?%s\s*:[^{]*\{' % short, t) or re.search(r'class\s+(DLLAPI\s+)?%s\s*\{' % short, t)
            if m:
                i, dep = m.end(), 1; j = i
                while dep: dep += {'{': 1, '}': -1}.get(t[j], 0); j += 1
                body = t[i:j - 1]; break
        if body: break
    flat, dep = '', 0                                                 # drop nested bodies (inline functions, nested types)
    for ch in body:
        if ch == '{': dep += 1; flat += ';' if dep == 1 else ''; continue
        if ch == '}': dep -= 1; continue
        if dep == 0: flat += ch
    mem = []
    for st in flat.split(';'):
        st = re.sub(r'\b(public|private|protected)\s*:', '', st).strip()
        if not st or '(' in st or re.match(r'(static|typedef|friend|enum|using|class|struct|union)\b', st): continue
        for nm in re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^]]*\])?\s*(?:,|$)', st.split('=')[0]): mem.append(nm)
    classes = ['offsetof(%s, %s)' % (cls, m) for m in mem] + ['sizeof(%s)' % cls]
d = ROOT + '/work/probe/code'; os.makedirs(d, exist_ok=True)
src = d + '/probe.cpp'
open(src, 'w').write(('#include <stddef.h>\n#define private public\n#define protected public\n' if mem is not None else '') +
                     ''.join('#include <%s>\n' % h for h in hdrs) +
                     'int probe_sizes[] = {%s};\n' % ', '.join(k if '(' in k else 'sizeof(%s)' % k for k in classes))
obj = c.compile_at(src, ROOT + '/work/probe/out', c.SETS['base'])
if not obj: sys.exit(open(ROOT + '/work/probe/out/probe.log').read()[-2000:])
pubs, segs, fix, names = c.parse_omf(obj)
seg, off = pubs['_probe_sizes']
vals = struct.unpack('<%di' % len(classes), bytes(segs[seg][off:off + 4 * len(classes)]))
rt = {r['class']: r for r in csv.DictReader(open(ROOT + '/tables/class_diff_retail_1004.csv'))}
if mem is not None:
    for k, v in zip(classes, vals): print('%#6x  %s' % (v, k))
    sys.exit()
print('%-36s %8s %8s %8s' % ('class', 'compiled', 'retail', 'diff'))
for k, v in zip(classes, vals):
    r = rt.get(k, {}).get('size_retail', '')
    print('%-36s %8d %8s %8s' % (k, v, r, ('%+d' % (int(r) - v)) if r else ''))
