#!/usr/bin/env python3
"""Lint the CSV tables: every row must have exactly as many fields as its header (a hand-appended row with an unquoted comma
shifts columns silently, and the next csv.DictWriter over the table fails or writes rubbish).
usage (repo root): python3 -I scripts/table_lint.py [FILE.csv ...]      (default: every tables/*.csv)   exit 1 when a table is bad
Prints one line per bad table (first bad line numbers) and a last summary line. Run by tools/check_state (every mode).
Made 2026-11-21 after tables/function_names_recon.csv carried 21 such rows for a day (appended by hand in commit 3a156bd; a
writer broke on them and a commit message claimed changes that were not written).
GATE (2026-11-21): flags the bad table of git commit 3a156bd (21 rows, lines 113-133) and passes its repaired version; on the
whole tables/ folder of that day it found nothing else.
Two more checks (2026-11-28, after a sed over tables/placeholder_names.csv rewrote 26 rows instead of 6 and cost three repair
commits): a table with both CRLF and LF line ends is bad (csv.writer wrote CRLF rows into LF tables), and so is a cell that still
says "(this commit)" (a stand-in for a hash that was never filled in). GATE: on the tables of outer commit ca0f5c0 it flags five
tables for mixed endings (placeholder_names 20 CRLF / 161 LF, functional 56 / 13, function_names_recon 7, recordings_people 2,
class_runs 1) and placeholder_names for 28 stand-in cells; after the repair of the same day it passes all 123."""
import csv, glob, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
fix = '--fix' in sys.argv[1:]      # 2026-11-30: rewrite a table with mixed line ends as LF (read back from disk) instead of failing; check_state and commit_both pass it
files = [a for a in sys.argv[1:] if a != '--fix'] or sorted(glob.glob(ROOT + '/tables/*.csv'))
csv.field_size_limit(1 << 30)
bad = fixed = 0
for p in files:
    try:
        with open(p, newline='', encoding='utf-8', errors='replace') as f:
            rd = csv.reader(f); hdr = next(rd, None)
            if hdr is None: continue
            wrong = [(rd.line_num, len(r)) for r in rd if r and len(r) != len(hdr)]
    except csv.Error as e:
        print('%s: unreadable as CSV (%s)' % (os.path.relpath(p, ROOT), e)); bad += 1; continue
    raw = open(p, 'rb').read(); cr = raw.count(b'\r\n'); lf = raw.count(b'\n') - cr
    if cr and lf and fix:
        new = raw.replace(b'\r\n', b'\n'); open(p + '.lf', 'wb').write(new); os.replace(p + '.lf', p)
        assert open(p, 'rb').read() == new, p + ': read-back differs'
        fixed += 1; print('%s: %d CRLF line ends rewritten as LF (--fix)' % (os.path.relpath(p, ROOT), cr)); raw = new
    elif cr and lf:
        bad += 1; print('%s: mixed line endings (%d CRLF, %d LF): a sed anchored on the line end misses rows; rewrite with LF only' % (os.path.relpath(p, ROOT), cr, lf))
    if b'(this commit)' in raw:
        bad += 1; print('%s: %d cells say "(this commit)": write the row AFTER the commit, with its hash' % (os.path.relpath(p, ROOT), raw.count(b'(this commit)')))
    if wrong:
        bad += 1
        print('%s: %d rows with a field count other than the header\'s %d (lines %s%s)' % (
            os.path.relpath(p, ROOT), len(wrong), len(hdr), ', '.join('%d:%d' % w for w in wrong[:6]), ' ...' if len(wrong) > 6 else ''))
print('table lint: %d tables, %d bad' % (len(files), bad) + (', %d fixed (CRLF -> LF)' % fixed if fixed else ''))
sys.exit(1 if bad else 0)
