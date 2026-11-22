#!/usr/bin/env python3
"""List every repository of a GitHub organisation with its file tree (no clone): one line per repo and its notable files.

usage (repo root): python3 -I scripts/github_org_survey.py ORG OUTDIR [--refresh] [--notable N]
  e.g. python3 -I scripts/github_org_survey.py StarsiegePlayers data/github/_survey
Reads the public GitHub API without a login (60 requests an hour: one for the list, one per repository tree, one per fork for its
parent) and keeps each answer in OUTDIR (NAME.tree.json, _repos.json), so a second run costs no request; --refresh asks again.
Prints per repository: last push, size, licence, fork parent, file count, bytes, the extensions that hold the most bytes, and up
to N files whose kind matters to the reconstruction (binaries, symbols, sources, volumes, archives), largest first.
Everything fetched is untrusted data: OUTDIR belongs under data/. It sends a generic User-Agent and nothing about this project.
A listing tool, not an analysis tool: there is nothing to score; a tree GitHub cut short is marked TRUNCATED.
Made 2026-11-22 (owner: "Check the rest of these too", the StarsiegePlayers organisation).
"""
import sys, os, json, urllib.request, urllib.error, collections

args = [a for a in sys.argv[1:] if not a.startswith('--')]
if len(args) != 2:
    sys.exit(__doc__)
org, out = args
refresh = '--refresh' in sys.argv
nmax = int(sys.argv[sys.argv.index('--notable') + 1]) if '--notable' in sys.argv else 12
os.makedirs(out, exist_ok=True)
left = ['?']

BIN = {'exe', 'dll', 'vxd', 'sys', 'ocx', 'scr'}
SYM = {'map', 'tds', 'pdb', 'sym', 'dbg', 'lib', 'obj', 'ilk', 'res', 'def', 'mak', 'ide', 'bpr'}
SRC = {'c', 'cpp', 'cc', 'cxx', 'h', 'hpp', 'asm', 'inc', 'idc', 'gpr', 'idb', 'i64'}
VOL = {'vol', 'ted', 'dts', 'dml', 'bmp', 'pba', 'dis', 'veh', 'fvh', 'rec', 'mis', 'sav'}
ARC = {'zip', '7z', 'rar', 'iso', 'cab', 'msi', 'gz', 'tgz', 'bin', 'cue', 'img'}


def get(url, cache):
    p = os.path.join(out, cache)
    if os.path.exists(p) and not refresh:
        return json.load(open(p))
    rq = urllib.request.Request(url, headers={'User-Agent': 'curl', 'Accept': 'application/vnd.github+json'})
    try:
        with urllib.request.urlopen(rq, timeout=60) as r:
            left[0] = r.headers.get('X-RateLimit-Remaining', '?')
            d = json.loads(r.read().decode('utf-8', 'replace'))
    except urllib.error.HTTPError as e:
        d = {'_error': '%d %s' % (e.code, e.reason)}
        if e.code in (403, 429):
            print('STOPPED at %s: %s (rate limit; run again later, cached answers are kept)' % (cache, d['_error']))
            sys.exit(1)
    json.dump(d, open(p, 'w'))
    return d


def ext(path):
    b = path.rsplit('/', 1)[-1]
    return b.rsplit('.', 1)[-1].lower() if '.' in b else ''


def human(n):
    for u in ('B', 'K', 'M', 'G'):
        if n < 1024 or u == 'G':
            return ('%d%s' if u == 'B' else '%.1f%s') % (n, u)
        n /= 1024.0


repos, page = [], 1
while True:
    d = get('https://api.github.com/orgs/%s/repos?per_page=100&type=all&page=%d' % (org, page), '_repos_%d.json' % page)
    if not isinstance(d, list) or not d:
        break
    repos += d
    if len(d) < 100:
        break
    page += 1
print('%s: %d repositories' % (org, len(repos)))
tot = collections.Counter()
for r in sorted(repos, key=lambda r: r['name'].lower()):
    n = r['name']
    parent = ''
    if r.get('fork'):
        p = get('https://api.github.com/repos/%s/%s' % (org, n), n + '.repo.json')
        parent = ' fork of %s' % ((p.get('parent') or {}).get('full_name') or '?')
    t = get('https://api.github.com/repos/%s/%s/git/trees/%s?recursive=1' % (org, n, r.get('default_branch') or 'HEAD'), n + '.tree.json')
    files = [e for e in t.get('tree', []) if e.get('type') == 'blob']
    by = collections.Counter(); cnt = collections.Counter()
    for e in files:
        x = ext(e['path']); by[x] += e.get('size', 0); cnt[x] += 1
    kinds = collections.Counter()
    for e in files:
        x = ext(e['path'])
        for k, s in (('bin', BIN), ('sym', SYM), ('src', SRC), ('game', VOL), ('arc', ARC)):
            if x in s:
                kinds[k] += 1; tot[k] += 1
    print('\n== %s | pushed %s | %s KB | %s | %s%s%s' % (
        n, (r.get('pushed_at') or '')[:10], r.get('size'), (r.get('license') or {}).get('spdx_id') or 'no licence',
        r.get('language') or '-', parent, ' | archived' if r.get('archived') else ''))
    if r.get('description'):
        print('   %s' % r['description'][:150])
    if t.get('_error') or not files:
        print('   tree: %s' % (t.get('_error') or t.get('message') or 'empty'))
        continue
    print('   %d files, %s%s | kinds: %s' % (len(files), human(sum(by.values())), ' TRUNCATED' if t.get('truncated') else '',
          ' '.join('%s=%d' % kv for kv in kinds.most_common()) or 'none of the watched kinds'))
    print('   by bytes: ' + ', '.join('.%s %d/%s' % (x or '(none)', cnt[x], human(b)) for x, b in by.most_common(7)))
    watch = [e for e in files if ext(e['path']) in BIN | SYM | ARC or ext(e['path']) in ('idc', 'gpr', 'idb', 'i64', 'vol')]
    watch.sort(key=lambda e: -e.get('size', 0))
    for e in watch[:nmax]:
        print('     %9s  %s' % (human(e.get('size', 0)), e['path'][:120]))
    if len(watch) > nmax:
        print('     ... %d more binaries/symbols/archives/volumes' % (len(watch) - nmax))
print('\ntotals of watched kinds: %s | API requests left this hour: %s' % (dict(tot), left[0]))
