"""Find reads of vehicle-definition fields (vehicle+0x204 -> definition) in the Ghidra export
and label them with definition_fields.csv. usage: defn_reads.py <ghidra_export_dir> <out_dir>"""
import re, os, sys, csv, collections
gx, out = sys.argv[1], sys.argv[2]
LAB = collections.defaultdict(dict)   # base -> off -> label
for r in csv.DictReader(open(os.path.join(out, 'definition_fields.csv'))):
    o = int(r['offset'], 16); lab = f"{r['command']}.{r['column_name'] or '?'}"
    LAB[r['base']].setdefault(o, lab)
KIND = {'Herc': 'esi+0x18', 'Tank': 'esi+0x1c', 'Flyer': 'esi+0x20'}
names = {}
for r in csv.DictReader(open(os.path.join(out, 'function_names_master.csv'))):
    names[int(r['addr'], 16)] = r['best_name']
HDR = re.compile(r'^// ==== (\S+) @ 0x([0-9A-Fa-f]+)')
direct = re.compile(r'\*\(int \*\)\((\w+) \+ 0x204\)\s*\+\s*(0x[0-9a-f]+|\d+)\)')
idx = re.compile(r'(\w+)\[0x81\]\s*\+\s*(0x[0-9a-f]+|\d+)\)')
assign = re.compile(r'(\w+) = \*\(int \*\)\(\w+ \+ 0x204\);|(\w+) = (\w+)\[0x81\];')
res = []
for fn in sorted(os.listdir(gx)):
    if not fn.endswith('.c'): continue
    cur = None; body = []
    def flush():
        if cur is None: return
        txt = '\n'.join(body); offs = []
        for m in direct.finditer(txt): offs.append(int(m.group(2), 0))
        for m in idx.finditer(txt): offs.append(int(m.group(2), 0))
        locs = {a or b for a, b, _ in assign.findall(txt)} - {''}
        for v in locs:
            for m in re.finditer(r'\b' + re.escape(v) + r' \+ (0x[0-9a-f]+|\d+)\)', txt): offs.append(int(m.group(1), 0))
        if offs: res.append((cur, offs))
    for line in open(os.path.join(gx, fn), errors='replace'):
        m = HDR.match(line)
        if m:
            flush(); cur = int(m.group(2), 16); body = []
        elif cur is not None: body.append(line.rstrip())
    flush()
w = csv.writer(open(os.path.join(out, 'definition_reads.csv'), 'w', newline=''))
w.writerow(['func', 'name', 'offset', 'count', 'herc_label', 'tank_label', 'flyer_label'])
for a, offs in res:
    for o, n in sorted(collections.Counter(offs).items()):
        w.writerow([hex(a), names.get(a, ''), hex(o), n] + [LAB[KIND[k]].get(o, '') for k in ('Herc', 'Tank', 'Flyer')])
print(len(res), 'functions read the definition')
