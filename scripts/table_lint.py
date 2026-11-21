#!/usr/bin/env python3
"""Lint the CSV tables: every row must have exactly as many fields as its header (a hand-appended row with an unquoted comma
shifts columns silently, and the next csv.DictWriter over the table fails or writes rubbish).
usage (repo root): python3 -I scripts/table_lint.py [FILE.csv ...]      (default: every tables/*.csv)   exit 1 when a table is bad
Prints one line per bad table (first bad line numbers) and a last summary line. Run by tools/check_state (every mode).
Made 2026-11-21 after tables/function_names_recon.csv carried 21 such rows for a day (appended by hand in commit 3a156bd; a
writer broke on them and a commit message claimed changes that were not written).
GATE (2026-11-21): flags the bad table of git commit 3a156bd (21 rows, lines 113-133) and passes its repaired version; on the
whole tables/ folder of that day it found nothing else."""
import csv, glob, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
files = sys.argv[1:] or sorted(glob.glob(ROOT + '/tables/*.csv'))
csv.field_size_limit(1 << 30)
bad = 0
for p in files:
    try:
        with open(p, newline='', encoding='utf-8', errors='replace') as f:
            rd = csv.reader(f); hdr = next(rd, None)
            if hdr is None: continue
            wrong = [(rd.line_num, len(r)) for r in rd if r and len(r) != len(hdr)]
    except csv.Error as e:
        print('%s: unreadable as CSV (%s)' % (os.path.relpath(p, ROOT), e)); bad += 1; continue
    if wrong:
        bad += 1
        print('%s: %d rows with a field count other than the header\'s %d (lines %s%s)' % (
            os.path.relpath(p, ROOT), len(wrong), len(hdr), ', '.join('%d:%d' % w for w in wrong[:6]), ' ...' if len(wrong) > 6 else ''))
print('table lint: %d tables, %d bad' % (len(files), bad))
sys.exit(1 if bad else 0)
