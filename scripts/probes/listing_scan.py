#!/usr/bin/env python3
"""Tracked files of a git repository that hold a listing of retail code, address + mnemonic lines (probe, 2026-12-05, 174th).
Why: `recon/` is public since 2026-12-03 and `scripts/publish_scan.py` scans the main repository only; the plan review of 2026-12-05
found three listings on the public `recon` branch by hand (owner: remove them).

usage (repo root): python3 -I scripts/probes/listing_scan.py [REPO=recon] [--min N]     exit 1 when a file is flagged
A file is flagged with at least N (default 15) lines of the form `ADDRESS[:] MNEMONIC` (6-8 hex digits, with or without 0x), or
3 lines that also carry raw instruction bytes. Columns: such lines, lines with raw bytes, lines of the file.
Scanned: tracked files and untracked ones that are not ignored (what the next commit would take). Left out: binary files, files over 8 MB, ignored files, history; a listing written as prose or as a diff without addresses is not seen.
GATE (2026-12-05, one round): the three files of the review (program/tools_aiman13/b700.dis, tools_we_vcc/cvs.txt,
tools_aiman12/a890.txt): 3 of 3 flagged; it flagged 12 more of the same kind (22,324 lines in 15 files, none with raw bytes), and
no .cpp/.h/.inc/.asm source of the 5,067 tracked files. After the removal of the 15: 0 flagged."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MN = (r'(mov|movzx|movsx|push|pop|call|lea|jmp|j[a-z]{1,4}|cmp|test|add|sub|xor|or|and|ret|retn|fld|fstp|fmul|fadd|fsub|fild|fistp|'
      r'inc|dec|imul|shl|shr|sar|leave|nop|fxch|fcomp|sete|setne)\b')
A = re.compile(r'^\s*(0x)?[0-9a-fA-F]{6,8}:?\s+' + MN)
B = re.compile(r'^\s*(0x)?[0-9a-fA-F]{6,8}:\s+((?:[0-9a-fA-F]{2}\s){2,})\s*' + MN)

def main():
    a = sys.argv[1:]; mn = 15
    if '--min' in a: i = a.index('--min'); mn = int(a[i + 1]); del a[i:i + 2]
    repo = os.path.join(ROOT, a[0] if a else 'recon'); os.chdir(repo)
    files = [f for f in subprocess.run(['git', 'ls-files', '-c', '-o', '--exclude-standard'], capture_output=True, text=True).stdout.split('\n') if f]   # tracked + what the next `git add -A` would take
    out = []
    for f in files:
        if not os.path.isfile(f) or os.path.getsize(f) > 8000000: continue
        try: t = open(f, errors='replace').read()
        except OSError: continue
        if '\0' in t[:4000]: continue
        ls = t.split('\n'); x = sum(1 for l in ls if A.match(l)); y = sum(1 for l in ls if B.match(l))
        if x >= mn or y >= 3: out.append((x, y, len(ls), f))
    out.sort(reverse=True)
    print('%s: %d files (tracked or about to be), %d flagged (%d listing lines, %d with raw bytes)' % (repo, len(files), len(out), sum(x[0] for x in out), sum(x[1] for x in out)))
    for x, y, n, f in out: print('%7d %6d %7d  %s' % (x, y, n, f))
    sys.exit(1 if out else 0)

if __name__ == '__main__': main()
