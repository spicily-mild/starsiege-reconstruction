#!/usr/bin/env python3
"""What a retail code range holds now, in one screen: status runs, swapped files, Tribes files placed there (2026-11-27).

Made after the lead wrote the same filter by hand three times in one session (choosing wave items, a file's bounds, the ITRLighting row).
usage (repo root): python3 -I scripts/range_state.py START END [START END ...] | 0xA-0xB ... [--tu] [--min N]
                   python3 -I scripts/range_state.py --all      (the whole status table: the gate; prints only the totals)
For each range [START, END):
  - the runs of consecutive functions with the same status (tables/match_status.csv): start-end, functions, bytes, status, and the
    `tu` labels of the run by bytes (three at most, then `+N more` with the number left out). --tu starts a new run at every change of
    label too. --min N leaves out runs under N bytes and says how many functions and bytes that drops.
  - the swapped files whose verified code range overlaps it (tables/split_verified.csv, written by the last full check), the active
    lines of tools/swaps.txt with an address inside that the table lacks (not checked yet), and parked lines; twins are marked
  - the Tribes files placed there: rows of tables/split_map.csv whose `tu` is a path that exists under tribes/, and rows of
    tables/tribes_ranges.csv (placed by hand)
  - holes: stretches of the range that no swapped file's verified range covers, with their unstarted bytes (where work is left)
Reads tables only: a status is as old as the last `tools/check_state --full` (the table is synced from the relink).
GATE (2026-11-27, one round): `--all` counts functional 68, lib 701, matching 9146, unstarted 5011 = the "status table: functions"
line of docs/STATUS.md (14,926 rows), and its matching bytes 1,589,780 = the BYTES line. Checked on 0x5fcdb8-0x601658: itrrender,
itrmetrics, itrbit, itrshape listed with their verified ranges, one hole 0x5fe430-0x600954 with 9,508 B unstarted in 22 functions
(= the class queue's row), tables/tribes_ranges.csv's itrcollision.cpp shown."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)

def load():
    ms = []
    for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
        ms.append((int(r['addr'], 16), int(r['size'] or 0), r['status'], r['tu'], r['name']))
    ms.sort()
    return ms

def tribes_paths():
    s = {}
    for d, _, fs in os.walk('tribes'):
        for f in fs: s[os.path.join(d, f)[len('tribes/'):].lower()] = os.path.join(d, f)[len('tribes/'):]
    return s

def labels(rows):
    c = collections.Counter()
    for a, s, st, tu, nm in rows: c[tu or '(no label)'] += s
    top = c.most_common(3)
    return '; '.join('%s %d B' % (t[:48], b) for t, b in top) + (' +%d more labels' % (len(c) - 3) if len(c) > 3 else '')

def show(lo, hi, ms, by_tu, mn):
    rows = [r for r in ms if lo <= r[0] < hi]
    print('== 0x%x-0x%x (%d B): %d functions in the status table' % (lo, hi, hi - lo, len(rows)))
    runs = []
    for r in rows:
        if runs and runs[-1][0][2] == r[2] and (not by_tu or runs[-1][0][3] == r[3]): runs[-1].append(r)
        else: runs.append([r])
    dropped = [0, 0]
    for run in runs:
        b = sum(x[1] for x in run)
        if b < mn: dropped[0] += len(run); dropped[1] += b; continue
        print('  0x%x-0x%x %4d functions %7d B  %-10s %s' % (run[0][0], run[-1][0] + run[-1][1], len(run), b, run[0][2], labels(run)))
    if dropped[0]: print('  (left out: runs under %d B: %d functions, %d B)' % (mn, dropped[0], dropped[1]))
    tot = collections.Counter(); totb = collections.Counter()
    for r in rows: tot[r[2]] += 1; totb[r[2]] += r[1]
    print('  totals: ' + ', '.join('%s %d functions %d B' % (k, tot[k], totb[k]) for k in sorted(tot)))
    # swapped files
    ver = []
    for r in csv.DictReader(open('tables/split_verified.csv', newline='', encoding='utf-8')):
        if r['text_start']: ver.append((int(r['text_start'], 16), int(r['text_end'], 16), r['file']))
    ver.sort(); vfiles = {v[2] for v in ver}
    inr = [v for v in ver if v[0] < hi and lo < v[1]]
    print('  swapped files overlapping (tables/split_verified.csv): %d' % len(inr))
    for a, b, f in inr: print('    0x%x-0x%x %6d B  %s%s%s' % (a, b, b - a, f, '  TWIN' if f.startswith('recon/twins/') else '', '  (runs past the range)' if a < lo or b > hi else ''))
    for l in open('tools/swaps.txt', encoding='utf-8', errors='replace'):
        m = re.search(r'(recon/\S+)\s+([0-9a-fA-F]{6,8})\b', l)
        if not m or not lo <= int(m.group(2), 16) < hi: continue
        if l.lstrip().startswith('#'): print('    PARKED line: %s' % l.strip()[:150])
        elif m.group(1) not in vfiles: print('    swaps line not in split_verified.csv (no full check since it was added?): %s' % l.strip()[:120])
    # holes
    cur = lo; holes = []
    for a, b, f in inr:
        if a > cur: holes.append((cur, a))
        cur = max(cur, b)
    if cur < hi: holes.append((cur, hi))
    for a, b in holes:
        un = [r for r in rows if a <= r[0] < b and r[2] == 'unstarted']; other = [r for r in rows if a <= r[0] < b and r[2] != 'unstarted']
        print('  hole 0x%x-0x%x %6d B (no swapped file): unstarted %d functions %d B%s' % (a, b, b - a, len(un), sum(x[1] for x in un),
              '; other status %d functions %d B' % (len(other), sum(x[1] for x in other)) if other else ''))
    # Tribes files
    tp = tribes_paths(); n = 0
    for r in csv.DictReader(open('tables/split_map.csv', newline='', encoding='utf-8')):
        if r['section'] != '.text' or r['tu'].lower() not in tp: continue
        a, b = int(r['start'], 16), int(r['end'], 16)
        if a < hi and lo < b: n += 1; print('  Tribes file anchored (split_map): 0x%x-0x%x %6d B  tribes/%s  [%s, %s]' % (a, b, b - a, tp[r['tu'].lower()], r['confidence'], r['note'][:40]))
    if os.path.exists('tables/tribes_ranges.csv'):
        for r in csv.DictReader(open('tables/tribes_ranges.csv', newline='', encoding='utf-8')):
            a, b = int(r['lo'], 16), int(r['hi'], 16)
            if a < hi and lo < b: n += 1; print('  Tribes file placed by hand (tribes_ranges.csv): 0x%x-0x%x %6d B  tribes/%s%s' % (a, b, b - a, r['tribes_file'], '' if r['tribes_file'].lower() in tp else '  (PATH NOT FOUND under tribes/)'))
    if not n: print('  Tribes files anchored or placed here: none (split_map anchors only files whose functions were named; see tribes_relatives.py, probes/makefile_holes.py)')

def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    mn = 0
    if '--min' in sys.argv: mn = int(sys.argv[sys.argv.index('--min') + 1]); a.remove(sys.argv[sys.argv.index('--min') + 1])
    ms = load()
    if '--all' in sys.argv:
        c = collections.Counter(r[2] for r in ms); b = collections.Counter()
        for r in ms: b[r[2]] += r[1]
        print('status table, all %d rows: functions: %s' % (len(ms), ', '.join('%s %d' % (k, c[k]) for k in sorted(c))))
        print('bytes: ' + ', '.join('%s %d' % (k, b[k]) for k in sorted(b)))
        return
    nums = []
    for x in a:
        for y in x.split('-'):
            if not re.fullmatch(r'(0x)?[0-9a-fA-F]+', y): sys.exit('not an address: %r\n%s' % (y, __doc__))
            nums.append(int(y, 16))
    if not nums or len(nums) % 2: sys.exit(__doc__)
    for lo, hi in zip(nums[::2], nums[1::2]):
        if hi <= lo: sys.exit('empty range 0x%x-0x%x' % (lo, hi))
        show(lo, hi, ms, '--tu' in sys.argv, mn)

if __name__ == '__main__': main()
