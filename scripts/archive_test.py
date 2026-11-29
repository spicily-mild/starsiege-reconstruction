#!/usr/bin/env python3
"""Test every archive named in a hash index with the archive's own checksums (7z t): finds files that arrived cut short or damaged,
whatever the cause (a broken transfer, a bad copy, a bad disk). Reads only; nothing is unpacked or run.

Usage:  python3 -I scripts/archive_test.py INDEX.csv [--only SUBSTRING] [--max-gb N]
  INDEX.csv  an index written by inbox_index.py (kinds zip, 7z, rar, gzip, mscab are tested; each distinct sha256 once)
  --max-gb   skip archives larger than N GB (default: none skipped)
Prints one line per archive that is not OK: DAMAGED (checksum or data error, or unexpected end: the file is incomplete or
changed), ENCRYPTED (cannot be tested without its password), UNREADABLE (neither 7z nor, for rar methods 7z lacks, unar's `lsar -t` can test it: not an archive
of that kind, or the header is cut off). A DAMAGED line on a machine with unreliable memory is tested a second time before it is printed.
Use it after files arrive over a network or from another machine, and before an original elsewhere is given up.
Gate of the ENCRYPTED rule (2026-11-28, after the archive's note of 2026-11-23): Starsiege-TDM_Land_of_LEXX-v1.rar (RAR5, whole by
unar) OK (was ENCRYPTED); a 7z with encrypted headers and a zip with a password ENCRYPTED; a text file UNREADABLE: 4 of 4.
"""
import sys, csv, subprocess, time, shutil, re
def test(p):
    try: r = subprocess.run(['7z', 't', '-p', '-bd', '-y', p], capture_output=True, timeout=7200)
    except subprocess.TimeoutExpired: return 'UNREADABLE', 'timeout'
    o = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if 'Everything is Ok' in o and r.returncode == 0: return 'OK', ''
    # 2026-11-28 (the archive's note of 2026-11-23): 7z prints the header line `Encrypted = -` for a RAR5 it cannot unpack, and
    # the old test (`'encrypted' in o.lower()`) called two whole RAR5 maps ENCRYPTED. Only a real password sign counts now.
    if ('Wrong password' in o or re.search(r'Encrypted = \+', o) or 'encrypted archive' in o.lower()) and 'CRC Failed' not in o:
        return 'ENCRYPTED', ''
    for k in ('CRC Failed', 'Data Error', 'Unexpected end', 'Headers Error', 'Unconfirmed start'):
        if k in o: return 'DAMAGED', k
    if 'Unsupported Method' in o and shutil.which('lsar'):            # rar methods this 7z lacks: ask unar's lsar instead
        try: l = subprocess.run(['lsar', '-t', p], capture_output=True, timeout=7200).stdout.decode('utf-8', 'replace')
        except subprocess.TimeoutExpired: return 'UNREADABLE', 'lsar timeout'
        m = re.search(r'(\d+) passed, (\d+) failed', l)
        if m and m.group(2) == '0': return 'OK', ''
        if m: return 'DAMAGED', 'lsar: %s failed' % m.group(2)
    return 'UNREADABLE', (o.strip().split('\n')[-1] if o.strip() else 'no output')[:80]
def _need(a, i, name):
    if i + 1 >= len(a) or a[i + 1].startswith('--'): sys.exit('%s needs a value (was the end of the command lost when it was pasted?)' % name)

def main():
    a = sys.argv[1:]; only = None; mx = None
    if '--only' in a: i = a.index('--only'); _need(a, i, '--only'); only = a[i + 1]; del a[i:i + 2]
    if '--max-gb' in a: i = a.index('--max-gb'); _need(a, i, '--max-gb'); mx = float(a[i + 1]) * 2**30; del a[i:i + 2]
    if len(a) != 1: sys.exit(__doc__)
    rows = list(csv.DictReader(open(a[0], newline='', encoding='utf-8', errors='surrogateescape')))
    seen = set(); n = dict(OK=0, DAMAGED=0, ENCRYPTED=0, UNREADABLE=0); nb = 0; t0 = time.time(); skipped = 0
    for r in rows:
        if r['kind'] not in ('zip', '7z', 'rar', 'gzip', 'mscab') or r['sha256'] in seen: continue
        if only and only not in r['path']: continue
        if mx and int(r['size']) > mx: skipped += 1; continue
        seen.add(r['sha256']); st, why = test(r['path'])
        if st == 'DAMAGED': st, why = test(r['path'])             # second opinion before saying so
        n[st] += 1; nb += int(r['size'])
        if st != 'OK': print('%-10s %s  %s (%d B)' % (st, why, r['path'], int(r['size'])), flush=True)
    print('%s: %d archives tested (%.1f GB, %.0f s): ok %d, damaged %d, encrypted %d, unreadable %d, skipped as too large %d' % (
        a[0], sum(n.values()), nb / 2**30, time.time() - t0, n['OK'], n['DAMAGED'], n['ENCRYPTED'], n['UNREADABLE'], skipped))
    return 1 if n['DAMAGED'] or n['UNREADABLE'] else 0
sys.exit(main())
