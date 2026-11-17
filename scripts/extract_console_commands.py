#!/usr/bin/env python3
"""Extract console-command registrations: calls to the addCommand-style function
with the command id in edx and the name string in ecx (Borland __fastcall).

usage: python3 -I extract_console_commands.py <outdir> <listing.asm> <addCommand_addr_hex>
writes outdir/console_commands.csv: register_func, register_func_name, call_site, id, name
The callback that receives the id is the owning plugin's consoleCallback (a vtable slot);
mapping ids to its switch cases is a later step.
"""
import sys, os, re, csv, bisect
od, asm, tgt = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
fl = sorted((int(r['start'], 16), r['name']) for r in csv.DictReader(open(os.path.join(od, 'function_list.csv'))))
starts = [a for a, _ in fl]; nm = dict(fl)
strs = {}
for r in csv.DictReader(open(os.path.join(od, 'strrefs.csv'), encoding='latin-1')):
    strs[int(r['insn'], 16)] = r['string']
rows = []; ecx = edx = None; cur = None
for ln in open(asm):
    m = re.match(r'^\s*([0-9a-f]+):\s+(.*)$', ln)
    if not m: continue
    a = int(m.group(1), 16); t = m.group(2)
    f = starts[bisect.bisect_right(starts, a) - 1]
    if f != cur: cur = f; ecx = edx = None
    mm = re.match(r'mov\s+(ecx|edx),0x([0-9a-f]+)$', t)
    if mm:
        if mm.group(1) == 'ecx': ecx = strs.get(a)
        else: edx = int(mm.group(2), 16)
        continue
    mm = re.match(r'(xor|sub)\s+edx,edx$', t)
    if mm: edx = 0; continue
    if t == f'call   {tgt:#x}':
        rows.append([f'{f:#x}', nm[f], f'{a:#x}', '' if edx is None else edx, ecx or ''])
        ecx = edx = None
with open(os.path.join(od, 'console_commands.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['register_func', 'register_func_name', 'call_site', 'id', 'name']); w.writerows(rows)
print('registrations', len(rows), 'in', len({r[0] for r in rows}), 'functions; named', sum(1 for r in rows if r[4]))
