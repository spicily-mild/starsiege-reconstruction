#!/usr/bin/env python3
"""Address-comment lint (cheap list item, idea from reccmp's "decomplint", 2026-11-21): the `// 0xADDR` comment above each function in a
swapped recon file, against the address the relink gives that function (swaps-line address + the function's offset in its object, the
rule of accept_run.py; objects from the last `tools/check_state --full`, work/m4/<stem>.obj).

usage (repo root): .venv/bin/python -I scripts/addr_comment_lint.py [--all] [--list LIST]
  default   print the mismatches and one summary line
  --all     also print the functions that agree and the ones that could not be paired
  --list    a swaps list other than tools/swaps.txt
Pairing: a definition line `... Class::name(` (or a free `name(`) is paired with the object's public `@Class@name$...` (constructors
`$bctr$`, destructors `$bdtr$`); overloads of one name are paired in source order. The comment is the contiguous `//` block directly
above the definition (blank lines allowed between); the function agrees when ANY 0x4xxxxx-0x6axxxx address in it is the placed one
(notes often name a neighbour first); otherwise the first address is reported. A block without an address,
operators and templates are counted as "no claim" / "unpaired" and not judged.
A mismatch of 1-15 B where the placed address is HIGHER is usually the comment naming the alignment padding before the function (the
swaps line starts there); it is listed as `pad`, apart from real mismatches.
GATE (2026-11-21, two rounds; truth = the relink of 486 swaps, 465 .cpp files): round 1 found 1 mismatch and 1 padding case, both false
(a note naming the neighbour's address first: simBase advanceToTime, simGuiArrayCtrl scrollSelectionVisible), so round 2 accepts any
address of the block; result 481 agree, 0 mismatches. Planted errors (3 of 3 caught, files restored byte for byte): vehicle_m4b
0x46c930 -> 0x46c970 (MISMATCH -64), simGuiCtrl 0x5baf30 -> 0x5baf2c (padding +4, SimGui namespace pairing), staticShape_p3c 0x457104
-> 0x457100 (padding +4). LIMIT: 4,692 definitions carry no address and 564 are not paired (file-static functions have no public;
operators; templates): those are not judged.
differences_1999.csv check (the item's second half, by hand the same day): each retail_addr against the status-table function that
contains it: 0 wrong; the 26 name mismatches are table names (vfunc_N), rows naming two functions, or evidence instructions."""
import os, re, sys, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

DEF = re.compile(r'^(?!\s)(?!//|#|typedef|struct\b|class\b|union\b|enum\b|extern\b|return\b|if\b|else\b|for\b|while\b|switch\b)'
                 r'[^;{}()=]*?([A-Za-z_~][\w:~]*)\s*\(')
ADDR = re.compile(r'0x([0-9a-fA-F]{6})\b')

def defs(src):
    """(line number, qualified name, claimed address or None) for each function definition at column 0."""
    L = open(src, errors='replace').read().split('\n'); out = []
    for i, l in enumerate(L):
        m = DEF.match(l)
        if not m or l.rstrip().endswith(';') or 'operator' in l: continue
        # a definition: `{` on this line after the parameter list, or the next non-blank line starts with `{`
        j = i
        while j < len(L) and ')' not in L[j]: j += 1
        if j >= len(L): continue
        nxt = L[j][L[j].rfind(')'):]
        if '{' not in nxt:
            k = j + 1
            while k < len(L) and not L[k].strip(): k += 1
            if k >= len(L) or not L[k].lstrip().startswith(('{', ':')) and not L[k].strip().startswith('const'): continue
        # comment block above
        k = i - 1
        while k >= 0 and not L[k].strip(): k -= 1
        block = []
        while k >= 0 and L[k].lstrip().startswith('//'): block.insert(0, L[k]); k -= 1
        claims = [int(a, 16) for b in block for a in ADDR.findall(b) if 0x401000 <= int(a, 16) < 0x6b0000]
        out.append((i + 1, m.group(1), claims))
    return out

def mangled_prefix(q):
    parts = q.split('::')
    if len(parts) >= 2 and parts[-1] == parts[-2]: return '@' + '@'.join(parts[:-1]) + '@$bctr$'
    if parts[-1].startswith('~'): return '@' + '@'.join(parts[:-1]) + '@$bdtr$'
    return '@' + '@'.join(parts) + '$'

def main():
    a = sys.argv[1:]; ALL = '--all' in a
    lst = a[a.index('--list') + 1] if '--list' in a else 'tools/swaps.txt'
    n = {'ok': 0, 'bad': 0, 'pad': 0, 'noclaim': 0, 'unpaired': 0, 'noobj': 0}; files = 0
    for l in open(lst):
        if not l.strip() or l.lstrip().startswith('#'): continue
        src, addr = l.split()[0], int(l.split()[1], 16)
        if not os.path.exists(src) or not src.lower().endswith('.cpp'): continue
        stem = os.path.basename(src)[:-4]; objs = glob.glob('work/m4/%s.obj' % stem)
        if not objs: n['noobj'] += 1; continue
        files += 1
        pubs, segs, fix, segn = c.parse_omf(objs[0])
        text = {k for k, v in segn.items() if v == '_TEXT'}
        pub = sorted((off, nm) for nm, (si, off) in pubs.items() if si in text)
        used = set()
        for ln, q, claim in defs(src):
            pre = mangled_prefix(q)
            cand = [(off, nm) for off, nm in pub if nm.startswith(pre) and nm not in used]
            if not cand:     # the class may sit in a namespace the source leaves out (SimGui::EditControl, DNet::Session): match after @ns@
                cand = [(off, nm) for off, nm in pub if re.match(r'@(\w+@)+' + re.escape(pre[1:]), nm) and nm not in used]
            if not cand: n['unpaired'] += 1; ALL and print('unpaired  %s:%d %s' % (src, ln, q)); continue
            off, nm = cand[0]; used.add(nm); placed = addr + off
            if not claim: n['noclaim'] += 1; ALL and print('noclaim   %s:%d %s placed %#x' % (src, ln, q, placed)); continue
            if placed in claim: n['ok'] += 1; ALL and print('ok        %s:%d %s %#x' % (src, ln, q, placed)); continue
            claim = claim[0]     # a note may name neighbours too: only a block in which no address is the placed one is judged
            kind = 'pad' if 0 < placed - claim < 16 else 'bad'
            n[kind] += 1
            print('%-9s %s:%d %s: comment %#x, placed %#x (%+d)' % (kind, src, ln, q, claim, placed, placed - claim))
    print('addr_comment_lint: %d swapped .cpp files; %d agree, %d MISMATCH, %d padding (comment names the alignment before the function), '
          '%d without an address claim, %d definitions not paired, %d files without an object' % (
          files, n['ok'], n['bad'], n['pad'], n['noclaim'], n['unpaired'], n['noobj']))

if __name__ == '__main__': main()
