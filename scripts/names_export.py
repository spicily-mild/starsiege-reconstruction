"""Names export: every retail 1.000 function and RTTI class with its name, where the name comes from, and its match state, as one
plain HTML page in the form of the IDA function list we started from (Function name, Start, Length in hex; sub_XXXXXX when unnamed; owner
2026-11-25: "Just list the functions, like the IDA html we had. Just that. But dark mode": the color-scheme meta, no CSS, no script) plus CSV. For people outside the project (owner, 2026-11-25: "export what
you have already for others to see ... the function names, class names, kind of like the ida html file export ... with a count").
Owner's answers the same day: a local file (not a hosted page), the Tribes-derived names included and marked, a copy to the archive
through the exchange. No code, no recon comments, no file names of recon/: names, addresses, sizes, states only.

usage: python3 -I scripts/names_export.py [OUTDIR=docs/names_export]
  -> OUTDIR/functions.html, classes.html (the same form: Class name, Size in hex, Starsiege-only, First seen (the earliest build we hold that has it); owner 2026-11-25), tables/names_export_retail.csv, tables/names_export_classes_retail.csv
Reads tables/function_names_retail.csv (names, method, confidence), tables/match_status.csv (state), tables/rtti_classes_retail.csv.
Gate (tools rule): the counts it prints are checked against status_update.py's figures (functions matching/functional/lib/unstarted)
and the named count against a direct count of function_names_retail.csv; 2026-11-25: equal (8441/68/701/5679; 14889 functions)."""
import csv, collections, html, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = lambda n: os.path.join(ROOT, 'tables', n)
PLACEHOLDER = re.compile(r'(^|::)(sub_|FUN_|fun_|unk_?|thunk_)[0-9a-fA-F]{5,}|^[0-9a-fA-Fx]+$')

# provenance groups (the method column of function_names_retail.csv)
GROUPS = [
    ('tribes', 'Tribes', 'compiled from the Tribes (Darkstar engine) source to the same bytes as retail: the name of the shared engine code'),
    ('carried', '1.004 analysis', 'named in the earlier 1.004 analysis (verified there), carried to 1.000 by matching the function'),
    ('vtable', 'vtable', 'the class is certain (its vtable in the exe); the method name comes from the same slot in a related class'),
    ('recon', 'reconstruction', 'the name in the reconstruction\'s own C++ (the function may or may not be rebuilt yet, see its state); member names of Starsiege-only classes are often guesses'),
    ('guess', 'guess', 'inferred from strings, call order or what the code does'),
    ('none', 'none', 'no name yet (the address only)'),
]
def group(method, name):
    if not name or PLACEHOLDER.search(name): return 'none'
    if method.startswith('tribes:'): return 'tribes'
    if method == 'carried:verified': return 'carried'
    if method.startswith('carried:vtable'): return 'vtable'
    if method.startswith(('recon:exact', 'recon:relink', 'recon:functional')): return 'recon'
    return 'guess'

STATES = [('matching', 'rebuilt byte for byte'), ('functional', 'rebuilt, same behaviour, bytes differ'),
          ('lib', 'Borland runtime library (linked from the original .lib)'), ('unstarted', 'not rebuilt yet')]

