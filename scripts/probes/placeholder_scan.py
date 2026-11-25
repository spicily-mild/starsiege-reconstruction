#!/usr/bin/env python3
"""Find placeholder names (sub_XXXXXX, ObjNNN, unk_NN, field_NN, padNNN, X_g, mNNN, vfnNN, slotNN) that recon's history removed and
that no longer stand anywhere in the recon tree nor in tables/placeholder_names.csv: renames made without a `// was X` comment.

Usage (repo root): python3 -I scripts/probes/placeholder_scan.py recon tables/placeholder_names.csv [--score]
  prints one line per vanished name: hunks that removed it, the last and first commit. --score: how many of the table's old names
  the scan sees as vanished (see the score).
Score (2026-11-25, 56th session, two rounds at most): precision 11 of 11 non-padding hits were real renames (checked by hand against
the commits and tables/function_names_recon.csv; rows added that day); 17 padNNN hits are padding replaced by members, not names:
skip them. Recall cannot be scored with the table: its 51 earlier rows keep `// was X` in the code (so the scan rightly skips them,
0 of 51 with --score), and plain stand-in names (AimObj, PackBuf) match no pattern: they are found by reading commit messages only.
Two more renames of the same commit stood only in a report (sub_4bc09c, sub_4bc0e0): read the hits' commits whole.
"""
import subprocess, re, sys, csv, collections
R = sys.argv[1]; T = sys.argv[2]
pat = re.compile(r'\b(sub_[0-9a-fA-F]{6}|FUN_[0-9a-fA-F]{8}|Obj[0-9a-fA-F]{3}\b|unk_?[0-9a-fA-F]{2,4}|field_?[0-9a-fA-F]{2,4}|pad_?[0-9a-fA-F]{2,4}|\w+_g\b|m_?[0-9a-fA-F]{3,4}\b|f[0-9a-fA-F]{3}\b|vfn[0-9a-fA-F]{2,3}|slot[0-9]{2,3}\b)')
log = subprocess.run(['git', '-C', R, 'log', '-p', '--format=@@C %h %ad', '--date=short', '--', '*.h', '*.cpp'], capture_output=True, text=True, errors='replace').stdout
rem = collections.defaultdict(list); add = collections.Counter(); cur = None
for l in log.splitlines():
    if l.startswith('@@C '): cur = l[4:]; continue
    if l.startswith('-') and not l.startswith('---'):
        for m in set(pat.findall(l)): rem[m].append(cur)
    elif l.startswith('+') and not l.startswith('+++'):
        for m in set(pat.findall(l)): add[m] += 1
tree = subprocess.run(['git', '-C', R, 'grep', '-ohwE', pat.pattern.replace(r'\b(', '(').replace(r')', ')', 1)], capture_output=True, text=True).stdout
live = set(tree.split())
known = {r['old_name'] for r in csv.DictReader(open(T))}
if '--score' in sys.argv:
    found = {k for k in rem if k not in live}
    hit = sorted(k for k in known if k in found); print('table rows found by the scan: %d of %d' % (len(hit), len(known))); print('missed:', sorted(known - found)); sys.exit()
gone = [(k, v) for k, v in rem.items() if k not in live and k not in known]
for k, v in sorted(gone, key=lambda x: x[1][-1].split()[1]): print('%-16s removed in %d hunks, last %s (first %s)' % (k, len(v), v[0], v[-1]))
print('total', len(gone))
