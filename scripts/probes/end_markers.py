"""Probe (2026-11-20, cheap-list item "file-end markers in file_bounds.py"): how well do candidate end-of-file marks sit at the end
of the swapped whole files? Marks: RTTI type descriptors (tables/rtti_classes_retail.csv tpid, in code), INIT and EXIT records
(tables/startup_anchors.csv). For each mark inside a whole swapped file it prints how many function starts lie between the mark
and the file end ("tail"), and for each whole file whether it has a mark in its last K functions. usage: python3 -I scripts/probes/end_markers.py"""
import csv, re, bisect, collections, os
R = lambda p: list(csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')))
ver = [r for r in R('tables/split_verified.csv') if not re.search(r'_p\d+[a-z]?\.cpp$|/twins/|_wpm|_wip|_c\.cpp$', r['file'])]
ver = sorted((int(r['text_start'], 16), int(r['text_end'], 16), os.path.basename(r['file'])) for r in ver)
starts = sorted(set(int(r['addr'], 16) for r in R('tables/match_status.csv')) | set(int(r['addr'], 16) for r in R('tables/function_starts_extra.csv')))
marks = collections.defaultdict(list)
for r in R('tables/rtti_classes_retail.csv'):
    if r['tpid'] and r.get('kind') != 'false': marks['typedesc'].append(int(r['tpid'], 16))
for r in R('tables/startup_anchors.csv'): marks[r['kind']].append(int(r['func'], 16))
def owner(a):
    i = bisect.bisect_right([v[0] for v in ver], a) - 1
    return ver[i] if i >= 0 and a < ver[i][1] else None
print('%d whole swapped files' % len(ver))
for k, ms in marks.items():
    tails = collections.Counter(); inside = 0
    for m in ms:
        v = owner(m)
        if not v: continue
        inside += 1
        n = bisect.bisect_left(starts, v[1]) - bisect.bisect_right(starts, m)     # function starts after the mark, before the file end
        tails[min(n, 9)] += 1
    print('%-9s %4d marks, %3d inside whole files; functions after the mark up to the file end: %s' % (k, len(ms), inside, dict(sorted(tails.items()))))
for K in (1, 3, 6):
    has = collections.Counter()
    for v in ver:
        last = starts[max(bisect.bisect_left(starts, v[1]) - K, bisect.bisect_left(starts, v[0])):bisect.bisect_left(starts, v[1])]
        lo = last[0] if last else v[1]
        for k, ms in marks.items():
            if any(lo <= m < v[1] for m in ms): has[k] += 1
        if any(lo <= m < v[1] for ms in marks.values() for m in ms): has['any'] += 1
    print('files with a mark in their last %d functions: %s of %d' % (K, dict(has), len(ver)))
# round 2: blocks of type descriptors with no function start between them
td = sorted(marks['typedesc']); blocks = []
for m in td:
    if blocks and bisect.bisect_right(starts, m) == bisect.bisect_right(starts, blocks[-1][-1]): blocks[-1].append(m)
    else: blocks.append([m])
for minlen in (1, 2, 3):
    tails = collections.Counter(); inside = 0
    for b in blocks:
        if len(b) < minlen: continue
        v = owner(b[-1])
        if not v: continue
        inside += 1
        tails[min(bisect.bisect_left(starts, v[1]) - bisect.bisect_right(starts, b[-1]), 9)] += 1
    print('descriptor blocks of >= %d: %3d inside whole files; functions after the block: %s' % (minlen, inside, dict(sorted(tails.items()))))
