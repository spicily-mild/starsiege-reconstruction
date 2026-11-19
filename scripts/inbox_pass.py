#!/usr/bin/env python3
"""One whole inbox pass in one command: hash index, nested-archive members, exe triage, comparison with everything seen before.

Usage (repo root):  python3 -I scripts/inbox_pass.py NAME ROOT [ROOT...] [--max N]
  NAME   short label of this pass (e.g. 2026-12-03); outputs are data/inbox_NAME_index.csv, data/inbox_NAME_nested.csv,
         work/triage/inbox_NAME.csv, tables/inbox_NAME_summary.csv (safe to commit) and the full report work/inbox_NAME_report.txt
  ROOT   folders to read IN PLACE (e.g. /mnt/c/starsiege_inbox/new_folder, or an unpacked tree under data/inbox_extract/)
  --max  lines printed per section (default 25); the report file always has everything
Run it with the Bash tool's run_in_background and wait for the notification (25 GB took about 20 minutes over /mnt/c). Do not
wait with pgrep/tail --pid: `pgrep -f` matches the waiting shell itself (it hung for 73 minutes on 2026-11-19).
Everything read is untrusted data: files are hashed and listed, archives are listed with `7z l`, nothing is unpacked or run.
"Seen before" = sha256 in any earlier data/inbox*_index.csv, tables/evidence_builds.csv or tables/evidence_inbox.csv.
Sections printed: totals; per top folder new/seen; loose exes/dlls not seen (with compiler banner, debug info, classes: look for
`borland`, a `dbg` other than `-`, many `src` paths); development files inside archives (.cpp .h .map .pdb .tds .lib .obj .mak);
exe/dll members of archives not seen before. What to do with a hit: skill `evidence-intake`.
"""
import sys, os, csv, glob, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__))
RARE = {'map', 'tds', 'pdb', 'sym', 'dbg', 'lib', 'obj', 'cpp', 'h', 'asm', 'mak', 'def', 'rc', 'ide', 'hpp', 'inc', 'bpr', 'dsp', 'dsw', 'c'}
def rd(p): return list(csv.DictReader(open(p, newline='', encoding='utf-8', errors='surrogateescape')))
def base(m): return m.replace('\\', '/').rsplit('/', 1)[-1]
def ext(m):
    b = base(m); return b.rsplit('.', 1)[-1].lower() if '.' in b else ''
def run(args, log):
    with open(log, 'w') as fh: r = subprocess.run([sys.executable, '-I'] + args, stdout=fh, stderr=subprocess.STDOUT)
    if r.returncode: sys.exit('step failed (%s): see %s' % (os.path.basename(args[0]), log))
def main():
    a = sys.argv[1:]; mx = 25
    if '--max' in a: i = a.index('--max'); mx = int(a[i + 1]); del a[i:i + 2]
    if len(a) < 2: sys.exit(__doc__)
    name, roots = a[0], a[1:]
    idx, nest, tri = 'data/inbox_%s_index.csv' % name, 'data/inbox_%s_nested.csv' % name, 'work/triage/inbox_%s.csv' % name
    summ, rep = 'tables/inbox_%s_summary.csv' % name, 'work/inbox_%s_report.txt' % name
    for f in (idx, nest):
        if os.path.exists(f): sys.exit('%s exists: choose another NAME (a pass is never overwritten)' % f)
    os.makedirs('work/triage', exist_ok=True)
    prev_idx = [p for p in glob.glob('data/inbox*_index.csv') if p != idx]; prev_nest = [p for p in glob.glob('data/inbox*_nested.csv') if p != nest]
    run([HERE + '/inbox_index.py', idx] + roots + ['--known', 'tables/evidence_builds.csv', '--summary', summ], 'work/inbox_%s_index.log' % name)
    run([HERE + '/inbox_nested.py', idx, nest], 'work/inbox_%s_nested.log' % name)
    run([HERE + '/pe_triage.py'] + roots + ['--csv', tri], 'work/inbox_%s_triage.log' % name)
    seen = set(); sizes = set(); oldmem = set()
    for p in prev_idx: seen |= {r['sha256'] for r in rd(p)}
    for p in ('tables/evidence_builds.csv', 'tables/evidence_inbox.csv'):
        if os.path.exists(p):
            for r in csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')): seen.add(r['sha256']); sizes.add(r['size'])
    for p in prev_nest: oldmem |= {(base(r['member']).lower(), r['size']) for r in rd(p)}
    rows = rd(idx); out = []; P = out.append
    def top(p):
        for r in roots:
            r = r.rstrip('/')
            if p.startswith(r + '/'):
                q = p[len(r) + 1:].split('/'); return os.path.basename(r) + ('/' + q[0] if len(q) > 1 else '')
        return '?'
    t = collections.defaultdict(lambda: [0, 0, 0, 0])
    for r in rows:
        x = t[top(r['path'])]; s = int(r['size']); x[0] += 1; x[1] += s
        if r['sha256'] in seen: x[2] += 1; x[3] += s
    tot = [sum(v[i] for v in t.values()) for i in range(4)]
    P('PASS %s: %d files, %.1f GB; seen before %d files, %.1f GB; new %d files, %.1f GB (compared with %d earlier indexes)' % (
        name, tot[0], tot[1] / 2**30, tot[2], tot[3] / 2**30, tot[0] - tot[2], (tot[1] - tot[3]) / 2**30, len(prev_idx)))
    sec = [('per top folder: files, MB | seen before', ['%-44s %6d %9.1f | %6d' % (k[:44], v[0], v[1] / 2**20, v[2]) for k, v in sorted(t.items(), key=lambda x: -x[1][1])])]
    pes = [r for r in csv.DictReader(open(tri, newline='', encoding='utf-8', errors='replace')) if r['sha256'] not in seen]
    key = lambda r: (not r['tool'].startswith('borland'), r['dbg'] in ('-', ''), r['path'].lower())
    sec.append(('loose exes/dlls not seen before (Borland and debug info first)', ['%-46s %9s %-13s dbg=%s src=%s cls=%s %s' % (
        r['path'][-46:], r['size'], r['tool'], r['dbg'], r['src'], r['cls'], r['proto']) for r in sorted(pes, key=key)]))
    mem = rd(nest); d = collections.defaultdict(set); c = {}
    for r in mem:
        e = ext(r['member'])
        if e in RARE: d[r['archive'][-60:]].add(base(r['member']))
        if e in ('exe', 'dll'):
            k = (base(r['member']).lower(), r['size'])
            if k not in oldmem and r['size'] not in sizes: c.setdefault(k, base(r['archive'])[:36])
    sec.append(('development files inside archives', ['%-60s %3d: %s' % (k, len(v), ' '.join(sorted(v))[:90]) for k, v in sorted(d.items())]))
    sec.append(('exe/dll members of archives not seen before (name, size, archive)', ['%-34s %10s  %s' % (n[:34], s, ar) for (n, s), ar in sorted(c.items())]))
    for title, lines in sec:
        P('--- %s: %d' % (title, len(lines))); out.extend(lines)
    open(rep, 'w', encoding='utf-8', errors='surrogateescape').write('\n'.join(out) + '\n')
    i = 0
    for title, lines in [(None, [out[0]])] + sec:
        if title: print('--- %s: %d' % (title, len(lines)))
        for l in lines[:mx]: print(l)
        if len(lines) > mx: print('    ... %d more in %s' % (len(lines) - mx, rep))
    print('outputs: %s %s %s %s %s' % (idx, nest, tri, summ, rep))
main()