def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'docs', 'names_export')
    names = {r['addr']: r for r in csv.DictReader(open(T('function_names_retail.csv'), newline=''))}
    status = {r['addr']: r for r in csv.DictReader(open(T('match_status.csv'), newline=''))}
    rows = []
    for a, st in status.items():
        n = names.get(a, {})
        nm = n.get('best_name', '') or ''
        g = group(n.get('method', '') or '', nm)
        rows.append({'addr': a, 'size': int(st['size'] or 0), 'name': nm if g != 'none' else '', 'source': g,
                     'confidence': n.get('confidence', '') if g not in ('none',) else '', 'state': st['status']})
    rows.sort(key=lambda r: int(r['addr'], 16))
    # rtti_classes_retail.csv also holds 30+21 false finds (sizes in the millions or more, names like 'k', 'Z\n'; class_first_build.csv
    # inherited them), 1 of size 0, and type entries that are not classes (arrays: mask 1024, pointers: mask 16). Classes: mask 3 or 1 and
    # 0 < size < 1 MB (checked 2026-11-25 by listing every dropped row: all junk or non-class; Navigation, 639,184 B, is real and kept).
    classes = [c for c in csv.DictReader(open(T('rtti_classes_retail.csv'), newline=''))
               if c['kind'] == 'class']   # the rule above, written into the table's column kind (class/type/false) 2026-11-25
    fb = {r['class']: r for r in csv.DictReader(open(T('class_first_build.csv'), newline=''))}
    per = collections.defaultdict(lambda: collections.Counter())
    for r in rows:
        if '::' in r['name']:
            c = r['name'].rsplit('::', 1)[0]
            per[c]['funcs'] += 1; per[c][r['state']] += 1; per[c]['bytes'] += r['size']
            if r['state'] == 'matching': per[c]['mbytes'] += r['size']
    crow = []
    for c in classes:
        p = per.get(c['name'], {})
        b = fb.get(c['name'], {})
        crow.append({'name': c['name'], 'size': int(c['size'] or 0), 'bases': c['bases'].replace('@0', ''), 'starsiege_only': 'yes' if b.get('starsiege_only') == 'yes' else 'no',
                     'first_seen': b.get('first_build', ''), 'funcs': p.get('funcs', 0),
                     'matching': p.get('matching', 0), 'bytes': p.get('bytes', 0), 'mbytes': p.get('mbytes', 0)})
    # counts
    n = len(rows); sc = collections.Counter(r['state'] for r in rows); gc = collections.Counter(r['source'] for r in rows)
    named = n - gc['none']; game = [r for r in rows if r['state'] != 'lib']
    gbytes = sum(r['size'] for r in game); mbytes = sum(r['size'] for r in game if r['state'] == 'matching')
    cl_with = sum(1 for c in crow if c['funcs'])
    figures = {'functions': n, 'named': named, 'states': dict(sc), 'sources': dict(gc), 'game_bytes': gbytes, 'matching_bytes': mbytes,
               'classes': len(crow), 'classes_with_named_functions': cl_with}
    print('functions %d, named %d (%.1f%%); states %s; sources %s' % (n, named, 100.0 * named / n, dict(sc), dict(gc)))
    print('function bytes outside the libraries %d, matching %d (%.1f%%); classes %d, %d with named functions' %
          (gbytes, mbytes, 100.0 * mbytes / gbytes, len(crow), cl_with))
    with open(T('names_export_retail.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['addr', 'size', 'name', 'source', 'confidence', 'state'], lineterminator='\n'); w.writeheader(); w.writerows(rows)
    with open(T('names_export_classes_retail.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['name', 'size', 'bases', 'starsiege_only', 'first_seen', 'funcs', 'matching', 'bytes', 'mbytes'], lineterminator='\n'); w.writeheader(); w.writerows(crow)
    os.makedirs(out, exist_ok=True)
    E = html.escape
    tr = ''.join('<tr><td>%s</td><td>%X</td><td>%X</td></tr>\n' % (E(r['name']) or 'sub_%X' % int(r['addr'], 16), int(r['addr'], 16), r['size'])
                 for r in rows)
    t = ('<!DOCTYPE html>\n<html>\n<head>\n<meta charset="utf-8">\n<meta name="color-scheme" content="light dark">\n'
         '<title>Starsiege 1.000 functions</title>\n</head>\n<body>\n<table>\n'
         '<tr><th>Function name</th><th>Start</th><th>Length</th></tr>\n%s</table>\n</body>\n</html>\n') % tr
    p = os.path.join(out, 'functions.html'); open(p, 'w', encoding='utf-8').write(t)
    print('wrote %s (%d B)' % (os.path.relpath(p, ROOT), len(t)))
    tr = ''.join('<tr><td>%s</td><td>%X</td><td>%s</td><td>%s</td></tr>\n' % (E(c['name']), c['size'], c['starsiege_only'], E(c['first_seen']))
                 for c in sorted(crow, key=lambda c: c['name'].lower()))
    t = ('<!DOCTYPE html>\n<html>\n<head>\n<meta charset="utf-8">\n<meta name="color-scheme" content="light dark">\n'
         '<title>Starsiege 1.000 classes</title>\n</head>\n<body>\n<table>\n'
         '<tr><th>Class name</th><th>Size</th><th>Starsiege-only</th><th>First seen</th></tr>\n%s</table>\n</body>\n</html>\n') % tr
    p = os.path.join(out, 'classes.html'); open(p, 'w', encoding='utf-8').write(t)
    print('wrote %s (%d B)' % (os.path.relpath(p, ROOT), len(t)))

if __name__ == '__main__':
    main()
