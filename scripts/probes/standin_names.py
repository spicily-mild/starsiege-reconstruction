#!/usr/bin/env python3
"""Stand-in names that point at the wrong swapped file (owner, 2026-12-03, 161st: "we have a lot of pointers to wrong swap files").

A recon source that is NOT in the relink (draft, unswapped part, header) often calls a retail function by a stand-in name
(`sub_586878(...)`, `axisReset(...) // 0x4843b0`) after the function was swapped in under its real name
(`SimMovement::setPosition`, `CamAxis::sub_4843b0`). Nothing fails until that source is swapped: then swap_preflight says
"unresolved external" (4 of 14 lines of the 161st wave). This probe finds them in the text, without compiling.

usage (repo root): .venv/bin/python -I scripts/probes/standin_names.py [--objs DIR] [--all-files] [--csv OUT]
  definitions: the code publics of every active tools/swaps.txt line, objects from work/m4/ (the last check_state --full), at
               swaps address + offset (the same rule as scripts/name_conflicts.py)
  sources:     recon/**/*.cpp, *.h, *.inc, *.hpp except the active swap sources (they link, so their names are right);
               --all-files scans those too
  a hit:       (a) an identifier `xxx_HEXADDR` (6 hex digits) used as a call or declaration where HEXADDR starts a swapped
               function whose method name differs; (b) a line with `// 0xADDR` (or `/* 0xADDR`) whose code part declares or
               calls NAME( and ADDR starts a swapped function whose method name is not NAME.
  compared:    the method name only (last `@` part of the mangled public before `$`): a right name with a wrong signature or
               class is NOT reported (swap_preflight's extern check catches that), nor are data globals (only _TEXT publics
               count), communals (inline functions), or addresses that no swapped object defines (name_conflicts TWO-NAMES).
GATE (2026-12-03, round 1): the four stand-ins fixed by hand that day are found again in the files that still carry them:
  tank_p1.cpp axisReset (0x4843b0), herc_p1.new.cpp axisReset, vehicle_vm_p.h sub_586878, vehicle_p.h sub_586878 (header);
  0x46d460 Sub518::sub_46d460 in vehicle_p.h. Score and counts: printed at the end of a run and recorded in PROGRESS_LOG 161st.
"""
import os, re, sys, glob, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

def method(mangled):
    if '@$bctr$' in mangled or '@$bdtr$' in mangled:                  # constructor/destructor: the class name is what a source writes
        return mangled.split('@$b', 1)[0].lstrip('@_').split('@')[-1]
    n = mangled.split('$', 1)[0].lstrip('@_')
    return n.split('@')[-1] if n else mangled

def main():
    a = sys.argv[1:]
    objdir = a[a.index('--objs') + 1] if '--objs' in a else 'work/m4'
    out = a[a.index('--csv') + 1] if '--csv' in a else None
    swapped_src, defs, missing = set(), {}, 0
    for l in open('tools/swaps.txt'):
        if not l.strip() or l.lstrip().startswith('#'): continue
        f = l.split(); swapped_src.add(os.path.normpath(f[0]))
        stem = os.path.basename(f[0]).rsplit('.', 1)[0]
        objs = glob.glob('%s/**/%s.obj' % (objdir, stem), recursive=True)
        if not objs: missing += 1; continue
        pubs, segs, fix, segn = c.parse_omf(max(objs, key=os.path.getmtime))
        text = {k for k, v in segn.items() if v == '_TEXT'}
        ta = int(f[1], 16)
        for nm, (si, off) in pubs.items():
            if si in text: defs.setdefault(ta + off, (nm, f[0]))
    files = []
    for ext in ('cpp', 'h', 'inc', 'hpp'):
        files += glob.glob('recon/**/*.%s' % ext, recursive=True)
    if '--all-files' not in a:
        files = [p for p in files if os.path.normpath(p) not in swapped_src]
    rx_sub = re.compile(r'\b([A-Za-z_]\w*?_([0-9a-fA-F]{6}))\s*\(')
    rx_cmt = re.compile(r'(//|/\*)\s*0x([0-9a-fA-F]{6})\b')
    rx_name = re.compile(r'([A-Za-z_]\w*)\s*\(')
    hits = collections.OrderedDict()
    for p in sorted(files):
        try: lines = open(p, encoding='latin-1').read().split('\n')
        except OSError: continue
        for i, line in enumerate(lines, 1):
            code = re.split(r'//|/\*', line, 1)[0]
            for m in rx_sub.finditer(code):
                ad = int(m.group(2), 16); d = defs.get(ad)
                if d and method(d[0]) != m.group(1):
                    hits.setdefault((p, i, ad), (m.group(1), d))
            m = rx_cmt.search(line)
            if m:
                ad = int(m.group(2), 16); d = defs.get(ad)
                n = rx_name.search(code)
                if d and n and n.group(1) not in ('if', 'while', 'for', 'switch', 'return', 'sizeof') and method(d[0]) != n.group(1) \
                        and not rx_sub.search(code):
                    hits.setdefault((p, i, ad), (n.group(1), d))
    byname = collections.Counter()
    rows = []
    for (p, i, ad), (nm, (pub, src)) in hits.items():
        rows.append((p, i, ad, nm, pub, src)); byname[(ad, nm)] += 1
    for p, i, ad, nm, pub, src in rows:
        print('%s:%d  %#x  %s  ->  %s  (%s)' % (p, i, ad, nm, pub, os.path.basename(src)))
    if out:
        with open(out, 'w') as fo:
            fo.write('file,line,retail_addr,used_name,defined_as,defined_in\n')
            for p, i, ad, nm, pub, src in rows: fo.write('%s,%d,%#x,%s,%s,%s\n' % (p, i, ad, nm, pub, src))
    nfiles = len({r[0] for r in rows})
    print('standin_names: %d definitions from %d swaps lines (%d lines without an object in %s, left out); %d source files read; '
          '%d hits in %d files, %d distinct (address, name) pairs' % (len(defs), len(swapped_src), missing, objdir, len(files),
          len(rows), nfiles, len(byname)))

if __name__ == '__main__': main()
