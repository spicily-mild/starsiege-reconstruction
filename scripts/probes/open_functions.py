#!/usr/bin/env python3
"""Every `unstarted` function of tables/match_status.csv with what our records hold for its address, a text scan (probe, 2026-12-05, 174th; gate missed: a hint list).
Made for the Next list rewrite (plan review 2026-12-05, question 7): of the unstarted bytes, how much was never written and how
much has a draft that is stuck?

usage (repo root): python3 -I scripts/probes/open_functions.py [--csv OUT] [START END]
State per function, first that applies:
  second_tier  the address is a `recon` row of tables/second_tier.csv (function-exact, not in the relink)
  functional   a row of tables/functional.csv
  blocker      the address stands in tables/blockers.csv (blocker_addr or text)
  draft        the address is written (0x..., any case) in a recon .cpp/.inc that is NOT an active line of tools/swaps.txt
  named        the address is written only in swapped recon files or headers (a caller's comment, a declaration: no body known)
  unwritten    no recon source names the address
Prints the totals, and per class run (tu label) the bytes by state, largest first. --csv writes one row per function
(addr,size,tu,name,state,files). Reads text only; a draft's verdict is NOT measured (strict `try_func.py` does that).
Left out: status rows other than `unstarted`; recon/notes and recon/twins (reports and job files are not sources).
GATE (2026-12-05, one round): the 89 `recon` rows of tables/second_tier.csv are functions known to have code in an unswapped
file: the text scan alone (second_tier.csv ignored) must find a draft file for them. Score: 34 of 89: MISSED, kept with its
measurement. A draft that does not write its address is not seen, and an address in a head comment ("unwritten: 0x...") or in a
caller counts as a draft: the `draft` share (64.9% of 780,800 B that day) is an upper bound and `unwritten`+`named` (20.7%) a lower
bound. Use the list as a hint where to look; the verdict of a draft comes from strict `try_func.py` (survey run of the 174th)."""
import csv, glob, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
HEX = re.compile(r'0x([0-9a-fA-F]{6})\b')

def main():
    a = sys.argv[1:]; out = None
    if '--csv' in a: i = a.index('--csv'); out = a[i + 1]; del a[i:i + 2]
    lo, hi = (int(a[0], 16), int(a[1], 16)) if len(a) >= 2 else (0, 1 << 32)
    active = set()
    for l in open('tools/swaps.txt', errors='replace'):
        l = l.strip()
        if l and not l.startswith('#'): active.add(os.path.basename(l.split()[0]).lower())
    where = collections.defaultdict(lambda: [set(), set()])          # addr -> [unswapped sources, swapped sources/headers]
    for pat in ('recon/**/*.cpp', 'recon/**/*.inc', 'recon/**/*.h'):
        for f in glob.glob(pat, recursive=True):
            if '/notes/' in f or '/twins/' in f: continue
            base = os.path.basename(f).lower()
            k = 0 if (not f.endswith('.h') and base not in active) else 1
            try: txt = open(f, errors='replace').read()
            except OSError: continue
            for m in set(HEX.findall(txt)): where[int(m, 16)][k].add(f[len('recon/'):])
    tier = {int(r['addr'], 16) for r in csv.DictReader(open('tables/second_tier.csv')) if r['source'] == 'recon'}
    func = {int(r['addr'], 16) for r in csv.DictReader(open('tables/functional.csv')) if r['addr'].startswith('0x')}
    blk = {int(m, 16) for m in HEX.findall(open('tables/blockers.csv', errors='replace').read())}
    rows = []; tot = collections.Counter(); totn = collections.Counter(); per = collections.defaultdict(collections.Counter)
    for r in csv.DictReader(open('tables/match_status.csv')):
        if r['status'] != 'unstarted': continue
        ad = int(r['addr'], 16); sz = int(r['size'])
        if not lo <= ad < hi: continue
        d, s = where.get(ad, (set(), set()))
        st = ('second_tier' if ad in tier else 'functional' if ad in func else 'blocker' if ad in blk else
              'draft' if d else 'named' if s else 'unwritten')
        rows.append((ad, sz, r['tu'], r['name'], st, ' '.join(sorted(d) or sorted(s)[:3])))
        tot[st] += sz; totn[st] += 1; per[r['tu']][st] += sz
    print('unstarted in %#x-%#x: %d functions, %d B' % (lo, min(hi, 0x700000), len(rows), sum(tot.values())))
    for st in ('second_tier', 'functional', 'blocker', 'draft', 'named', 'unwritten'):
        print('  %-11s %5d functions %8d B  %5.1f%%' % (st, totn[st], tot[st], 100.0 * tot[st] / max(1, sum(tot.values()))))
    big = [x for x in rows if x[1] >= 1024]
    print('  functions of 1 KB or more: %d, %d B; of them unwritten or named: %d, %d B' % (len(big), sum(x[1] for x in big),
          sum(1 for x in big if x[4] in ('unwritten', 'named')), sum(x[1] for x in big if x[4] in ('unwritten', 'named'))))
    print('%-58s %8s %8s %8s %8s' % ('tu label (30 largest; the rest: --csv)', 'bytes', 'no body', 'draft', 'known'))
    for tu, c in sorted(per.items(), key=lambda kv: -sum(kv[1].values()))[:30]:
        print('%-58s %8d %8d %8d %8d' % (tu[:58], sum(c.values()), c['unwritten'] + c['named'], c['draft'],
                                         c['second_tier'] + c['functional'] + c['blocker']))
    if out:
        with open(out, 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['addr', 'size', 'tu', 'name', 'state', 'files'])
            for ad, sz, tu, nm, st, fl in rows: w.writerow(['%#x' % ad, sz, tu, nm, st, fl])
        print('wrote %s (%d rows)' % (out, len(rows)))
    hit = sum(1 for ad in tier if where.get(ad, (set(), set()))[0])
    print('gate: %d of %d second-tier recon functions have a draft file by the text scan' % (hit, len(tier)))

if __name__ == '__main__': main()
