"""Names export: every retail 1.000 function and RTTI class with its name, where the name comes from, and its match state, as plain
HTML pages (index with the counts and key, functions, classes; no CSS or script; dark mode by the color-scheme meta only, owner 2026-11-25: "motherfuckingwebsite.com as a template") plus CSV. For people outside the project (owner, 2026-11-25: "export what
you have already for others to see ... the function names, class names, kind of like the ida html file export ... with a count").
Owner's answers the same day: a local file (not a hosted page), the Tribes-derived names included and marked, a copy to the archive
through the exchange. No code, no recon comments, no file names of recon/: names, addresses, sizes, states only.

usage: python3 -I scripts/names_export.py [OUTDIR=docs/names_export]
  -> OUTDIR/index.html, functions.html, classes.html, tables/names_export_retail.csv, tables/names_export_classes_retail.csv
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
    ('carried', '1.004 analysis', 'named in the earlier 1.004 analysis (verified there), carried to 1.000 by matching the function; confidence = how sure the pairing is'),
    ('vtable', 'vtable', 'the class is certain (its vtable in the exe); the method name comes from the same slot in a related class'),
    ('recon', 'reconstruction', 'the name in the reconstruction\'s own C++ (the function may or may not be rebuilt yet, see its state); member names of Starsiege-only classes are often guesses, confidence 0-100'),
    ('guess', 'guess', 'inferred from strings, call order or what the code does; confidence 0-100'),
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
    classes = list(csv.DictReader(open(T('rtti_classes_retail.csv'), newline='')))
    per = collections.defaultdict(lambda: collections.Counter())
    for r in rows:
        if '::' in r['name']:
            c = r['name'].rsplit('::', 1)[0]
            per[c]['funcs'] += 1; per[c][r['state']] += 1; per[c]['bytes'] += r['size']
            if r['state'] == 'matching': per[c]['mbytes'] += r['size']
    crow = []
    for c in classes:
        p = per.get(c['name'], {})
        crow.append({'name': c['name'], 'size': int(c['size'] or 0), 'bases': c['bases'].replace('@0', ''), 'funcs': p.get('funcs', 0),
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
        w = csv.DictWriter(f, ['name', 'size', 'bases', 'funcs', 'matching', 'bytes', 'mbytes'], lineterminator='\n'); w.writeheader(); w.writerows(crow)
    os.makedirs(out, exist_ok=True)
    E = html.escape; f = lambda v: '{:,}'.format(v)
    def page(title, body):
        return ('<!DOCTYPE html>\n<html>\n<head>\n<meta charset="utf-8">\n<meta name="viewport" content="width=device-width, initial-scale=1">\n<meta name="color-scheme" content="light dark">\n'
                '<title>%s</title>\n</head>\n<body>\n%s\n</body>\n</html>\n' % (E(title), body))
    nav = '<p><a href="index.html">Index</a> | <a href="functions.html">Functions</a> | <a href="classes.html">Classes</a></p>'
    G = {g[0]: g for g in GROUPS}
    sl = ''.join('<li>%s: %s</li>\n' % (s, f(sc.get(s, 0))) for s, _ in STATES)
    gl = ''.join('<li>%s: %s</li>\n' % (g[1], f(gc.get(g[0], 0))) for g in GROUPS)
    idx = (nav + '\n<h1>Starsiege 1.000: function and class names</h1>\n'
        '<p>Every function and class of the retail Starsiege 1.000 executable (Dynamix, 1999), with the name the reconstruction project has for it, '
        'where that name comes from, and whether the function has been rebuilt.</p>\n'
        '<p>This is a reconstruction, not recovered source. Class names come from the exe itself and are certain. Tribes names come from the Tribes '
        '(Darkstar engine) source compiled to the same bytes. Every other name is inferred, many are guesses, and each carries a confidence number (0-100).</p>\n'
        '<h2>Counts</h2>\n<ul>\n<li>Functions: %s</li>\n<li>Functions with a name: %s of %s (%.1f%%)</li>\n'
        '<li>Function bytes rebuilt byte for byte (outside the Borland libraries): %s of %s (%.1f%%)</li>\n'
        '<li>Classes: %s (%s with named functions)</li>\n</ul>\n'
        '<h2>Functions by state</h2>\n<ul>\n%s</ul>\n<h2>Functions by where the name comes from</h2>\n<ul>\n%s</ul>\n'
        '<h2>Key</h2>\n<h3>State</h3>\n<ul>\n%s</ul>\n<h3>Name from</h3>\n<ul>\n%s</ul>\n'
        '<p>Addresses are those of the unmodified retail 1.000 CD executable; sizes are in bytes. "Rebuilt" means a Borland C++ 5.02 build of the '
        'reconstruction reproduces the function exactly, inside an executable identical to retail outside its relocation table.</p>') % (
        f(n), f(named), f(n), 100.0 * named / n, f(mbytes), f(gbytes), 100.0 * mbytes / gbytes, f(len(crow)), f(cl_with), sl, gl,
        ''.join('<li>%s: %s</li>\n' % (s, E(d)) for s, d in STATES), ''.join('<li>%s: %s</li>\n' % (g[1], E(g[2])) for g in GROUPS))
    fr = ''.join('<tr><td>%s</td><td>%d</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>\n' % (
        r['addr'], r['size'], E(r['name']) or '-', G[r['source']][1], r['confidence'], r['state']) for r in rows)
    fun = (nav + '\n<h1>Functions</h1>\n<p>%s functions in address order, %s of them named. Search with Ctrl+F. Key on the <a href="index.html">index</a>.</p>\n'
        '<table>\n<tr><th>address</th><th>size</th><th>name</th><th>name from</th><th>conf.</th><th>state</th></tr>\n%s</table>') % (f(n), f(named), fr)
    cr = ''.join('<tr><td>%s</td><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>\n' % (
        E(c['name']), c['size'], E(c['bases']), f(c['funcs']) if c['funcs'] else '', ('%s of %s' % (f(c['matching']), f(c['funcs']))) if c['funcs'] else '')
        for c in sorted(crow, key=lambda c: c['name'].lower()))
    cls = (nav + '\n<h1>Classes</h1>\n<p>%s classes from the exe\'s own run-time type information, by name; %s have named functions. Size in bytes. '
        'Function counts cover only functions whose name carries the class.</p>\n'
        '<table>\n<tr><th>class</th><th>size</th><th>bases</th><th>named functions</th><th>rebuilt</th></tr>\n%s</table>') % (f(len(crow)), f(cl_with), cr)
    for name, title, body in (('index.html', 'Starsiege 1.000 names', idx), ('functions.html', 'Starsiege 1.000 functions', fun),
                              ('classes.html', 'Starsiege 1.000 classes', cls)):
        t = page(title, body); open(os.path.join(out, name), 'w', encoding='utf-8').write(t)
        print('wrote %s (%d B)' % (os.path.relpath(os.path.join(out, name), ROOT), len(t)))

if __name__ == '__main__':
    main()
