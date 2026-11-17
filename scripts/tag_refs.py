#!/usr/bin/env python3
"""Build the SimTag table from *.strings.cs scripts and find tag ids used in the binary.

usage: python3 -I tag_refs.py <scripts_dir> <outdir> <listing.asm>
writes outdir/tags.csv      tag, id, id_hex, file       (names and ids only; no game text)
       outdir/tag_refs.csv  func, func_name, insn, tag, id_hex, insn_text
A tag reference is an instruction whose immediate equals a defined tag id and that is not
relocated memory (tag ids are >= 100000, far below the image base). Immediates under
100000 are ignored to keep false positives down; anything else is still a guess when the
same number has another meaning.
"""
import sys, os, re, csv, bisect, glob
sd, od, asm = sys.argv[1:4]
rx = re.compile(r'^\s*([A-Za-z_]\w*)\s*=\s*(\d+)\s*,', re.M)
tags = {}; rows = []
for p in sorted(glob.glob(os.path.join(sd, '*.cs'))):
    for m in rx.finditer(open(p, encoding='latin-1').read()):
        name, v = m.group(1), int(m.group(2))
        rows.append((name, v, f'{v:#x}', os.path.basename(p)))
        tags.setdefault(v, name)
with open(os.path.join(od, 'tags.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['tag', 'id', 'id_hex', 'file']); w.writerows(rows)
fl = sorted((int(r['start'], 16), r['name']) for r in csv.DictReader(open(os.path.join(od, 'function_list.csv'))))
starts = [a for a, _ in fl]; nm = dict(fl)
imm = re.compile(r'(?<![\w\[+\-])0x([0-9a-f]{5,6})\b(?!\])')
out = []
for ln in open(asm):
    m = re.match(r'^\s*([0-9a-f]+):\s+(.*)$', ln)
    if not m or m.group(2).startswith(('call', 'j')): continue
    for h in imm.findall(m.group(2)):
        v = int(h, 16)
        if v >= 100000 and v in tags:
            a = int(m.group(1), 16); f = starts[bisect.bisect_right(starts, a) - 1]
            out.append((f'{f:#x}', nm[f], f'{a:#x}', tags[v], f'{v:#x}', m.group(2)[:60]))
with open(os.path.join(od, 'tag_refs.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['func', 'func_name', 'insn', 'tag', 'id_hex', 'insn_text']); w.writerows(out)
print('tags defined', len(rows), 'unique ids', len(tags), 'refs in binary', len(out),
      'functions', len({o[0] for o in out}), 'distinct tags used', len({o[3] for o in out}))
