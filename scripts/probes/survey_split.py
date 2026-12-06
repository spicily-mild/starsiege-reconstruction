#!/usr/bin/env python3
"""Split the `unstarted` functions no survey has classed into surveyor lists for a survey workflow (probe, 2026-12-05, 187th).
Made for STATUS Next item 10 ("the groups not surveyed") and the 186th's reading that only first drafts are worth a swarm: the
second survey (recon/notes/workflow_survey2_2026-12-05.js) needs, per surveyor, a list of functions instead of the windows of the
first one, because the open groups are about 290 small labels scattered between surveyed ranges.

usage (repo root): python3 -I scripts/probes/survey_split.py [--min BYTES] [--per N] [--bytes B] [--out DIR] [--json PATH]
  --min BYTES  leave out functions under BYTES (default 256): they come along with the class run that takes their neighbours
  --per N      at most N functions per surveyor (default 28);  --bytes B  at most about B bytes per surveyor (default 20000)
  --out DIR    one list per surveyor, DIR/<tag>.csv (default work/sv2): addr,size,tu,name,hint_state,hint_files
               (hint_* = the text scan of scripts/probes/open_functions.py: a hint where to look, gate missed, never an answer)
  --json PATH  the workflow's items [{tag, title, list, n, bytes, lo, hi}] (default DIR/items.json)
Reads tables/match_status.csv (status `unstarted`), every recon/notes/reports/open_ranges_*.csv (rows already surveyed are left out).
Cuts are made in address order, at a change of tu label where one lies near the limit.
Left out, each printed with its count and bytes: surveyed rows; the KNOWN list below (giants and stuck files that have their own item
in STATUS Next); functions under --min.
GATE (one round, 2026-12-05): the lists must hold every unstarted, unsurveyed, not-known function of --min bytes or more exactly once:
the script checks it on every run and prints `SPLIT CHECK: ok` (first run: 204 functions, 162,201 B in 10 lists; ok)."""
import csv, glob, json, os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
# address or tu-label substring -> why it is not surveyed again
KNOWN_ADDR = {0x4afd38: 'fearPlugin consoleCallback (Next item 6, G1: 156 of 159 cases)',
              0x41e00c: 'PlayerManager processEvent (Next item 9, E1b: at its stop rule)',
              0x4019c4: 'ESMain::start (Next item 7: stuck, blockers row)'}
KNOWN_TU = {'toolPlugin.cpp': 'toolPlugin (functional by decision, out of the relink)',
            'simVolumetric.cpp': 'simVolumetric (Next item 7: stuck, blockers rows)'}


def opt(a, name, default):
    if name in a: i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return v
    return default


def main():
    a = sys.argv[1:]
    mn = int(opt(a, '--min', 256)); per = int(opt(a, '--per', 28)); cap = int(opt(a, '--bytes', 20000))
    out = opt(a, '--out', 'work/sv2'); jpath = opt(a, '--json', None) or out + '/items.json'
    os.makedirs(out, exist_ok=True)
    st = [r for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8')) if r['status'] == 'unstarted']
    surveyed = set()
    for p in sorted(glob.glob('recon/notes/reports/open_ranges_*.csv')):
        for r in csv.DictReader(open(p, newline='', encoding='utf-8')): surveyed.add(int(r['addr'], 16))
    hint = {}
    hp = out + '/hints.csv'
    subprocess.run([sys.executable, '-I', 'scripts/probes/open_functions.py', '--csv', hp], stdout=subprocess.DEVNULL, check=True)
    for r in csv.DictReader(open(hp, newline='', encoding='utf-8')): hint[int(r['addr'], 16)] = (r['state'], r['files'])
    left = {}; rows = []
    def drop(why, r): v = left.setdefault(why, [0, 0]); v[0] += 1; v[1] += int(r['size'])
    for r in st:
        ad = int(r['addr'], 16); sz = int(r['size'])
        if ad in surveyed: drop('surveyed 2026-12-05 (open_ranges csv)', r); continue
        if ad in KNOWN_ADDR: drop('known: ' + KNOWN_ADDR[ad], r); continue
        k = [w for t, w in KNOWN_TU.items() if t in r['tu']]
        if k: drop('known: ' + k[0], r); continue
        if sz < mn: drop('under %d B (comes along with its neighbours\' class run)' % mn, r); continue
        rows.append((ad, sz, r['tu'], r['name']))
    rows.sort()
    chunks = [[]]; b = 0
    for i, row in enumerate(rows):
        cur = chunks[-1]
        nxt_same = i + 1 < len(rows) and rows[i + 1][2] == row[2]
        full = len(cur) >= per or b >= cap
        near = len(cur) >= per * 0.8 or b >= cap * 0.8
        if cur and (full or (near and cur[-1][2] != row[2])):
            chunks.append([]); cur = chunks[-1]; b = 0
        cur.append(row); b += row[1]
    if len(chunks) > 1 and len(chunks[-1]) < per / 3: chunks[-2].extend(chunks.pop())   # a short tail joins the list before it
    items = []; seen = []
    for n, ch in enumerate(chunks, 1):
        tag = 'g%02d' % n; path = '%s/%s.csv' % (out, tag)
        with open(path, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['addr', 'size', 'tu', 'name', 'hint_state', 'hint_files'])
            for ad, sz, tu, nm in ch:
                h = hint.get(ad, ('', '')); w.writerow(['0x%x' % ad, sz, tu, nm, h[0], h[1]]); seen.append(ad)
        by = {}
        for ad, sz, tu, nm in ch: by[tu] = by.get(tu, 0) + sz
        top = sorted(by.items(), key=lambda x: -x[1])[:5]
        title = '; '.join('%s (%d B)' % (t.replace('class:', '')[:60], s) for t, s in top)
        items.append({'tag': tag, 'title': title, 'list': path, 'n': len(ch), 'bytes': sum(r[1] for r in ch),
                      'lo': '0x%x' % ch[0][0], 'hi': '0x%x' % (ch[-1][0] + ch[-1][1]), 'labels': len(by)})
    json.dump(items, open(jpath, 'w'), indent=1)
    print('unstarted now: %d functions, %d B' % (len(st), sum(int(r['size']) for r in st)))
    for why, v in sorted(left.items(), key=lambda x: -x[1][1]): print('  LEFT OUT %5d fn %7d B  %s' % (v[0], v[1], why))
    print('in the lists: %d functions, %d B in %d lists (%s)' % (len(rows), sum(r[1] for r in rows), len(chunks), out))
    for it in items: print('  %s %3d fn %6d B %3d labels %s-%s  %s' % (it['tag'], it['n'], it['bytes'], it['labels'], it['lo'], it['hi'], it['title'][:150]))
    ok = sorted(seen) == [r[0] for r in rows] and len(set(seen)) == len(seen)
    print('SPLIT CHECK: %s' % ('ok' if ok else 'FAILED (a function is missing or doubled)'))
    print('items: ' + jpath)


if __name__ == '__main__': main()
