#!/usr/bin/env python3
"""Bring tables/function_names_retail.csv in line with the function starts the project knows (cheap-list multiplier, 2026-11-22):
clip every size at the next known start and add a row for every known start the table lacks.

usage (repo root): python3 -I scripts/names_sizes_sync.py [--dry]
Known starts = the rows of tables/match_status.csv (the status table, split by check_state from the function starts) plus
tables/function_starts_extra.csv. A names row whose size runs over the next known start is clipped to end there; a known start with
no names row gets one (empty name, the status-table size, method `start:status` or `start:extra`). Names, methods and confidences of
existing rows are kept; rows are never deleted. Why: the table was made from an early analysis (carry_names_retail.py) and its sizes
did not know later starts, so tools that look up "the function containing an address" through it (xref.py, blockmap.py,
class_vtable.py, func_summary.py, split_gaps.py, startup_anchors.py, export_gaps.py, parallel_wrap.py, ssdiff.py) could name the
wrong function (e.g. SimTerrain::getHazeValue 0x56d454, 260 B, swallowed processEvent 0x56d534).
Run by accept_run.py --post after function_starts.py. Idempotent: a second run changes nothing.
GATE (2026-11-22): first run 1,462 rows added and 1,113 sizes clipped (333,974 B), the same counts the separate measurement of
2026-11-21 gave; git diff: exactly 1,113 changed and 1,462 new lines (no format change); second run 0 and 0; table_lint clean; the two
known cases right (0x56d454 getHazeValue 260 -> 224 B, ending at processEvent 0x56d534; 0x59b72c 3,268 -> 2,868 B, ending at the
SimInputPlugin code 0x59c260). Rows added carry no name: names for swapped Tribes files are a separate cheap item.
"""
import csv, os, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
T = 'tables/function_names_retail.csv'

def main():
    dry = '--dry' in sys.argv
    rows = list(csv.DictReader(open(T, newline='')))
    hdr = list(rows[0].keys())
    status = {int(r['addr'], 16): int(r['size'] or 0) for r in csv.DictReader(open('tables/match_status.csv')) if r['addr'].startswith('0x')}
    extra = set()
    if os.path.exists('tables/function_starts_extra.csv'):
        extra = {int(r['addr'], 16) for r in csv.DictReader(open('tables/function_starts_extra.csv')) if r['addr'].startswith('0x')}
    have = {int(r['addr'], 16) for r in rows if r['addr'].startswith('0x')}
    added = 0
    for a in sorted((set(status) | extra) - have):
        r = {k: '' for k in hdr}; r['addr'] = '0x%x' % a; r['size'] = str(status.get(a, 0)); r['method'] = 'start:status' if a in status else 'start:extra'
        rows.append(r); added += 1
    starts = sorted(set(status) | extra | have)
    clipped = clipped_b = 0
    for r in rows:
        if not r['addr'].startswith('0x'): continue
        a = int(r['addr'], 16); s = int(r['size'] or 0)
        i = bisect.bisect_right(starts, a)
        if i < len(starts) and s and a + s > starts[i]:
            clipped += 1; clipped_b += a + s - starts[i]; r['size'] = str(starts[i] - a)
    rows.sort(key=lambda r: int(r['addr'], 16) if r['addr'].startswith('0x') else 0)
    print('names_sizes_sync: %d rows (%d added for known starts), %d sizes clipped at the next start (%d B)%s' % (
        len(rows), added, clipped, clipped_b, ' (dry run, nothing written)' if dry else ''))
    if not dry and (added or clipped):
        with open(T, 'w', newline='') as fh:
            w = csv.DictWriter(fh, fieldnames=hdr, lineterminator='\n'); w.writeheader(); w.writerows(rows)

if __name__ == '__main__': main()
