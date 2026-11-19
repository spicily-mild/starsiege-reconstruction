#!/usr/bin/env python3
"""Look a command, function, class or address up in the reconstruction project's exported tables. Standard library only.

Usage:  python3 -I retail_lookup.py TERM [TERM...] [--max N]
  TERM   a command name (isSafe), a function or class name (DropPod), or an address (0x4b4230); any case; all TERMs must match
  --max  rows shown per table (default 8)
Reads every .csv under the tables/ folders of from_reconstruction (it finds them from its own place in the exchange folder; in
the reconstruction repo it reads ./tables). Prints, per table, the matching rows as column=value for the filled columns.
Columns ending in _retail are retail 1.000 addresses; the same column without the ending is 1.004. `name_in_1000` = n means the
name is not in the 1.000 exe as a whole string. A name with a confidence number is a guess. Nothing found is not proof of
absence: ask with a request (S-00n in your REQUESTS.md).
"""
import sys, os, csv, glob
def main():
    a = sys.argv[1:]; mx = 8
    if '--max' in a: i = a.index('--max'); mx = int(a[i + 1]); del a[i:i + 2]
    if not a: sys.exit(__doc__)
    terms = [t.lower() for t in a]; here = os.path.dirname(os.path.abspath(__file__))
    base = os.path.dirname(os.path.dirname(here))                       # .../from_reconstruction when run from the exchange folder
    files = sorted(glob.glob(os.path.join(base, '*', 'tables', '*.csv'))) or sorted(glob.glob(os.path.join(os.path.dirname(here), 'tables', '*_retail.csv')))
    if not files: sys.exit('no tables found near %s' % here)
    hits = 0
    for f in files:
        if os.path.basename(f) in ('holdings.csv', 'evidence_builds.csv', 'evidence_inbox.csv', 'build_provenance.csv') and not any(t.startswith(('0x', 'star', 'trib')) or '.' in t for t in terms): continue
        with open(f, newline='', encoding='utf-8', errors='replace') as fh:
            rows = [r for r in csv.DictReader(fh) if all(t in ' '.join(str(v) for v in r.values()).lower() for t in terms)]
        if not rows: continue
        hits += len(rows); print('== %s: %d row%s' % (os.path.basename(f), len(rows), '' if len(rows) == 1 else 's'))
        for r in rows[:mx]: print('   ' + '; '.join('%s=%s' % (k, str(v)[:70]) for k, v in r.items() if k and v not in ('', None)))
        if len(rows) > mx: print('   ... %d more (--max)' % (len(rows) - mx))
    if not hits: print('nothing found for %s in %d tables' % (' '.join(a), len(files)))
    return 0
sys.exit(main())
